#include "RHSPruner.h"
#include "CallSiteFinder.h"
#include "Devirtualize.h"
#include "TypeDomain.h"

#include <llvm/Support/raw_ostream.h>

namespace wasm_analysis {

void RHSPrunerStats::dump(llvm::raw_ostream &OS) const {
    OS << "=== RHS Pruning Summary ===\n";
    OS << "Indirect Sites Analyzed:   " << indirectSitesAnalyzed << "\n";
    OS << "Candidate Edges Pruned:    " << candidateEdgesPruned << "\n";
    OS << "Sites With Pruned Edges:   " << sitesPruned << "\n";
    OS << "Newly Monomorphic Sites:   " << newlyMonomorphicSites << "\n";
    OS << "Sites Devirtualized:       " << sitesDevirtualized << "\n";
    OS << "Total Casts Inserted:      " << castsInserted << "\n";
}

RHSPrunerStats RHSPruner::run(llvm::Module &M,
                              CallGraph &CG,
                              const TableInfo &Table,
                              bool Devirtualize,
                              bool CleanupDeadCode) {
    RHSPrunerStats Stats;

    // 1. Build ICFG and FlowFunctions from current CallGraph
    ICFG G(M, CG);
    FlowFunctions FF(M, G);

    // 2. Execute RHS Worklist Tabulation Solver
    RHSSolver Solver(M, G, FF);
    Solver.solve();

    // 3. Collect all indirect call sites that are not yet devirtualized
    std::vector<llvm::CallBase*> IndirectCalls;
    for (const CallGraphEdge &Edge : CG.getEdges()) {
        if (Edge.isIndirect() && !Edge.isDevirtualized && Edge.site.callInst) {
            IndirectCalls.push_back(Edge.site.callInst);
        }
    }

    // 4. Inspect each indirect call site
    for (llvm::CallBase *CB : IndirectCalls) {
        CallGraphEdge *Edge = CG.getEdge(CB);
        if (!Edge || !Edge->isIndirect() || Edge->isDevirtualized || Edge->candidates.empty()) {
            continue;
        }

        Stats.indirectSitesAnalyzed++;
        size_t InitialCandidates = Edge->candidates.size();

        // Re-classify call site info in case of instruction updates
        CallSiteInfo CSI = Edge->site;
        if (!CSI.callInst) {
            CSI = CallSiteFinder::classify(*CB, Table);
        }

        bool SiteHadPruning = false;

        // Pruning Rule 1: Table-Index Domain (D_Index)
        if (CSI.isTableIndirect() && CSI.indexValue) {
            std::set<int64_t> ReachingSlots = Solver.getReachingIndicesAt(CB, CSI.indexValue);

            // SOUNDNESS INVARIANT:
            // If dataflow reachability returns no index facts (e.g. unconstrained input),
            // we conservatively do NOT prune table index candidates.
            if (!ReachingSlots.empty()) {
                std::set<const llvm::Function*> ReachingFuncs;
                for (int64_t Slot : ReachingSlots) {
                    if (Slot >= 0) {
                        if (const TableSlot *TS = Table.getSlot(static_cast<unsigned>(Slot))) {
                            if (TS->func) {
                                ReachingFuncs.insert(TS->func);
                            }
                        }
                    }
                }

                // If at least one valid function is reached via the table slots:
                if (!ReachingFuncs.empty()) {
                    std::vector<llvm::Function*> Incompatible;
                    for (llvm::Function *Cand : Edge->candidates) {
                        if (ReachingFuncs.count(Cand) == 0) {
                            Incompatible.push_back(Cand);
                        }
                    }

                    for (llvm::Function *F : Incompatible) {
                        if (CG.removeCandidate(CB, F)) {
                            Stats.candidateEdgesPruned++;
                            SiteHadPruning = true;
                        }
                    }
                }
            }
        }

        // Pruning Rule 2: Structural Parameter Type Domain (D_TypeKind)
        for (unsigned i = 0; i < CB->arg_size(); ++i) {
            const llvm::Value *Arg = CB->getArgOperand(i);
            std::set<TypeKind> ArgTypes = Solver.getReachingTypesAt(CB, Arg);
            if (ArgTypes.empty()) continue;

            std::vector<llvm::Function*> Incompatible;
            for (llvm::Function *Cand : Edge->candidates) {
                if (i < Cand->arg_size()) {
                    llvm::Type *FormalTy = Cand->getArg(i)->getType();
                    bool HasCompatibleType = false;
                    for (TypeKind TK : ArgTypes) {
                        if (isTypeCompatible(TK, FormalTy)) {
                            HasCompatibleType = true;
                            break;
                        }
                    }
                    if (!HasCompatibleType) {
                        Incompatible.push_back(Cand);
                    }
                }
            }

            for (llvm::Function *F : Incompatible) {
                if (CG.removeCandidate(CB, F)) {
                    Stats.candidateEdgesPruned++;
                    SiteHadPruning = true;
                }
            }
        }

        if (SiteHadPruning) {
            Stats.sitesPruned++;
        }

        // Devirtualization Trigger: If exactly 1 candidate remains
        if (Edge->candidates.size() == 1) {
            if (InitialCandidates > 1) {
                Stats.newlyMonomorphicSites++;
            }

            if (Devirtualize) {
                llvm::Function *Target = Edge->candidates[0];
                unsigned Casts = 0;
                llvm::CallBase *NewCB = Devirtualizer::devirtualizeCallSite(CB, Target, Casts, CleanupDeadCode);
                if (NewCB) {
                    CG.markDevirtualized(CB, Target, NewCB);
                    Stats.sitesDevirtualized++;
                    Stats.castsInserted += Casts;
                }
            }
        }
    }

    return Stats;
}

} // namespace wasm_analysis
