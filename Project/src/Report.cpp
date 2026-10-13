#include "Report.h"
#include <llvm/Support/FileSystem.h>
#include <llvm/Support/Format.h>
#include <llvm/Support/FormatVariadic.h>
#include <llvm/Support/raw_ostream.h>

namespace wasm_analysis {

ComparisonReport ReportGenerator::generate(const std::string &ModuleName,
                                           const CallGraph &B1,
                                           const CallGraph &B2,
                                           const CallGraph &B3,
                                           const DevirtualizeStats &DStats) {
    ComparisonReport Rep;
    Rep.moduleName = ModuleName;
    Rep.b1Metrics = B1.computeMetrics();
    Rep.b2Metrics = B2.computeMetrics();
    Rep.b3Metrics = B3.computeMetrics();
    Rep.devirtStats = DStats;
    return Rep;
}

void ComparisonReport::dumpText(llvm::raw_ostream &OS) const {
    OS << "================================================================================\n";
    OS << "                    INDIRECT CALL RESOLUTION REPORT\n";
    if (!moduleName.empty()) {
        OS << " Module: " << moduleName << "\n";
    }
    OS << "================================================================================\n";
    OS << llvm::formatv("{0,-30} {1,-16} {2,-16} {3,-16}\n", "Metric", "Baseline 1", "Baseline 2", "Baseline 3");
    OS << llvm::formatv("{0,-30} {1,-16} {2,-16} {3,-16}\n", "", "(All-of-Table)", "(Sig-Filtered)", "(Devirtualized)");
    OS << "--------------------------------------------------------------------------------\n";

    auto printRowU = [&](const char *label, unsigned v1, unsigned v2, unsigned v3) {
        OS << llvm::formatv("{0,-30} {1,-16} {2,-16} {3,-16}\n", label, v1, v2, v3);
    };

    auto printRowF = [&](const char *label, double v1, double v2, double v3) {
        std::string s1, s2, s3;
        llvm::raw_string_ostream ss1(s1), ss2(s2), ss3(s3);
        ss1 << llvm::format("%.2f", v1);
        ss2 << llvm::format("%.2f", v2);
        ss3 << llvm::format("%.2f", v3);
        OS << llvm::formatv("{0,-30} {1,-16} {2,-16} {3,-16}\n", label, ss1.str(), ss2.str(), ss3.str());
    };

    printRowU("Total Call Sites:", b1Metrics.totalCallSites, b2Metrics.totalCallSites, b3Metrics.totalCallSites);
    printRowU("  Direct Call Sites:", b1Metrics.directCallSites, b2Metrics.directCallSites, b3Metrics.directCallSites);
    printRowU("  Indirect Call Sites:", b1Metrics.totalIndirectSites, b2Metrics.totalIndirectSites, b3Metrics.totalIndirectSites);
    printRowU("Total Indirect Target Edges:", b1Metrics.totalIndirectEdges, b2Metrics.totalIndirectEdges, b3Metrics.totalIndirectEdges);
    printRowF("Avg Targets / Indirect Site:", b1Metrics.avgCandidatesPerIndirect, b2Metrics.avgCandidatesPerIndirect, b3Metrics.avgCandidatesPerIndirect);
    printRowU("Max Targets / Indirect Site:", b1Metrics.maxCandidatesPerIndirect, b2Metrics.maxCandidatesPerIndirect, b3Metrics.maxCandidatesPerIndirect);
    printRowU("Monomorphic Sites (== 1):", b1Metrics.monomorphicSites, b2Metrics.monomorphicSites, b3Metrics.monomorphicSites);
    printRowU("Multi-Target Sites (> 1):", b1Metrics.multiTargetSites, b2Metrics.multiTargetSites, b3Metrics.multiTargetSites);
    printRowU("Zero-Target Sites (== 0):", b1Metrics.zeroTargetSites, b2Metrics.zeroTargetSites, b3Metrics.zeroTargetSites);

    OS << "--------------------------------------------------------------------------------\n";
    OS << "Call Graph Shrinkage Summary:\n";

    std::string s_b1b2, s_b2b3, s_overall;
    llvm::raw_string_ostream oss1(s_b1b2), oss2(s_b2b3), oss3(s_overall);
    oss1 << llvm::format("-%d edges (-%.1f%%)", sigVsTableEdgeReduction(), sigVsTablePct());
    oss2 << llvm::format("-%d edges (-%.1f%%)", devirtVsSigEdgeReduction(), devirtVsSigPct());
    oss3 << llvm::format("-%d edges (-%.1f%%)", overallEdgeReduction(), overallPct());

    OS << "  Signature Filtering vs Table (B1 -> B2): " << oss1.str() << "\n";
    OS << "  Devirtualization vs Signature (B2 -> B3): " << oss2.str() << "\n";
    OS << "  Overall Reduction             (B1 -> B3): " << oss3.str() << "\n";
    if (devirtStats.sitesDevirtualized > 0) {
        OS << "  Devirtualized Calls: " << devirtStats.sitesDevirtualized
           << " (" << devirtStats.constIndexDevirtualized << " const index, "
           << devirtStats.singleSigDevirtualized << " unique sig)\n";
        OS << "  Casts Inserted:      " << devirtStats.castsInserted << "\n";
    }
    OS << "================================================================================\n";
}

static void dumpMetricsJSON(llvm::raw_ostream &OS, const CallGraphMetrics &M) {
    std::string avgStr;
    llvm::raw_string_ostream AvgSS(avgStr);
    AvgSS << llvm::format("%.2f", M.avgCandidatesPerIndirect);

    OS << "    \"total_call_sites\": " << M.totalCallSites << ",\n";
    OS << "    \"direct_call_sites\": " << M.directCallSites << ",\n";
    OS << "    \"indirect_call_sites\": " << M.totalIndirectSites << ",\n";
    OS << "    \"total_indirect_edges\": " << M.totalIndirectEdges << ",\n";
    OS << "    \"avg_candidates_per_indirect\": " << AvgSS.str() << ",\n";
    OS << "    \"max_candidates_per_indirect\": " << M.maxCandidatesPerIndirect << ",\n";
    OS << "    \"monomorphic_sites\": " << M.monomorphicSites << ",\n";
    OS << "    \"multi_target_sites\": " << M.multiTargetSites << ",\n";
    OS << "    \"zero_target_sites\": " << M.zeroTargetSites << "\n";
}

void ComparisonReport::dumpJSON(llvm::raw_ostream &OS) const {
    std::string s_pct1, s_pct2, s_pct3;
    llvm::raw_string_ostream ss1(s_pct1), ss2(s_pct2), ss3(s_pct3);
    ss1 << llvm::format("%.2f", sigVsTablePct());
    ss2 << llvm::format("%.2f", devirtVsSigPct());
    ss3 << llvm::format("%.2f", overallPct());

    OS << "{\n";
    OS << "  \"module\": \"" << moduleName << "\",\n";
    OS << "  \"baseline_1_all_of_table\": {\n";
    dumpMetricsJSON(OS, b1Metrics);
    OS << "  },\n";
    OS << "  \"baseline_2_signature_only\": {\n";
    dumpMetricsJSON(OS, b2Metrics);
    OS << "  },\n";
    OS << "  \"baseline_3_devirtualized\": {\n";
    dumpMetricsJSON(OS, b3Metrics);
    OS << "  },\n";
    OS << "  \"shrinkage\": {\n";
    OS << "    \"sig_vs_table_edge_reduction\": " << sigVsTableEdgeReduction() << ",\n";
    OS << "    \"sig_vs_table_pct\": " << ss1.str() << ",\n";
    OS << "    \"devirt_vs_sig_edge_reduction\": " << devirtVsSigEdgeReduction() << ",\n";
    OS << "    \"devirt_vs_sig_pct\": " << ss2.str() << ",\n";
    OS << "    \"overall_edge_reduction\": " << overallEdgeReduction() << ",\n";
    OS << "    \"overall_pct\": " << ss3.str() << "\n";
    OS << "  },\n";
    OS << "  \"devirtualization\": {\n";
    OS << "    \"sites_devirtualized\": " << devirtStats.sitesDevirtualized << ",\n";
    OS << "    \"const_index_devirtualized\": " << devirtStats.constIndexDevirtualized << ",\n";
    OS << "    \"single_sig_devirtualized\": " << devirtStats.singleSigDevirtualized << ",\n";
    OS << "    \"casts_inserted\": " << devirtStats.castsInserted << "\n";
    OS << "  }\n";
    OS << "}\n";
}

bool ComparisonReport::writeJSON(const std::string &Filename) const {
    std::error_code EC;
    llvm::raw_fd_ostream OS(Filename, EC, llvm::sys::fs::OF_Text);
    if (EC) {
        return false;
    }
    dumpJSON(OS);
    return true;
}

} // namespace wasm_analysis
