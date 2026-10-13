#include "CallGraph.h"
#include "CallSiteFinder.h"
#include "Devirtualize.h"
#include "Report.h"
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
    // Maps caller function name -> list of expected targets (each must be in candidate set)
    std::vector<std::pair<std::string, std::set<std::string>>> expectedCallSiteTargets;
};

int main(int argc, char **argv) {
    std::cout << "=== Running Microbenchmark Soundness Verification ===\n";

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
            }
        },
        // Benchmark 3: icall_multi_same_sig_tr3 (multiple operations sharing same signature)
        // Ground truth: dispatch() can call add, sub, mul (runtime index depends on input)
        // Soundness requirement: candidates MUST contain {add, sub, mul}
        {
            fixtureDir + "icall_multi_same_sig_tr3.ll",
            {
                {"dispatch", {"add", "mul", "sub"}},
                {"__original_main", {"dispatch"}},
                {"main", {"__original_main"}}
            }
        }
    };

    for (const auto &BM : Benchmarks) {
        std::cout << "\nChecking benchmark: " << BM.path << "\n";

        std::unique_ptr<Module> M = parseIRFile(BM.path, Err, Context);
        if (!M) {
            std::cerr << "Error loading fixture: " << BM.path << "\n";
            Err.print("test-soundness", errs());
            return 1;
        }

        ASSERT_TRUE(!verifyModule(*M, &errs()), "Input module verified");

        TableInfo Table = TableInfo::parse(*M);
        ASSERT_TRUE(Table.isValid(), "TableInfo parsed successfully");

        // Build baselines
        CallGraph B1 = CallGraph::buildAllOfTable(*M, Table);
        CallGraph B2 = CallGraph::buildSignatureFiltered(*M, Table);
        CallGraph B3 = B2;

        SigAnalysisResult SigRes = SigAnalysis::run(*M, Table, B3);
        DevirtualizeStats DStats = Devirtualizer::run(*M, SigRes, B3);

        ASSERT_TRUE(!verifyModule(*M, &errs()), "Devirtualized module verified");

        // Check soundness: For every ground-truth expected edge (Caller -> ExpectedTargets),
        // verify that the candidates in B3 contain the ground-truth targets (no false dismissals).
        const auto &Edges = B3.getEdges();
        ASSERT_EQ(Edges.size(), BM.expectedCallSiteTargets.size(), "Call site count matches ground truth");

        for (size_t i = 0; i < Edges.size(); ++i) {
            const CallGraphEdge &Edge = Edges[i];
            const auto &GT = BM.expectedCallSiteTargets[i];

            std::string callerName = Edge.site.getCaller() ? Edge.site.getCaller()->getName().str() : "";
            ASSERT_EQ(callerName, GT.first, "Caller name matches ground truth");

            // Extract candidate names from edge
            std::set<std::string> CandidateNames;
            for (Function *F : Edge.candidates) {
                if (F) CandidateNames.insert(F->getName().str());
            }

            // Soundness verification: GroundTruth subset of Candidates
            for (const std::string &ExpectedTarget : GT.second) {
                bool found = (CandidateNames.find(ExpectedTarget) != CandidateNames.end());
                if (!found) {
                    std::cerr << "SOUNDNESS VIOLATION: Expected target @" << ExpectedTarget
                              << " missing from call site #" << i << " in caller @" << callerName << "\n";
                    return 1;
                }
            }
            std::cout << "PASS: Soundness verified for call site #" << i << " in @" << callerName
                      << " (Ground Truth preserved: " << GT.second.size()
                      << " of " << CandidateNames.size() << " candidates)\n";
        }

        ComparisonReport Rep = ReportGenerator::generate(M->getModuleIdentifier(), B1, B2, B3, DStats);
        ASSERT_TRUE(Rep.overallEdgeReduction() >= 0, "Non-negative edge reduction");
    }

    std::cout << "\nAll Microbenchmark Soundness checks passed successfully! 0 false dismissals.\n";
    return 0;
}
