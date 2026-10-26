#include "CallGraph.h"
#include "CallSiteFinder.h"
#include "Devirtualize.h"
#include "Report.h"
#include "RHSPruner.h"
#include "SigAnalysis.h"
#include "TableInfo.h"
#include "WasmSig.h"

#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Verifier.h>
#include <llvm/IRReader/IRReader.h>
#include <llvm/Support/SourceMgr.h>
#include <llvm/Support/raw_ostream.h>

#include <cassert>
#include <iostream>
#include <map>
#include <set>
#include <string>

using namespace llvm;
using namespace wasm_analysis;

#define ASSERT_TRUE(cond, msg) \
    do { \
        if (!(cond)) { \
            std::cerr << "FAIL: " << msg << " (" << #cond << ") at line " << __LINE__ << "\n"; \
            return 1; \
        } else { \
            std::cout << "PASS: " << msg << "\n"; \
        } \
    } while (0)

#define ASSERT_EQ(val, expected, msg) \
    do { \
        if ((val) != (expected)) { \
            std::cerr << "FAIL: " << msg << " (expected " << (expected) << ", got " << (val) << ") at line " << __LINE__ << "\n"; \
            return 1; \
        } else { \
            std::cout << "PASS: " << msg << "\n"; \
        } \
    } while (0)

struct FixtureGroundTruth {
    std::string path;
    // Expected targets per call site: (caller_name, set_of_expected_targets)
    std::vector<std::pair<std::string, std::set<std::string>>> expectedCallSiteTargets;
    // Stage 2 RHS refined expected targets per call site
    std::vector<std::pair<std::string, std::set<std::string>>> expectedRhsTargets;
};

