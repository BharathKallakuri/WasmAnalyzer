#ifndef WASM_ANALYSIS_DEVIRTUALIZE_H
#define WASM_ANALYSIS_DEVIRTUALIZE_H

#include "CallGraph.h"
#include "SigAnalysis.h"
#include <llvm/IR/Instructions.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>

namespace wasm_analysis {

/// Statistics on the devirtualization pass.
struct DevirtualizeStats {
    unsigned sitesDevirtualized = 0;
    unsigned constIndexDevirtualized = 0;
    unsigned singleSigDevirtualized = 0;
    unsigned castsInserted = 0;

    void dump(llvm::raw_ostream &OS) const;
};

/// Devirtualization transform pass.
/// Rewrites resolved single-target indirect calls (ResolvedConstIndex and ResolvedSingle)
/// to direct calls, inserting argument and return value casts where types differ.
class Devirtualizer {
public:
    /// Devirtualize a single CallBase to Target function.
    /// Inserts casts if formal parameter or return types differ from the call site.
    /// Returns the new CallBase instruction, or nullptr on failure.
    static llvm::CallBase *devirtualizeCallSite(llvm::CallBase *CB,
                                                llvm::Function *Target,
                                                unsigned &CastsInserted,
                                                bool CleanupDeadCode = true);

    /// Runs devirtualization across all devirtualizable call sites in SigAnalysisResult.
    /// Modifies the Module in place and updates the CallGraph.
    static DevirtualizeStats run(llvm::Module &M,
                                 const SigAnalysisResult &SigResult,
                                 CallGraph &CG,
                                 bool CleanupDeadCode = true);
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_DEVIRTUALIZE_H
