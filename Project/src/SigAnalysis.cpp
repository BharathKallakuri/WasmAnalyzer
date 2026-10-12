#include "SigAnalysis.h"
#include <llvm/Support/Format.h>
#include <llvm/Support/raw_ostream.h>
#include <algorithm>

namespace wasm_analysis {

const char *toString(ResolutionCategory Cat) {
    switch (Cat) {
    case ResolutionCategory::Direct:
        return "Direct";
    case ResolutionCategory::ResolvedConstIndex:
        return "ResolvedConstIndex";
    case ResolutionCategory::ResolvedSingle:
        return "ResolvedSingle";
    case ResolutionCategory::ResolvedMulti:
        return "ResolvedMulti";
    case ResolutionCategory::Unresolved:
        return "Unresolved";
    }
    return "Unknown";
}

const CallSiteResolution *SigAnalysisResult::getResolution(const llvm::CallBase *CB) const {
    for (const auto &Res : resolutions) {
        if (Res.siteInfo && Res.siteInfo->callInst == CB) {
            return &Res;
        }
    }
    return nullptr;
}

void SigAnalysisResult::dumpSummary(llvm::raw_ostream &OS) const {
    unsigned total = resolutions.size();
    unsigned devirt = totalDevirtualizable();
    double devirtPct = totalIndirectSites() > 0
                           ? (100.0 * devirt / totalIndirectSites())
                           : 0.0;

    std::string pctStr;
    llvm::raw_string_ostream PctSS(pctStr);
    PctSS << llvm::format("%.1f", devirtPct);

    OS << "=== SigAnalysis Summary ===\n";
    OS << "Total Call Sites:        " << total << "\n";
    OS << "  Direct Calls:          " << directCount << "\n";
    OS << "  Resolved Const Index:  " << constIndexCount << "\n";
    OS << "  Resolved Single (Sig): " << resolvedSingleCount << "\n";
    OS << "  Resolved Multi (Sig):  " << resolvedMultiCount << "\n";
    OS << "  Unresolved:            " << unresolvedCount << "\n";
    OS << "Devirtualizable Sites:   " << devirt << " (" << PctSS.str() << "% of indirect sites)\n";
}

SigAnalysisResult SigAnalysis::run(llvm::Module &/*M*/, const TableInfo &Table, CallGraph &CG) {
    SigAnalysisResult Result;

    for (const CallGraphEdge &Edge : CG.getEdges()) {
        const CallSiteInfo &CSI = Edge.site;
        CallSiteResolution Res;
        Res.siteInfo = &CSI;

        if (CSI.isDirect()) {
            Res.category = ResolutionCategory::Direct;
            if (CSI.directCallee) {
                Res.candidates.push_back(CSI.directCallee);
                Res.singleTarget = CSI.directCallee;
                Res.reason = "Direct call to @" + CSI.directCallee->getName().str();
            } else {
                Res.reason = "Direct call with null callee";
            }
            Result.directCount++;
        } else if (CSI.isTableIndirect()) {
            if (CSI.hasConstantIndex && !Table.isMutable()) {
                uint64_t idx = CSI.constantIndex;
                if (idx >= Table.size()) {
                    Res.category = ResolutionCategory::Unresolved;
                    Res.reason = "Constant index " + std::to_string(idx) + " out of bounds (runtime trap)";
                    Result.unresolvedCount++;
                } else if (Table.isSlotNull(idx)) {
                    Res.category = ResolutionCategory::Unresolved;
                    Res.reason = "Constant table slot " + std::to_string(idx) + " is null (runtime trap)";
                    Result.unresolvedCount++;
                } else {
                    llvm::Function *Target = Table.getFunction(idx);
                    WasmSig TargetSig = WasmSig::fromFunction(*Target);
                    if (CSI.expectedSig.matches(TargetSig)) {
                        Res.category = ResolutionCategory::ResolvedConstIndex;
                        Res.candidates.push_back(Target);
                        Res.singleTarget = Target;
                        Res.reason = "Constant index " + std::to_string(idx) + " -> @" +
                                     Target->getName().str() + " (" + TargetSig.toString() + ")";
                        Result.constIndexCount++;
                    } else {
                        // In WebAssembly, signature mismatch on call_indirect traps at runtime
                        Res.category = ResolutionCategory::Unresolved;
                        Res.reason = "Constant index " + std::to_string(idx) + " signature mismatch with @" +
                                     Target->getName().str() + " (runtime trap)";
                        Result.unresolvedCount++;
                    }
                }
            } else {
                // Variable index or mutable table: filter by signature
                std::set<llvm::Function*> Matched = Table.getMatchingFunctions(CSI.expectedSig);
                Res.candidates.assign(Matched.begin(), Matched.end());
                std::sort(Res.candidates.begin(), Res.candidates.end(),
                          [](const llvm::Function *A, const llvm::Function *B) {
                              return A->getName() < B->getName();
                          });

                if (Res.candidates.size() == 1) {
                    Res.category = ResolutionCategory::ResolvedSingle;
                    Res.singleTarget = Res.candidates[0];
                    Res.reason = "Unique matching signature in table: @" + Res.singleTarget->getName().str();
                    Result.resolvedSingleCount++;
                } else if (Res.candidates.size() > 1) {
                    Res.category = ResolutionCategory::ResolvedMulti;
                    Res.reason = "Multiple matching signatures in table (" +
                                 std::to_string(Res.candidates.size()) + " functions)";
                    Result.resolvedMultiCount++;
                } else {
                    Res.category = ResolutionCategory::Unresolved;
                    Res.reason = "No function in table matches signature " + CSI.expectedSig.toString();
                    Result.unresolvedCount++;
                }
            }
        } else {
            // Unresolved non-table indirect call
            Res.category = ResolutionCategory::Unresolved;
            Res.reason = "Untraced indirect call pointer";
            Result.unresolvedCount++;
        }

        // Update the CallGraph candidate set with refined candidates
        if (CSI.callInst) {
            CG.setCandidates(CSI.callInst, Res.candidates);
        }

        Result.resolutions.push_back(Res);
    }

    return Result;
}

} // namespace wasm_analysis
