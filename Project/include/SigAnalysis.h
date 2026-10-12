#ifndef WASM_ANALYSIS_SIGANALYSIS_H
#define WASM_ANALYSIS_SIGANALYSIS_H

#include "CallGraph.h"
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

namespace wasm_analysis {

/// Categories of call site resolution.
enum class ResolutionCategory {
    Direct,             ///< Call was already direct in the input LLVM IR.
    ResolvedConstIndex, ///< Table indirect with constant index resolved to a single target function.
    ResolvedSingle,     ///< Table indirect with variable index resolved to a single target function via unique matching signature.
    ResolvedMulti,      ///< Table indirect matching multiple functions with compatible signatures.
    Unresolved          ///< Table indirect matching 0 functions, out of bounds/null slot, or untraced pointer.
};

const char *toString(ResolutionCategory Cat);

/// Detailed resolution information for a single call site.
struct CallSiteResolution {
    const CallSiteInfo *siteInfo = nullptr;
    ResolutionCategory category = ResolutionCategory::Unresolved;
    std::vector<llvm::Function*> candidates; // deterministically sorted by getName()
    llvm::Function *singleTarget = nullptr;  // set if category is ResolvedConstIndex or ResolvedSingle
    std::string reason;

    bool isDevirtualizable() const {
        return category == ResolutionCategory::ResolvedConstIndex ||
               category == ResolutionCategory::ResolvedSingle;
    }
};

/// Summary result of running signature analysis across an entire module.
struct SigAnalysisResult {
    std::vector<CallSiteResolution> resolutions;
    unsigned directCount = 0;
    unsigned constIndexCount = 0;
    unsigned resolvedSingleCount = 0;
    unsigned resolvedMultiCount = 0;
    unsigned unresolvedCount = 0;

    unsigned totalIndirectSites() const {
        return constIndexCount + resolvedSingleCount + resolvedMultiCount + unresolvedCount;
    }

    unsigned totalDevirtualizable() const {
        return constIndexCount + resolvedSingleCount;
    }

    const CallSiteResolution *getResolution(const llvm::CallBase *CB) const;

    void dumpSummary(llvm::raw_ostream &OS) const;
};

/// Signature analysis pass for WebAssembly LLVM IR.
class SigAnalysis {
public:
    /// Run signature analysis on Module, updating the CallGraph with refined candidate sets.
    static SigAnalysisResult run(llvm::Module &M, const TableInfo &Table, CallGraph &CG);
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_SIGANALYSIS_H
