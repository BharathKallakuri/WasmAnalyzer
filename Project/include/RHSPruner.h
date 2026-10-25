#ifndef WASM_ANALYSIS_RHSPRUNER_H
#define WASM_ANALYSIS_RHSPRUNER_H

#include "CallGraph.h"
#include "FlowFunctions.h"
#include "ICFG.h"
#include "RHSSolver.h"
#include "TableInfo.h"

#include <llvm/IR/Instructions.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>

#include <vector>

namespace wasm_analysis {

/// Statistics recorded during the RHS Pruner pass.
struct RHSPrunerStats {
    unsigned indirectSitesAnalyzed = 0;
    unsigned candidateEdgesPruned = 0;
    unsigned sitesPruned = 0;
    unsigned newlyMonomorphicSites = 0;
    unsigned sitesDevirtualized = 0;
    unsigned castsInserted = 0;

    void dump(llvm::raw_ostream &OS) const;
};

/// Reps-Horwitz-Sagiv (IFDS) based Candidate Pruning and Devirtualization Pass.
class RHSPruner {
public:
    /// Runs RHS tabulation reachability analysis and prunes incompatible candidates from CG.
    /// If Devirtualize is true, any site refined to a single candidate is devirtualized in M.
    static RHSPrunerStats run(llvm::Module &M,
                              CallGraph &CG,
                              const TableInfo &Table,
                              bool Devirtualize = true,
                              bool CleanupDeadCode = true);
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_RHSPRUNER_H
