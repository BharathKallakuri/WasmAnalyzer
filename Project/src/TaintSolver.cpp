#include "TaintSolver.h"

#include <llvm/IR/Instructions.h>
#include <llvm/Support/raw_ostream.h>

#include <algorithm>

namespace wasm_analysis {

TaintSolver::TaintSolver(const llvm::Module &M, const ICFG &G, const TaintFlowFunctions &TFF)
    : M(M), G(G), TFF(TFF) {}

void TaintSolver::addEntryPoint(const llvm::Function *F) {
    if (!F) return;
    if (std::find(EntryPoints.begin(), EntryPoints.end(), F) == EntryPoints.end()) {
        EntryPoints.push_back(F);
    }
}

void TaintSolver::propagate(const llvm::Instruction *Entry, const TaintFact &EntryFact,
                           const llvm::Instruction *Target, const TaintFact &TargetFact,
                           const llvm::Instruction *PredInst, const TaintFact &PredFact) {
    if (!Entry || !Target) return;

    TaintPathEdge Edge(Entry, EntryFact, Target, TargetFact);
    if (AllPathEdges.insert(Edge).second) {
        WorkList.push_back(Edge);

        // Fast lookup for caller path edges
        if (G.isCall(Target)) {
            CallToPathEdges[{Target, TargetFact}].push_back({Entry, EntryFact});
        }

        // Record predecessor edge for trace reconstruction
        if (PredInst) {
            Predecessors[{Target, TargetFact}] = {PredInst, PredFact};
        }

        // Record reaching fact
        if (!TargetFact.isZero() && ActiveEntryFacts.count({Entry, EntryFact})) {
            ReachingFacts[Target].insert(TargetFact);
        }
    }
}

void TaintSolver::solve() {
    if (Solved) return;

    // 1. Determine entry points
    if (EntryPoints.empty()) {
        const llvm::Function *OrigMainF = M.getFunction("__original_main");
        const llvm::Function *MainF = M.getFunction("main");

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

        // Fallback: all defined functions
        if (EntryPoints.empty()) {
            EntryPoints = G.getDefinedFunctions();
        }
    }

    // 2. Initialize worklist with <s_root, 0> -> <s_root, 0> for all entry points
    TaintFact Zero = TaintFact::getZero();
    for (const llvm::Function *RootF : EntryPoints) {
        const llvm::Instruction *s_root = G.getEntryNode(RootF);
        if (s_root) {
            ActiveEntryFacts.insert({s_root, Zero});
            propagate(s_root, Zero, s_root, Zero);
        }
    }

    // 3. Worklist loop
    while (!WorkList.empty()) {
        TaintPathEdge Edge = WorkList.front();
        WorkList.pop_front();
        processWorkItem(Edge);
    }

    Solved = true;
}

void TaintSolver::processWorkItem(const TaintPathEdge &Edge) {
    const llvm::Instruction *s_p = Edge.Entry;
    const TaintFact &d1 = Edge.EntryFact;
    const llvm::Instruction *n = Edge.Target;
    const TaintFact &d2 = Edge.TargetFact;

    // Case A: n is a Call instruction
    if (G.isCall(n)) {
        const llvm::Instruction *c = n;
        const auto *CB = llvm::cast<llvm::CallBase>(c);
        const llvm::Instruction *r_c = G.getReturnSite(c);

        // 1. Call-to-Return (propagate caller locals & stack slots bypassing callee)
        if (r_c) {
            for (const TaintFact &d3 : TFF.getCallToReturnFlow(CB, r_c, d2)) {
                propagate(s_p, d1, r_c, d3, c, d2);
            }
        }

        // 2. Summary Edge Reuse
        if (r_c) {
            auto it = SummaryEdges.find(c);
            if (it != SummaryEdges.end()) {
                auto fit = it->second.find(d2);
                if (fit != it->second.end()) {
                    for (const TaintFact &d3 : fit->second) {
                        propagate(s_p, d1, r_c, d3, c, d2);
                    }
                }
            }
        }

        // 3. Call-to-Start (invoking each defined candidate callee)
        for (const llvm::Function *Callee : G.getCallees(c, /*DefinedOnly=*/true)) {
            const llvm::Instruction *s_q = G.getEntryNode(Callee);
            if (!s_q) continue;

            for (const TaintFact &d3 : TFF.getCallToStartFlow(CB, Callee, d2)) {
                // Record caller in Incoming
                auto &IncList = Incoming[s_q][d3];
                std::pair<const llvm::Instruction*, TaintFact> CallerPair = {c, d2};
                if (std::find(IncList.begin(), IncList.end(), CallerPair) == IncList.end()) {
                    IncList.push_back(CallerPair);
                }

                // Propagate callee entry edge
                ActiveEntryFacts.insert({s_q, d3});
                propagate(s_q, d3, s_q, d3, c, d2);

                // If callee already has EndSummary for <s_q, d3>, reuse them
                auto eit = EndSummary.find(s_q);
                if (eit != EndSummary.end()) {
                    auto fit = eit->second.find(d3);
                    if (fit != eit->second.end()) {
                        for (const auto &ExitPair : fit->second) {
                            const llvm::Instruction *e_q = ExitPair.first;
                            const TaintFact &d4 = ExitPair.second;
                            if (r_c) {
                                for (const TaintFact &d5 : TFF.getReturnFlow(CB, Callee, e_q, r_c, d4)) {
                                    if (SummaryEdges[c][d2].insert(d5).second) {
                                        SummaryEdgeCount++;
                                    }
                                    propagate(s_p, d1, r_c, d5, e_q, d4);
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
        std::pair<const llvm::Instruction*, TaintFact> ExitPair = {e_p, d2};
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
                    const auto *CB = llvm::cast<llvm::CallBase>(c);
                    const TaintFact &d_in = CallerPair.second;
                    const llvm::Instruction *r_c = G.getReturnSite(c);
                    if (!r_c) continue;

                    for (const TaintFact &d3 : TFF.getReturnFlow(CB, p, e_p, r_c, d2)) {
                        if (SummaryEdges[c][d_in].insert(d3).second) {
                            SummaryEdgeCount++;
                        }

                        // For each caller path edge <s_caller, d0> -> <c, d_in>:
                        auto cpit = CallToPathEdges.find({c, d_in});
                        if (cpit != CallToPathEdges.end()) {
                            for (const auto &CallerEntry : cpit->second) {
                                propagate(CallerEntry.first, CallerEntry.second, r_c, d3, e_p, d2);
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
        for (const TaintFact &d3 : TFF.getIntraFlow(n, m, d2)) {
            propagate(s_p, d1, m, d3, n, d2);
        }
    }
}

TaintFactSet TaintSolver::getReachingTaintsAt(const llvm::Instruction *I) const {
    auto it = ReachingFacts.find(I);
    if (it != ReachingFacts.end()) {
        return it->second;
    }
    return {};
}

bool TaintSolver::isTaintedAt(const llvm::Instruction *I, const llvm::Value *V) const {
    if (!I || !V) return false;
    auto it = ReachingFacts.find(I);
    if (it == ReachingFacts.end()) return false;
    for (const auto &F : it->second) {
        if (F.isRegister() && F.getValue() == V) return true;
    }
    return false;
}

bool TaintSolver::isOffsetTaintedAt(const llvm::Instruction *I, int64_t Offset) const {
    if (!I) return false;
    auto it = ReachingFacts.find(I);
    if (it == ReachingFacts.end()) return false;
    for (const auto &F : it->second) {
        if (F.isStackSlot() && F.getStackOffset() == Offset) return true;
    }
    return false;
}

const TaintFact *TaintSolver::getTaintFactAt(const llvm::Instruction *I, const llvm::Value *V) const {
    if (!I || !V) return nullptr;
    auto it = ReachingFacts.find(I);
    if (it == ReachingFacts.end()) return nullptr;
    for (const auto &F : it->second) {
        if (F.isRegister() && F.getValue() == V) return &F;
    }
    return nullptr;
}

std::vector<const llvm::Instruction*> TaintSolver::getTaintTrace(
    const llvm::Instruction *SinkInst, const TaintFact &TargetFact) const {
    std::vector<const llvm::Instruction*> Trace;
    if (!SinkInst) return Trace;

    std::set<std::pair<const llvm::Instruction*, TaintFact>> Visited;
    std::pair<const llvm::Instruction*, TaintFact> Curr = {SinkInst, TargetFact};

    Trace.push_back(SinkInst);
    Visited.insert(Curr);

    while (true) {
        auto pit = Predecessors.find(Curr);
        if (pit == Predecessors.end()) break;

        const auto &Pred = pit->second;
        if (Visited.count(Pred)) break; // cycle prevention
        Visited.insert(Pred);

        if (Pred.first && Pred.first != Trace.back()) {
            Trace.push_back(Pred.first);
        }

        if (Pred.second.isZero()) break;
        Curr = Pred;
    }

    std::reverse(Trace.begin(), Trace.end());
    return Trace;
}

std::vector<const llvm::Instruction*> TaintSolver::getTaintTrace(
    const llvm::Instruction *SinkInst, const llvm::Value *SinkVal) const {
    const TaintFact *Fact = getTaintFactAt(SinkInst, SinkVal);
    if (!Fact) return {};
    return getTaintTrace(SinkInst, *Fact);
}

void TaintSolver::printStats(llvm::raw_ostream &OS) const {
    OS << "=== TaintSolver Statistics ===\n";
    OS << "  Solved               : " << (Solved ? "yes" : "no") << "\n";
    OS << "  Total Path Edges     : " << AllPathEdges.size() << "\n";
    OS << "  Total Summary Edges  : " << SummaryEdgeCount << "\n";
    OS << "  Active Entry Facts   : " << ActiveEntryFacts.size() << "\n";
    OS << "  Instructions Reached : " << ReachingFacts.size() << "\n";
}

} // namespace wasm_analysis
