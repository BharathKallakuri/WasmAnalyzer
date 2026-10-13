#include "CallGraph.h"
#include <llvm/Support/FileSystem.h>
#include <llvm/Support/Format.h>
#include <llvm/Support/raw_ostream.h>
#include <iomanip>
#include <sstream>

namespace wasm_analysis {

static void sortFunctions(std::vector<llvm::Function*> &Funcs) {
    std::sort(Funcs.begin(), Funcs.end(), [](const llvm::Function *A, const llvm::Function *B) {
        if (!A && !B) return false;
        if (!A) return true;
        if (!B) return false;
        return A->getName() < B->getName();
    });
}

void CallGraph::addEdge(const CallGraphEdge &Edge) {
    size_t index = Edges.size();
    Edges.push_back(Edge);
    sortFunctions(Edges.back().candidates);

    if (Edge.site.callInst) {
        SiteIndexMap[Edge.site.callInst] = index;
    }
    llvm::Function *Caller = Edge.site.getCaller();
    if (Caller) {
        CallerIndexMap[Caller].push_back(index);
    }
}

CallGraph CallGraph::buildAllOfTable(llvm::Module &M, const TableInfo &Table) {
    std::vector<CallSiteInfo> Sites = CallSiteFinder::find(M, Table);
    return build(M, Sites, Table, /*filterBySignature=*/false);
}

CallGraph CallGraph::buildSignatureFiltered(llvm::Module &M, const TableInfo &Table) {
    std::vector<CallSiteInfo> Sites = CallSiteFinder::find(M, Table);
    return build(M, Sites, Table, /*filterBySignature=*/true);
}

CallGraph CallGraph::build(llvm::Module &/*M*/, const std::vector<CallSiteInfo> &Sites,
                           const TableInfo &Table, bool filterBySignature) {
    CallGraph CG;

    std::set<llvm::Function*> AllTableSet = Table.getAllFunctions();
    std::vector<llvm::Function*> AllTableFuncs(AllTableSet.begin(), AllTableSet.end());
    sortFunctions(AllTableFuncs);

    for (const CallSiteInfo &CSI : Sites) {
        CallGraphEdge Edge;
        Edge.site = CSI;
        Edge.isDevirtualized = false;
        Edge.devirtualizedTarget = nullptr;

        if (CSI.isDirect()) {
            if (CSI.directCallee) {
                Edge.candidates.push_back(CSI.directCallee);
            }
        } else if (CSI.isTableIndirect()) {
            if (filterBySignature) {
                std::set<llvm::Function*> Matched = Table.getMatchingFunctions(CSI.expectedSig);
                Edge.candidates.assign(Matched.begin(), Matched.end());
            } else {
                Edge.candidates = AllTableFuncs;
            }
        } else {
            // Unresolved indirect call: no table candidate known initially
            Edge.candidates.clear();
        }

        CG.addEdge(Edge);
    }

    return CG;
}

const CallGraphEdge *CallGraph::getEdge(const llvm::CallBase *CB) const {
    auto it = SiteIndexMap.find(CB);
    if (it != SiteIndexMap.end()) {
        return &Edges[it->second];
    }
    return nullptr;
}

CallGraphEdge *CallGraph::getEdge(const llvm::CallBase *CB) {
    auto it = SiteIndexMap.find(CB);
    if (it != SiteIndexMap.end()) {
        return &Edges[it->second];
    }
    return nullptr;
}

const std::vector<llvm::Function*> *CallGraph::getCandidates(const llvm::CallBase *CB) const {
    const CallGraphEdge *Edge = getEdge(CB);
    if (Edge) {
        return &Edge->candidates;
    }
    return nullptr;
}

bool CallGraph::removeCandidate(llvm::CallBase *CB, llvm::Function *Callee) {
    CallGraphEdge *Edge = getEdge(CB);
    if (!Edge || Edge->isDevirtualized) {
        return false;
    }

    auto it = std::find(Edge->candidates.begin(), Edge->candidates.end(), Callee);
    if (it != Edge->candidates.end()) {
        Edge->candidates.erase(it);
        return true;
    }
    return false;
}

bool CallGraph::setCandidates(llvm::CallBase *CB, const std::vector<llvm::Function*> &NewCandidates) {
    CallGraphEdge *Edge = getEdge(CB);
    if (!Edge) {
        return false;
    }

    Edge->candidates = NewCandidates;
    sortFunctions(Edge->candidates);
    return true;
}

bool CallGraph::markDevirtualized(llvm::CallBase *CB, llvm::Function *Target, llvm::CallBase *NewCB) {
    CallGraphEdge *Edge = getEdge(CB);
    if (!Edge) {
        return false;
    }

    Edge->isDevirtualized = true;
    Edge->devirtualizedTarget = Target;
    Edge->candidates.clear();
    if (Target) {
        Edge->candidates.push_back(Target);
    }

    if (NewCB && NewCB != CB) {
        auto it = SiteIndexMap.find(CB);
        if (it != SiteIndexMap.end()) {
            size_t idx = it->second;
            SiteIndexMap.erase(it);
            SiteIndexMap[NewCB] = idx;
        }
        Edge->site.callInst = NewCB;
        Edge->site.kind = CallKind::Direct;
        Edge->site.directCallee = Target;
    }

    return true;
}

std::vector<const CallGraphEdge*> CallGraph::getEdgesForCaller(const llvm::Function *F) const {
    std::vector<const CallGraphEdge*> Result;
    auto it = CallerIndexMap.find(F);
    if (it != CallerIndexMap.end()) {
        for (size_t idx : it->second) {
            Result.push_back(&Edges[idx]);
        }
    }
    return Result;
}

std::vector<llvm::Function*> CallGraph::getCalleesForCaller(const llvm::Function *F) const {
    std::vector<llvm::Function*> Result;
    for (const CallGraphEdge *Edge : getEdgesForCaller(F)) {
        for (llvm::Function *Callee : Edge->candidates) {
            if (Callee && std::find(Result.begin(), Result.end(), Callee) == Result.end()) {
                Result.push_back(Callee);
            }
        }
    }
    sortFunctions(Result);
    return Result;
}

CallGraphMetrics CallGraph::computeMetrics() const {
    CallGraphMetrics M;
    M.totalCallSites = Edges.size();

    for (const CallGraphEdge &Edge : Edges) {
        if (Edge.isDirect()) {
            M.directCallSites++;
        } else if (Edge.site.isTableIndirect()) {
            M.tableIndirectSites++;
        } else {
            M.unresolvedSites++;
        }

        if (Edge.isIndirect()) {
            M.totalIndirectSites++;
            unsigned cCount = Edge.candidates.size();
            M.totalIndirectEdges += cCount;
            if (cCount > M.maxCandidatesPerIndirect) {
                M.maxCandidatesPerIndirect = cCount;
            }
            if (cCount == 0) {
                M.zeroTargetSites++;
            } else if (cCount == 1) {
                M.monomorphicSites++;
            } else {
                M.multiTargetSites++;
            }
        }
    }

    if (M.totalIndirectSites > 0) {
        M.avgCandidatesPerIndirect = static_cast<double>(M.totalIndirectEdges) / M.totalIndirectSites;
    } else {
        M.avgCandidatesPerIndirect = 0.0;
    }

    return M;
}

void CallGraph::dumpSummary(llvm::raw_ostream &OS) const {
    CallGraphMetrics M = computeMetrics();
    OS << "=== CallGraph Summary ===\n";
    OS << "Total Call Sites:     " << M.totalCallSites << "\n";
    OS << "  Direct Sites:       " << M.directCallSites << "\n";
    OS << "  Table-Indirect:     " << M.tableIndirectSites << "\n";
    OS << "  Unresolved Sites:   " << M.unresolvedSites << "\n";
    OS << "Indirect Site Metrics:\n";
    OS << "  Total Indirect:     " << M.totalIndirectSites << "\n";
    OS << "  Total Target Edges: " << M.totalIndirectEdges << "\n";
    
    std::string avgStr;
    llvm::raw_string_ostream AvgSS(avgStr);
    AvgSS << llvm::format("%.2f", M.avgCandidatesPerIndirect);
    OS << "  Avg Targets/Site:   " << AvgSS.str() << "\n";
    OS << "  Max Targets/Site:   " << M.maxCandidatesPerIndirect << "\n";
    OS << "  Monomorphic (== 1): " << M.monomorphicSites << "\n";
    OS << "  Multi-Target (> 1): " << M.multiTargetSites << "\n";
    OS << "  Zero-Target  (== 0): " << M.zeroTargetSites << "\n";
}

void CallGraph::dumpDOT(llvm::raw_ostream &OS) const {
    OS << "digraph CallGraph {\n";
    OS << "  rankdir=LR;\n";
    OS << "  node [shape=box, fontname=\"Courier\"];\n";
    OS << "  edge [fontname=\"Courier\", fontsize=10];\n\n";

    struct DotEdge {
        std::string caller;
        std::string callee;
        std::string style;
        std::string color;
        std::string label;
    };
    std::vector<DotEdge> DotEdges;

    for (const CallGraphEdge &Edge : Edges) {
        llvm::Function *Caller = Edge.site.getCaller();
        std::string callerName = Caller ? Caller->getName().str() : "unknown";

        if (Edge.isDirect()) {
            std::string calleeName = Edge.candidates.empty() ? "unknown"
                                     : (Edge.candidates[0] ? Edge.candidates[0]->getName().str() : "null");
            DotEdges.push_back({callerName, calleeName, "solid", "black", "direct"});
        } else {
            if (Edge.candidates.empty()) {
                DotEdges.push_back({callerName, "unresolved_call", "dotted", "red", "unresolved"});
            } else {
                for (llvm::Function *Callee : Edge.candidates) {
                    std::string calleeName = Callee ? Callee->getName().str() : "null";
                    DotEdges.push_back({callerName, calleeName, "dashed", "blue", "indirect"});
                }
            }
        }
    }

    std::sort(DotEdges.begin(), DotEdges.end(), [](const DotEdge &A, const DotEdge &B) {
        if (A.caller != B.caller) return A.caller < B.caller;
        if (A.callee != B.callee) return A.callee < B.callee;
        return A.label < B.label;
    });

    for (const auto &E : DotEdges) {
        OS << "  \"" << E.caller << "\" -> \"" << E.callee << "\" ["
           << "style=\"" << E.style << "\", "
           << "color=\"" << E.color << "\", "
           << "label=\"" << E.label << "\"];\n";
    }

    OS << "}\n";
}

void CallGraph::dumpJSON(llvm::raw_ostream &OS, const std::string &ModuleName) const {
    CallGraphMetrics M = computeMetrics();

    OS << "{\n";
    OS << "  \"module\": \"" << ModuleName << "\",\n";
    OS << "  \"metrics\": {\n";
    OS << "    \"total_call_sites\": " << M.totalCallSites << ",\n";
    OS << "    \"direct_call_sites\": " << M.directCallSites << ",\n";
    OS << "    \"table_indirect_sites\": " << M.tableIndirectSites << ",\n";
    OS << "    \"unresolved_sites\": " << M.unresolvedSites << ",\n";
    OS << "    \"total_indirect_sites\": " << M.totalIndirectSites << ",\n";
    OS << "    \"total_indirect_edges\": " << M.totalIndirectEdges << ",\n";
    
    std::string avgStr;
    llvm::raw_string_ostream AvgSS(avgStr);
    AvgSS << llvm::format("%.2f", M.avgCandidatesPerIndirect);
    OS << "    \"avg_candidates_per_indirect\": " << AvgSS.str() << ",\n";
    OS << "    \"max_candidates_per_indirect\": " << M.maxCandidatesPerIndirect << ",\n";
    OS << "    \"monomorphic_sites\": " << M.monomorphicSites << ",\n";
    OS << "    \"multi_target_sites\": " << M.multiTargetSites << ",\n";
    OS << "    \"zero_target_sites\": " << M.zeroTargetSites << "\n";
    OS << "  },\n";

    OS << "  \"call_sites\": [\n";
    for (size_t i = 0; i < Edges.size(); ++i) {
        const CallGraphEdge &Edge = Edges[i];
        llvm::Function *Caller = Edge.site.getCaller();
        std::string callerName = Caller ? Caller->getName().str() : "unknown";
        std::string kindStr;
        if (Edge.isDevirtualized) {
            kindStr = "DevirtualizedDirect";
        } else if (Edge.site.isDirect()) {
            kindStr = "Direct";
        } else if (Edge.site.isTableIndirect()) {
            kindStr = "TableIndirect";
        } else {
            kindStr = "Unresolved";
        }

        OS << "    {\n";
        OS << "      \"caller\": \"" << callerName << "\",\n";
        OS << "      \"kind\": \"" << kindStr << "\",\n";
        OS << "      \"signature\": \"" << Edge.site.expectedSig.toString() << "\",\n";
        if (Edge.site.hasConstantIndex) {
            OS << "      \"constant_index\": " << Edge.site.constantIndex << ",\n";
        } else {
            OS << "      \"constant_index\": null,\n";
        }

        OS << "      \"candidates\": [";
        for (size_t c = 0; c < Edge.candidates.size(); ++c) {
            if (c > 0) OS << ", ";
            OS << "\"" << (Edge.candidates[c] ? Edge.candidates[c]->getName().str() : "null") << "\"";
        }
        OS << "]\n";
        OS << "    }" << (i + 1 < Edges.size() ? "," : "") << "\n";
    }
    OS << "  ]\n";
    OS << "}\n";
}

bool CallGraph::writeDOT(const std::string &Filename) const {
    std::error_code EC;
    llvm::raw_fd_ostream OS(Filename, EC, llvm::sys::fs::OF_Text);
    if (EC) {
        return false;
    }
    dumpDOT(OS);
    return true;
}

bool CallGraph::writeJSON(const std::string &Filename, const std::string &ModuleName) const {
    std::error_code EC;
    llvm::raw_fd_ostream OS(Filename, EC, llvm::sys::fs::OF_Text);
    if (EC) {
        return false;
    }
    dumpJSON(OS, ModuleName);
    return true;
}

} // namespace wasm_analysis
