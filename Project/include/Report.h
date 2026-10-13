#ifndef WASM_ANALYSIS_REPORT_H
#define WASM_ANALYSIS_REPORT_H

#include "CallGraph.h"
#include "Devirtualize.h"
#include <llvm/Support/raw_ostream.h>
#include <string>

namespace wasm_analysis {

/// Holds the comparison metrics across the three evaluation baselines:
/// - Baseline 1 (All-of-Table): Every indirect call can target any non-null table function.
/// - Baseline 2 (Signature-Filtered): Filtered by WasmSig structural type equivalence.
/// - Baseline 3 (Final Devirtualized): Single-target sites converted to direct calls, multi-target sites preserved.
struct ComparisonReport {
    std::string moduleName;
    CallGraphMetrics b1Metrics; // All-of-Table
    CallGraphMetrics b2Metrics; // Signature-Filtered
    CallGraphMetrics b3Metrics; // Final Devirtualized
    DevirtualizeStats devirtStats;

    int sigVsTableEdgeReduction() const {
        return static_cast<int>(b1Metrics.totalIndirectEdges) -
               static_cast<int>(b2Metrics.totalIndirectEdges);
    }

    double sigVsTablePct() const {
        if (b1Metrics.totalIndirectEdges == 0)
            return 0.0;
        return 100.0 * sigVsTableEdgeReduction() / b1Metrics.totalIndirectEdges;
    }

    int devirtVsSigEdgeReduction() const {
        return static_cast<int>(b2Metrics.totalIndirectEdges) -
               static_cast<int>(b3Metrics.totalIndirectEdges);
    }

    double devirtVsSigPct() const {
        if (b2Metrics.totalIndirectEdges == 0)
            return 0.0;
        return 100.0 * devirtVsSigEdgeReduction() / b2Metrics.totalIndirectEdges;
    }

    int overallEdgeReduction() const {
        return static_cast<int>(b1Metrics.totalIndirectEdges) -
               static_cast<int>(b3Metrics.totalIndirectEdges);
    }

    double overallPct() const {
        if (b1Metrics.totalIndirectEdges == 0)
            return 0.0;
        return 100.0 * overallEdgeReduction() / b1Metrics.totalIndirectEdges;
    }

    /// Prints a formatted comparative shrinkage table to OS.
    void dumpText(llvm::raw_ostream &OS) const;

    /// Emits structured JSON containing all three baselines and shrinkage metrics.
    void dumpJSON(llvm::raw_ostream &OS) const;

    /// Writes JSON report to a file.
    bool writeJSON(const std::string &Filename) const;
};

class ReportGenerator {
public:
    static ComparisonReport generate(const std::string &ModuleName,
                                     const CallGraph &B1,
                                     const CallGraph &B2,
                                     const CallGraph &B3,
                                     const DevirtualizeStats &DStats);
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_REPORT_H