int main(int argc, char **argv) {
    std::cout << "=== Running Microbenchmark Soundness Verification (Stages 1 & 2) ===\n";

    LLVMContext Context;
    SMDiagnostic Err;

    std::string fixtureDir = "tests/fixtures/";
    if (argc > 1) {
        fixtureDir = argv[1];
        if (fixtureDir.back() != '/') fixtureDir += '/';
    }

    // Define ground-truth expectations for microbenchmarks
    std::vector<FixtureGroundTruth> Benchmarks = {
        // Benchmark 1: direct_const_icall (literal index in Wasm)
        // Ground truth: test() calls func_1 (index 1)
        {
            fixtureDir + "direct_const_icall.ll",
            {
                {"test", {"func_1"}}
            },
            {
                {"test", {"func_1"}}
            }
        },
        // Benchmark 2: icall_var_sig_tr3 (distinct signatures for different operations)
        // Ground truth: execute_ops() calls fn_nullary, fn_unary, and fn_binary
        {
            fixtureDir + "icall_var_sig_tr3.ll",
            {
                {"execute_ops", {"fn_nullary"}},
                {"execute_ops", {"fn_unary"}},
                {"execute_ops", {"fn_binary"}},
                {"__original_main", {"llvm.memcpy.p0i8.p0i8.i64"}},
                {"__original_main", {"execute_ops"}},
                {"main", {"__original_main"}}
            },
            {
                {"execute_ops", {"fn_nullary"}},
                {"execute_ops", {"fn_unary"}},
                {"execute_ops", {"fn_binary"}},
                {"__original_main", {"llvm.memcpy.p0i8.p0i8.i64"}},
                {"__original_main", {"execute_ops"}},
                {"main", {"__original_main"}}
            }
        },
        // Benchmark 3: icall_multi_same_sig_tr3 (multiple operations sharing same signature)
        // Stage 1 Ground Truth: dispatch() signature matches add, mul, sub
        // Stage 2 RHS Ground Truth: with selector=1, dispatch() uniquely resolves to @sub!
        {
            fixtureDir + "icall_multi_same_sig_tr3.ll",
            {
                {"dispatch", {"add", "mul", "sub"}},
                {"__original_main", {"dispatch"}},
                {"main", {"__original_main"}}
            },
            {
                {"dispatch", {"sub"}},
                {"__original_main", {"dispatch"}},
                {"main", {"__original_main"}}
            }
        },
        // Benchmark 4: icall_buffer_callbacks (multiple realizable callback targets)
        // Stage 1 Ground Truth: process_buffer() matches increment and shift_left
        // Stage 2 RHS Ground Truth: process_buffer() called with indices 1 & 2, preserving {increment, shift_left}
        {
            fixtureDir + "icall_buffer_callbacks.ll",
            {
                {"process_buffer", {"increment", "shift_left"}},
                {"run_processing", {"llvm.memcpy.p0i8.p0i8.i64"}},
                {"run_processing", {"process_buffer"}},
                {"run_processing", {"process_buffer"}},
                {"__original_main", {"run_processing"}},
                {"main", {"__original_main"}}
            },
            {
                {"process_buffer", {"increment", "shift_left"}},
                {"run_processing", {"llvm.memcpy.p0i8.p0i8.i64"}},
                {"run_processing", {"process_buffer"}},
                {"run_processing", {"process_buffer"}},
                {"__original_main", {"run_processing"}},
                {"main", {"__original_main"}}
            }
        }
    };

    for (const auto &BM : Benchmarks) {
        std::cout << "\n------------------------------------------------------------\n";
        std::cout << "Checking benchmark: " << BM.path << "\n";
        std::cout << "------------------------------------------------------------\n";

        // ====================================================================
        // PART 1: Stage 1 Soundness Verification (Signature-Filtered)
        // ====================================================================
        std::unique_ptr<Module> M1 = parseIRFile(BM.path, Err, Context);
        if (!M1) {
            std::cerr << "Error loading fixture: " << BM.path << "\n";
            Err.print("test-soundness", errs());
            return 1;
        }

        ASSERT_TRUE(!verifyModule(*M1, &errs()), "Input module verified");

        TableInfo Table1 = TableInfo::parse(*M1);
        ASSERT_TRUE(Table1.isValid(), "TableInfo parsed successfully");

        CallGraph B1 = CallGraph::buildAllOfTable(*M1, Table1);
        CallGraph B2 = CallGraph::buildSignatureFiltered(*M1, Table1);
        CallGraph B3 = B2;

        SigAnalysisResult SigRes = SigAnalysis::run(*M1, Table1, B3);
        DevirtualizeStats DStats = Devirtualizer::run(*M1, SigRes, B3);

        ASSERT_TRUE(!verifyModule(*M1, &errs()), "Stage 1 devirtualized module verified");

        const auto &Edges1 = B3.getEdges();
        ASSERT_EQ(Edges1.size(), BM.expectedCallSiteTargets.size(), "Stage 1 call site count matches ground truth");

        for (size_t i = 0; i < Edges1.size(); ++i) {
            const CallGraphEdge &Edge = Edges1[i];
            const auto &GT = BM.expectedCallSiteTargets[i];

            std::string callerName = Edge.site.getCaller() ? Edge.site.getCaller()->getName().str() : "";
            ASSERT_EQ(callerName, GT.first, "Stage 1 caller name matches ground truth");

            std::set<std::string> CandidateNames;
            for (Function *F : Edge.candidates) {
                if (F) CandidateNames.insert(F->getName().str());
            }

            for (const std::string &ExpectedTarget : GT.second) {
                bool found = (CandidateNames.find(ExpectedTarget) != CandidateNames.end());
                if (!found) {
                    std::cerr << "STAGE 1 SOUNDNESS VIOLATION: Expected target @" << ExpectedTarget
                              << " missing from call site #" << i << " in caller @" << callerName << "\n";
                    return 1;
                }
            }
            std::cout << "PASS: Stage 1 Soundness verified for call site #" << i << " in @" << callerName
                      << " (Ground Truth preserved: " << GT.second.size()
                      << " of " << CandidateNames.size() << " candidates)\n";
        }

        ComparisonReport Rep1 = ReportGenerator::generate(M1->getModuleIdentifier(), B1, B2, B3, DStats);
        ASSERT_TRUE(Rep1.overallEdgeReduction() >= 0, "Stage 1 non-negative edge reduction");

        // ====================================================================
        // PART 2: Stage 2 Soundness Verification (RHS Interprocedural Pruning)
        // ====================================================================
        std::unique_ptr<Module> M2 = parseIRFile(BM.path, Err, Context);
        TableInfo Table2 = TableInfo::parse(*M2);
        CallGraph CG2 = CallGraph::buildSignatureFiltered(*M2, Table2);

        // Run Stage 1 Devirtualization
        SigAnalysisResult SigRes2 = SigAnalysis::run(*M2, Table2, CG2);
        Devirtualizer::run(*M2, SigRes2, CG2);

        // Run Stage 2 RHS Pruner
        RHSPrunerStats RStats = RHSPruner::run(*M2, CG2, Table2, /*Devirtualize=*/true);
        (void)RStats;

        ASSERT_TRUE(!verifyModule(*M2, &errs()), "Stage 2 RHS devirtualized module verified (opt-14 -verify)");

        const auto &Edges2 = CG2.getEdges();
        ASSERT_EQ(Edges2.size(), BM.expectedRhsTargets.size(), "Stage 2 call site count matches ground truth");

        for (size_t i = 0; i < Edges2.size(); ++i) {
            const CallGraphEdge &Edge = Edges2[i];
            const auto &GT = BM.expectedRhsTargets[i];

            std::string callerName = Edge.site.getCaller() ? Edge.site.getCaller()->getName().str() : "";
            ASSERT_EQ(callerName, GT.first, "Stage 2 caller name matches ground truth");

            std::set<std::string> CandidateNames;
            for (Function *F : Edge.candidates) {
                if (F) CandidateNames.insert(F->getName().str());
            }

            for (const std::string &ExpectedTarget : GT.second) {
                bool found = (CandidateNames.find(ExpectedTarget) != CandidateNames.end());
                if (!found) {
                    std::cerr << "STAGE 2 SOUNDNESS VIOLATION: Expected target @" << ExpectedTarget
                              << " missing from call site #" << i << " in caller @" << callerName << "\n";
                    return 1;
                }
            }
            std::cout << "PASS: Stage 2 Soundness verified for call site #" << i << " in @" << callerName
                      << " (Ground Truth preserved: " << GT.second.size()
                      << " of " << CandidateNames.size() << " candidates)\n";
        }
    }

    std::cout << "\n============================================================\n";
    std::cout << "All Microbenchmark Soundness checks passed successfully! 0 false dismissals.\n";
    std::cout << "============================================================\n";
    return 0;
}
