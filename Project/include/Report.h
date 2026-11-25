#ifndef WASM_ANALYSIS_REPORT_H
#define WASM_ANALYSIS_REPORT_H

#include "CallGraph.h"
#include "Devirtualize.h"
#include "RHSPruner.h"
#include <llvm/Support/raw_ostream.h>
#include <map>
#include <string>

namespace wasm_analysis {

/// Holds the comparison metrics across evaluation baselines:
/// - Baseline 1 (All-of-Table): Every indirect call can target any non-null table function.
/// - Baseline 2 (Signature-Filtered): Filtered by WasmSig structural type equivalence.
/// - Baseline 3 (Stage 1 Devirtualized): Single-target sites converted to direct calls.
/// - Baseline 4 (Stage 2 RHS Pruned): Multi-target sites refined using RHS interprocedural analysis.
struct ComparisonReport {
    std::string moduleName;
    CallGraphMetrics b1Metrics; // All-of-Table
    CallGraphMetrics b2Metrics; // Signature-Filtered
    CallGraphMetrics b3Metrics; // Stage 1 Devirtualized
    DevirtualizeStats devirtStats;

    bool hasBaseline4 = false;
    CallGraphMetrics b4Metrics; // Stage 2 Post-RHS Pruned
    RHSPrunerStats rhsStats;

    // Stage 3 Taint Analysis Metrics
    bool hasTaint = false;
    unsigned taintTotalFindings = 0;
    unsigned taintCWE134 = 0;
    unsigned taintCWE369 = 0;
    unsigned taintCWE121 = 0;
    std::map<std::string, unsigned> taintCountsByCWE;
    unsigned taintNaiveTotalFindings = 0;
    unsigned taintNaiveFalsePositives = 0;

    void setTaintResults(unsigned total, unsigned cwe134, unsigned cwe369, unsigned cwe121, unsigned naiveTotal = 0) {
        hasTaint = true;
        taintTotalFindings = total;
        taintCWE134 = cwe134;
        taintCWE369 = cwe369;
        taintCWE121 = cwe121;
        taintNaiveTotalFindings = naiveTotal;
        taintNaiveFalsePositives = (naiveTotal > total) ? (naiveTotal - total) : 0;
    }

    void setTaintResults(unsigned total, const std::map<std::string, unsigned> &countsByCWE, unsigned naiveTotal = 0) {
        auto getCount = [&](const char *Key) -> unsigned {
            auto It = countsByCWE.find(Key);
            return It != countsByCWE.end() ? It->second : 0;
        };
        setTaintResults(total, getCount("CWE-134"), getCount("CWE-369"), getCount("CWE-121"), naiveTotal);
        taintCountsByCWE = countsByCWE;
    }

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

    int rhsVsDevirtEdgeReduction() const {
        return static_cast<int>(b3Metrics.totalIndirectEdges) -
               static_cast<int>(b4Metrics.totalIndirectEdges);
    }

    double rhsVsDevirtPct() const {
        if (b3Metrics.totalIndirectEdges == 0)
            return 0.0;
        return 100.0 * rhsVsDevirtEdgeReduction() / b3Metrics.totalIndirectEdges;
    }

    int overallEdgeReduction() const {
        unsigned finalEdges = hasBaseline4 ? b4Metrics.totalIndirectEdges : b3Metrics.totalIndirectEdges;
        return static_cast<int>(b1Metrics.totalIndirectEdges) -
               static_cast<int>(finalEdges);
    }

    double overallPct() const {
        if (b1Metrics.totalIndirectEdges == 0)
            return 0.0;
        return 100.0 * overallEdgeReduction() / b1Metrics.totalIndirectEdges;
    }

    /// Prints a formatted comparative shrinkage table to OS.
    void dumpText(llvm::raw_ostream &OS) const;

    /// Emits structured JSON containing baselines and shrinkage metrics.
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

    static ComparisonReport generate(const std::string &ModuleName,
                                     const CallGraph &B1,
                                     const CallGraph &B2,
                                     const CallGraph &B3,
                                     const DevirtualizeStats &DStats,
                                     const CallGraph &B4,
                                     const RHSPrunerStats &RStats);
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_REPORT_H
