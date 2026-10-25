#include "RHSSolver.h"

#include <llvm/Support/raw_ostream.h>
#include <iostream>

namespace wasm_analysis {

RHSSolver::RHSSolver(const llvm::Module &M, const ICFG &G, const FlowFunctions &FF)
    : M(M), G(G), FF(FF) {}

void RHSSolver::addEntryPoint(const llvm::Function *F) {
    if (F && G.isDefined(F)) {
        EntryPoints.push_back(F);
    }
}

void RHSSolver::propagate(const llvm::Instruction *Entry, const Fact &EntryFact,
                          const llvm::Instruction *Target, const Fact &TargetFact) {
    if (!Entry || !Target) return;

    PathEdge Edge(Entry, EntryFact, Target, TargetFact);
    if (AllPathEdges.insert(Edge).second) {
        WorkList.push_back(Edge);

        // Fast lookup for caller path edges
        if (G.isCall(Target)) {
            CallToPathEdges[{Target, TargetFact}].push_back({Entry, EntryFact});
        }

        // Record reaching fact
        if (ActiveEntryFacts.count({Entry, EntryFact})) {
            ReachingFacts[Target].insert(TargetFact);
        }
    }
}

void RHSSolver::solve() {
    if (Solved) return;

    // 1. Determine entry points
    if (EntryPoints.empty()) {
        const llvm::Function *MainF = M.getFunction("main");
        const llvm::Function *OrigMainF = M.getFunction("__original_main");

        if (OrigMainF && G.isDefined(OrigMainF)) {
            EntryPoints.push_back(OrigMainF);
        } else if (MainF && G.isDefined(MainF)) {
            EntryPoints.push_back(MainF);
        }

        // Also add any defined functions that have no callers (callgraph roots)
        for (const llvm::Function *F : G.getDefinedFunctions()) {
            if (G.getCallersOf(F).empty()) {
                if (std::find(EntryPoints.begin(), EntryPoints.end(), F) == EntryPoints.end()) {
                    EntryPoints.push_back(F);
                }
            }
        }

        // Fallback: all defined functions if none matched
        if (EntryPoints.empty()) {
            EntryPoints = G.getDefinedFunctions();
        }
    }

    // 2. Initialize worklist with <s_root, 0> -> <s_root, 0> for all entry points
    Fact Zero = Fact::getZero();
    for (const llvm::Function *RootF : EntryPoints) {
        const llvm::Instruction *s_root = G.getEntryNode(RootF);
        if (s_root) {
            ActiveEntryFacts.insert({s_root, Zero});
            propagate(s_root, Zero, s_root, Zero);
        }
    }

    // 3. Worklist loop
    while (!WorkList.empty()) {
        PathEdge Edge = WorkList.front();
        WorkList.pop_front();
        processWorkItem(Edge);
    }

    Solved = true;
}

void RHSSolver::processWorkItem(const PathEdge &Edge) {
    const llvm::Instruction *s_p = Edge.Entry;
    const Fact &d1 = Edge.EntryFact;
    const llvm::Instruction *n = Edge.Target;
    const Fact &d2 = Edge.TargetFact;

    // Case A: n is a Call instruction
    if (G.isCall(n)) {
        const llvm::Instruction *c = n;
        const llvm::Instruction *r_c = G.getReturnSite(c);

        // 1. Call-to-Return (propagate caller locals bypassing callee)
        if (r_c) {
            for (const Fact &d3 : FF.getCallToReturnFlow(c, r_c, d2)) {
                propagate(s_p, d1, r_c, d3);
            }
        }

        // 2. Summary Edge Reuse
        if (r_c) {
            auto it = SummaryEdges.find(c);
            if (it != SummaryEdges.end()) {
                auto fit = it->second.find(d2);
                if (fit != it->second.end()) {
                    for (const Fact &d3 : fit->second) {
                        propagate(s_p, d1, r_c, d3);
                    }
                }
            }
        }

        // 3. Call-to-Start (invoking each defined candidate callee)
        for (const llvm::Function *Callee : G.getCallees(c, /*DefinedOnly=*/true)) {
            const llvm::Instruction *s_q = G.getEntryNode(Callee);
            if (!s_q) continue;

            for (const Fact &d3 : FF.getCallToStartFlow(c, Callee, d2)) {
                // Record caller in Incoming
                auto &IncList = Incoming[s_q][d3];
                std::pair<const llvm::Instruction*, Fact> CallerPair = {c, d2};
                if (std::find(IncList.begin(), IncList.end(), CallerPair) == IncList.end()) {
                    IncList.push_back(CallerPair);
                }

                // Propagate callee entry edge
                ActiveEntryFacts.insert({s_q, d3});
                propagate(s_q, d3, s_q, d3);

                // If callee already has EndSummary for <s_q, d3>, reuse them
                auto eit = EndSummary.find(s_q);
                if (eit != EndSummary.end()) {
                    auto fit = eit->second.find(d3);
                    if (fit != eit->second.end()) {
                        for (const auto &ExitPair : fit->second) {
                            const llvm::Instruction *e_q = ExitPair.first;
                            const Fact &d4 = ExitPair.second;
                            if (r_c) {
                                for (const Fact &d5 : FF.getReturnFlow(c, Callee, e_q, r_c, d4)) {
                                    if (SummaryEdges[c][d2].insert(d5).second) {
                                        SummaryEdgeCount++;
                                    }
                                    propagate(s_p, d1, r_c, d5);
                                }
                            }
                        }
                    }
                }
            }
        }
        return;
    }

    // Case B: n is a Return/Exit instruction
    if (G.isReturn(n)) {
        const llvm::Instruction *e_p = n;

        // 1. Record in EndSummary
        auto &EndList = EndSummary[s_p][d1];
        std::pair<const llvm::Instruction*, Fact> ExitPair = {e_p, d2};
        if (std::find(EndList.begin(), EndList.end(), ExitPair) == EndList.end()) {
            EndList.push_back(ExitPair);
        }

        // 2. Propagate to all callers waiting for <s_p, d1>
        auto init = Incoming.find(s_p);
        if (init != Incoming.end()) {
            auto fit = init->second.find(d1);
            if (fit != init->second.end()) {
                const llvm::Function *p = e_p->getFunction();

                for (const auto &CallerPair : fit->second) {
                    const llvm::Instruction *c = CallerPair.first;
                    const Fact &d_in = CallerPair.second;
                    const llvm::Instruction *r_c = G.getReturnSite(c);
                    if (!r_c) continue;

                    for (const Fact &d3 : FF.getReturnFlow(c, p, e_p, r_c, d2)) {
                        if (SummaryEdges[c][d_in].insert(d3).second) {
                            SummaryEdgeCount++;
                        }

                        // For each caller path edge <s_caller, d0> -> <c, d_in>:
                        auto cpit = CallToPathEdges.find({c, d_in});
                        if (cpit != CallToPathEdges.end()) {
                            for (const auto &CallerEntry : cpit->second) {
                                propagate(CallerEntry.first, CallerEntry.second, r_c, d3);
                            }
                        }
                    }
                }
            }
        }
        return;
    }

    // Case C: n is a Normal intraprocedural instruction
    for (const llvm::Instruction *m : G.getIntraSuccs(n)) {
        for (const Fact &d3 : FF.getIntraFlow(n, m, d2)) {
            propagate(s_p, d1, m, d3);
        }
    }
}

FactSet RHSSolver::getReachingFactsAt(const llvm::Instruction *I) const {
    auto it = ReachingFacts.find(I);
    if (it != ReachingFacts.end()) {
        return it->second;
    }
    return {};
}

std::set<int64_t> RHSSolver::getReachingIndicesAt(const llvm::Instruction *I, const llvm::Value *IndexVal) const {
    return getReachingIndices(getReachingFactsAt(I), IndexVal);
}

std::set<TypeKind> RHSSolver::getReachingTypesAt(const llvm::Instruction *I, const llvm::Value *Val) const {
    return getReachingTypeKinds(getReachingFactsAt(I), Val);
}

void RHSSolver::printStats(llvm::raw_ostream &OS) const {
    OS << "=== RHSSolver Statistics ===\n";
    OS << "  Solved               : " << (Solved ? "yes" : "no") << "\n";
    OS << "  Total Path Edges     : " << AllPathEdges.size() << "\n";
    OS << "  Total Summary Edges  : " << SummaryEdgeCount << "\n";
    OS << "  Active Entry Facts   : " << ActiveEntryFacts.size() << "\n";
    OS << "  Instructions Reached : " << ReachingFacts.size() << "\n";
}

} // namespace wasm_analysis
