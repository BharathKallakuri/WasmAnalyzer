#ifndef WASM_ANALYSIS_CALLGRAPH_H
#define WASM_ANALYSIS_CALLGRAPH_H

#include "CallSiteFinder.h"
#include "TableInfo.h"
#include "WasmSig.h"
#include <llvm/IR/Function.h>
#include <llvm/IR/Instructions.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

namespace wasm_analysis {

/// Comprehensive metrics computed from the CallGraph state.
struct CallGraphMetrics {
    unsigned totalCallSites = 0;
    unsigned directCallSites = 0;
    unsigned tableIndirectSites = 0;
    unsigned unresolvedSites = 0;
    unsigned totalIndirectSites = 0; // tableIndirectSites + unresolvedSites
    unsigned totalIndirectEdges = 0; // sum of candidates across all indirect sites
    double avgCandidatesPerIndirect = 0.0;
    unsigned maxCandidatesPerIndirect = 0;
    unsigned monomorphicSites = 0;   // indirect sites with candidates == 1
    unsigned multiTargetSites = 0;   // indirect sites with candidates > 1
    unsigned zeroTargetSites = 0;    // indirect sites with candidates == 0
};

/// Represents a single call site edge in the CallGraph.
struct CallGraphEdge {
    CallSiteInfo site;
    std::vector<llvm::Function*> candidates; // sorted deterministically by getName()
    bool isDevirtualized = false;
    llvm::Function *devirtualizedTarget = nullptr;

    bool isDirect() const {
        return site.isDirect() || isDevirtualized;
    }
    bool isIndirect() const {
        return !isDirect();
    }
    size_t candidateCount() const {
        return isDevirtualized ? 1 : candidates.size();
    }
};

/// Single source of truth call graph for WebAssembly indirect call analysis.
class CallGraph {
public:
    CallGraph() = default;

    /// Build CallGraph with All-of-Table baseline:
    /// - Direct calls have 1 candidate (the called function)
    /// - TableIndirect calls have all non-null functions in the table as candidates
    /// - Unresolved calls have 0 candidates
    static CallGraph buildAllOfTable(llvm::Module &M, const TableInfo &Table);

    /// Build CallGraph with Signature-filtered candidates:
    /// - Direct calls have 1 candidate
    /// - TableIndirect calls have only functions matching the call-site WasmSig
    /// - Unresolved calls have 0 candidates
    static CallGraph buildSignatureFiltered(llvm::Module &M, const TableInfo &Table);

    /// Build CallGraph from pre-classified call sites and explicit candidates
    static CallGraph build(llvm::Module &M, const std::vector<CallSiteInfo> &Sites,
                           const TableInfo &Table, bool filterBySignature = true);

    /// Accessors
    const std::vector<CallGraphEdge> &getEdges() const { return Edges; }
    size_t size() const { return Edges.size(); }
    bool empty() const { return Edges.empty(); }

    const CallGraphEdge *getEdge(const llvm::CallBase *CB) const;
    CallGraphEdge *getEdge(const llvm::CallBase *CB);

    const std::vector<llvm::Function*> *getCandidates(const llvm::CallBase *CB) const;

    /// Refinement methods
    bool removeCandidate(llvm::CallBase *CB, llvm::Function *Callee);
    bool setCandidates(llvm::CallBase *CB, const std::vector<llvm::Function*> &NewCandidates);
    bool markDevirtualized(llvm::CallBase *CB, llvm::Function *Target, llvm::CallBase *NewCB = nullptr);

    /// Caller-based queries
    std::vector<const CallGraphEdge*> getEdgesForCaller(const llvm::Function *F) const;
    std::vector<llvm::Function*> getCalleesForCaller(const llvm::Function *F) const;

    /// Metrics calculation
    CallGraphMetrics computeMetrics() const;

    /// Output & Serialization
    void dumpSummary(llvm::raw_ostream &OS) const;
    void dumpDOT(llvm::raw_ostream &OS) const;
    void dumpJSON(llvm::raw_ostream &OS, const std::string &ModuleName = "") const;

    bool writeDOT(const std::string &Filename) const;
    bool writeJSON(const std::string &Filename, const std::string &ModuleName = "") const;

private:
    std::vector<CallGraphEdge> Edges;
    std::unordered_map<const llvm::CallBase*, size_t> SiteIndexMap;
    std::unordered_map<const llvm::Function*, std::vector<size_t>> CallerIndexMap;

    void addEdge(const CallGraphEdge &Edge);
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_CALLGRAPH_H
