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
    Rep.hasBaseline4 = false;
    return Rep;
}

ComparisonReport ReportGenerator::generate(const std::string &ModuleName,
                                           const CallGraph &B1,
                                           const CallGraph &B2,
                                           const CallGraph &B3,
                                           const DevirtualizeStats &DStats,
                                           const CallGraph &B4,
                                           const RHSPrunerStats &RStats) {
    ComparisonReport Rep;
    Rep.moduleName = ModuleName;
    Rep.b1Metrics = B1.computeMetrics();
    Rep.b2Metrics = B2.computeMetrics();
    Rep.b3Metrics = B3.computeMetrics();
    Rep.devirtStats = DStats;
    Rep.hasBaseline4 = true;
    Rep.b4Metrics = B4.computeMetrics();
    Rep.rhsStats = RStats;
    return Rep;
}

void ComparisonReport::dumpText(llvm::raw_ostream &OS) const {
    if (hasBaseline4) {
        OS << "==================================================================================================\n";
        OS << "                    INDIRECT CALL RESOLUTION REPORT (STAGES 1 & 2)\n";
    } else {
        OS << "================================================================================\n";
        OS << "                    INDIRECT CALL RESOLUTION REPORT\n";
    }
    if (!moduleName.empty()) {
        OS << " Module: " << moduleName << "\n";
    }
    if (hasBaseline4) {
        OS << "==================================================================================================\n";
        OS << llvm::formatv("{0,-30} {1,-14} {2,-14} {3,-14} {4,-14}\n", "Metric", "Baseline 1", "Baseline 2", "Baseline 3", "Baseline 4");
        OS << llvm::formatv("{0,-30} {1,-14} {2,-14} {3,-14} {4,-14}\n", "", "(All-of-Table)", "(Sig-Filtered)", "(Stage1 Devirt)", "(RHS-Pruned)");
        OS << "--------------------------------------------------------------------------------------------------\n";
    } else {
        OS << "================================================================================\n";
        OS << llvm::formatv("{0,-30} {1,-16} {2,-16} {3,-16}\n", "Metric", "Baseline 1", "Baseline 2", "Baseline 3");
        OS << llvm::formatv("{0,-30} {1,-16} {2,-16} {3,-16}\n", "", "(All-of-Table)", "(Sig-Filtered)", "(Devirtualized)");
        OS << "--------------------------------------------------------------------------------\n";
    }

    auto printRowU = [&](const char *label, unsigned v1, unsigned v2, unsigned v3, unsigned v4) {
        if (hasBaseline4) {
            OS << llvm::formatv("{0,-30} {1,-14} {2,-14} {3,-14} {4,-14}\n", label, v1, v2, v3, v4);
        } else {
            OS << llvm::formatv("{0,-30} {1,-16} {2,-16} {3,-16}\n", label, v1, v2, v3);
        }
    };

    auto printRowF = [&](const char *label, double v1, double v2, double v3, double v4) {
        std::string s1, s2, s3, s4;
        llvm::raw_string_ostream ss1(s1), ss2(s2), ss3(s3), ss4(s4);
        ss1 << llvm::format("%.2f", v1);
        ss2 << llvm::format("%.2f", v2);
        ss3 << llvm::format("%.2f", v3);
        ss4 << llvm::format("%.2f", v4);
        if (hasBaseline4) {
            OS << llvm::formatv("{0,-30} {1,-14} {2,-14} {3,-14} {4,-14}\n", label, ss1.str(), ss2.str(), ss3.str(), ss4.str());
        } else {
            OS << llvm::formatv("{0,-30} {1,-16} {2,-16} {3,-16}\n", label, ss1.str(), ss2.str(), ss3.str());
        }
    };

    printRowU("Total Call Sites:", b1Metrics.totalCallSites, b2Metrics.totalCallSites, b3Metrics.totalCallSites, b4Metrics.totalCallSites);
    printRowU("  Direct Call Sites:", b1Metrics.directCallSites, b2Metrics.directCallSites, b3Metrics.directCallSites, b4Metrics.directCallSites);
    printRowU("  Indirect Call Sites:", b1Metrics.totalIndirectSites, b2Metrics.totalIndirectSites, b3Metrics.totalIndirectSites, b4Metrics.totalIndirectSites);
    printRowU("Total Indirect Target Edges:", b1Metrics.totalIndirectEdges, b2Metrics.totalIndirectEdges, b3Metrics.totalIndirectEdges, b4Metrics.totalIndirectEdges);
    printRowF("Avg Targets / Indirect Site:", b1Metrics.avgCandidatesPerIndirect, b2Metrics.avgCandidatesPerIndirect, b3Metrics.avgCandidatesPerIndirect, b4Metrics.avgCandidatesPerIndirect);
    printRowU("Max Targets / Indirect Site:", b1Metrics.maxCandidatesPerIndirect, b2Metrics.maxCandidatesPerIndirect, b3Metrics.maxCandidatesPerIndirect, b4Metrics.maxCandidatesPerIndirect);
    printRowU("Monomorphic Sites (== 1):", b1Metrics.monomorphicSites, b2Metrics.monomorphicSites, b3Metrics.monomorphicSites, b4Metrics.monomorphicSites);
    printRowU("Multi-Target Sites (> 1):", b1Metrics.multiTargetSites, b2Metrics.multiTargetSites, b3Metrics.multiTargetSites, b4Metrics.multiTargetSites);
    printRowU("Zero-Target Sites (== 0):", b1Metrics.zeroTargetSites, b2Metrics.zeroTargetSites, b3Metrics.zeroTargetSites, b4Metrics.zeroTargetSites);

    if (hasBaseline4) {
        OS << "--------------------------------------------------------------------------------------------------\n";
    } else {
        OS << "--------------------------------------------------------------------------------\n";
    }
    OS << "Call Graph Shrinkage Summary:\n";

    std::string s_b1b2, s_b2b3, s_b3b4, s_overall;
    llvm::raw_string_ostream oss1(s_b1b2), oss2(s_b2b3), oss3(s_overall), oss4(s_b3b4);
    oss1 << llvm::format("-%d edges (-%.1f%%)", sigVsTableEdgeReduction(), sigVsTablePct());
    oss2 << llvm::format("-%d edges (-%.1f%%)", devirtVsSigEdgeReduction(), devirtVsSigPct());
    oss3 << llvm::format("-%d edges (-%.1f%%)", overallEdgeReduction(), overallPct());

    OS << "  Signature Filtering vs Table (B1 -> B2): " << oss1.str() << "\n";
    OS << "  Devirtualization vs Signature (B2 -> B3): " << oss2.str() << "\n";
    if (hasBaseline4) {
        oss4 << llvm::format("-%d edges (-%.1f%%)", rhsVsDevirtEdgeReduction(), rhsVsDevirtPct());
        OS << "  RHS Pruning vs Stage 1 Devirt (B3 -> B4): " << oss4.str() << "\n";
        OS << "  Overall Reduction             (B1 -> B4): " << oss3.str() << "\n";
    } else {
        OS << "  Overall Reduction             (B1 -> B3): " << oss3.str() << "\n";
    }
    if (devirtStats.sitesDevirtualized > 0) {
        OS << "  Stage 1 Devirtualized Calls: " << devirtStats.sitesDevirtualized
           << " (" << devirtStats.constIndexDevirtualized << " const index, "
           << devirtStats.singleSigDevirtualized << " unique sig)\n";
        OS << "  Stage 1 Casts Inserted:      " << devirtStats.castsInserted << "\n";
    }
    if (hasBaseline4 && rhsStats.indirectSitesAnalyzed > 0) {
        OS << "  Stage 2 RHS Candidate Edges Pruned: " << rhsStats.candidateEdgesPruned << "\n";
        OS << "  Stage 2 Newly Monomorphic Sites:    " << rhsStats.newlyMonomorphicSites << "\n";
        OS << "  Stage 2 Sites Devirtualized:        " << rhsStats.sitesDevirtualized << "\n";
        OS << "  Stage 2 Casts Inserted:             " << rhsStats.castsInserted << "\n";
    }
    if (hasTaint) {
        if (hasBaseline4) {
            OS << "--------------------------------------------------------------------------------------------------\n";
        } else {
            OS << "--------------------------------------------------------------------------------\n";
        }
        OS << "Stage 3 Interprocedural Taint Analysis:\n";
        OS << "  Total Vulnerabilities: " << taintTotalFindings << "\n";
        OS << "    CWE-134 (Uncontrolled Format String): " << taintCWE134 << "\n";
        OS << "    CWE-369 (Divide by Zero):             " << taintCWE369 << "\n";
        OS << "    CWE-121 (Stack Buffer Overflow):      " << taintCWE121 << "\n";
        for (const auto &KV : taintCountsByCWE) {
            if (KV.first != "CWE-134" && KV.first != "CWE-369" && KV.first != "CWE-121" && KV.second > 0) {
                OS << "    " << KV.first << ": " << KV.second << "\n";
            }
        }
        if (taintNaiveTotalFindings > 0) {
            OS << "  Naive Baseline 2 Findings:            " << taintNaiveTotalFindings << "\n";
            OS << "  False Positives Pruned by RHS:        " << taintNaiveFalsePositives << "\n";
        }
    }
    if (hasBaseline4) {
        OS << "==================================================================================================\n";
    } else {
        OS << "================================================================================\n";
    }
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
    std::string s_pct1, s_pct2, s_pct3, s_pct4;
    llvm::raw_string_ostream ss1(s_pct1), ss2(s_pct2), ss3(s_pct3), ss4(s_pct4);
    ss1 << llvm::format("%.2f", sigVsTablePct());
    ss2 << llvm::format("%.2f", devirtVsSigPct());
    ss3 << llvm::format("%.2f", overallPct());
    if (hasBaseline4) {
        ss4 << llvm::format("%.2f", rhsVsDevirtPct());
    }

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
    if (hasBaseline4) {
        OS << "  \"baseline_4_rhs_pruned\": {\n";
        dumpMetricsJSON(OS, b4Metrics);
        OS << "  },\n";
    }
    OS << "  \"shrinkage\": {\n";
    OS << "    \"sig_vs_table_edge_reduction\": " << sigVsTableEdgeReduction() << ",\n";
    OS << "    \"sig_vs_table_pct\": " << ss1.str() << ",\n";
    OS << "    \"devirt_vs_sig_edge_reduction\": " << devirtVsSigEdgeReduction() << ",\n";
    OS << "    \"devirt_vs_sig_pct\": " << ss2.str() << ",\n";
    if (hasBaseline4) {
        OS << "    \"rhs_vs_devirt_edge_reduction\": " << rhsVsDevirtEdgeReduction() << ",\n";
        OS << "    \"rhs_vs_devirt_pct\": " << ss4.str() << ",\n";
    }
    OS << "    \"overall_edge_reduction\": " << overallEdgeReduction() << ",\n";
    OS << "    \"overall_pct\": " << ss3.str() << "\n";
    OS << "  },\n";
    OS << "  \"devirtualization\": {\n";
    OS << "    \"sites_devirtualized\": " << devirtStats.sitesDevirtualized << ",\n";
    OS << "    \"const_index_devirtualized\": " << devirtStats.constIndexDevirtualized << ",\n";
    OS << "    \"single_sig_devirtualized\": " << devirtStats.singleSigDevirtualized << ",\n";
    OS << "    \"casts_inserted\": " << devirtStats.castsInserted << "\n";
    OS << "  }";
    if (hasBaseline4) {
        OS << ",\n";
        OS << "  \"rhs_pruning\": {\n";
        OS << "    \"indirect_sites_analyzed\": " << rhsStats.indirectSitesAnalyzed << ",\n";
        OS << "    \"candidate_edges_pruned\": " << rhsStats.candidateEdgesPruned << ",\n";
        OS << "    \"sites_pruned\": " << rhsStats.sitesPruned << ",\n";
        OS << "    \"newly_monomorphic_sites\": " << rhsStats.newlyMonomorphicSites << ",\n";
        OS << "    \"sites_devirtualized\": " << rhsStats.sitesDevirtualized << ",\n";
        OS << "    \"casts_inserted\": " << rhsStats.castsInserted << "\n";
        OS << "  }";
    }
    if (hasTaint) {
        OS << ",\n";
        OS << "  \"taint_analysis\": {\n";
        OS << "    \"total_findings\": " << taintTotalFindings << ",\n";
        OS << "    \"cwe134\": " << taintCWE134 << ",\n";
        OS << "    \"cwe369\": " << taintCWE369 << ",\n";
        OS << "    \"cwe121\": " << taintCWE121 << ",\n";
        for (const auto &KV : taintCountsByCWE) {
            if (KV.first != "CWE-134" && KV.first != "CWE-369" && KV.first != "CWE-121" && KV.second > 0) {
                OS << "    \"" << KV.first << "\": " << KV.second << ",\n";
            }
        }
        OS << "    \"naive_findings\": " << taintNaiveTotalFindings << ",\n";
        OS << "    \"false_positives_pruned\": " << taintNaiveFalsePositives << "\n";
        OS << "  }\n";
    } else {
        OS << "\n";
    }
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
