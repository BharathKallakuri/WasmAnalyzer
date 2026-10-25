#include "RHSPruner.h"
#include "CallGraph.h"
#include "CallSiteFinder.h"
#include "Devirtualize.h"
#include "SigAnalysis.h"
#include "TableInfo.h"

#include <llvm/IR/Instructions.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Verifier.h>
#include <llvm/IRReader/IRReader.h>
#include <llvm/Support/SourceMgr.h>
#include <llvm/Support/raw_ostream.h>

#include <cassert>
#include <iostream>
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

int test_prune_multi_same_sig(const std::string &FixturePath) {
    std::cout << "\n--- Subtest 1: Pruning and Devirtualization on icall_multi_same_sig_tr3.ll ---\n";

    LLVMContext Ctx;
    SMDiagnostic Err;
    std::unique_ptr<Module> M = parseIRFile(FixturePath, Err, Ctx);
    if (!M) {
        std::cerr << "FAIL: Could not load fixture: " << FixturePath << "\n";
        return 1;
    }

    TableInfo Table = TableInfo::parse(*M);
    ASSERT_TRUE(Table.isValid(), "TableInfo parsed successfully");

    CallGraph CG = CallGraph::buildSignatureFiltered(*M, Table);

    // Optional: Run Stage 1 Devirtualization first
    SigAnalysisResult SigRes = SigAnalysis::run(*M, Table, CG);
    Devirtualizer::run(*M, SigRes, CG);

    // Verify state before RHS pruning
    Function *DispatchF = M->getFunction("dispatch");
    ASSERT_TRUE(DispatchF != nullptr, "Found @dispatch");

    CallBase *DispatchCB = nullptr;
    for (BasicBlock &BB : *DispatchF) {
        for (Instruction &I : BB) {
            if (auto *CB = dyn_cast<CallBase>(&I)) {
                if (CB->isIndirectCall()) {
                    DispatchCB = CB;
                    break;
                }
            }
        }
    }
    ASSERT_TRUE(DispatchCB != nullptr, "Found indirect call in @dispatch");

    CallGraphEdge *EdgeBefore = CG.getEdge(DispatchCB);
    ASSERT_TRUE(EdgeBefore != nullptr, "Found CallGraph edge for @dispatch");
    ASSERT_EQ(EdgeBefore->candidates.size(), 3, "Candidate count before RHS is 3 (@add, @sub, @mul)");

    // Run RHS Pruner with Devirtualization enabled
    RHSPrunerStats Stats = RHSPruner::run(*M, CG, Table, /*Devirtualize=*/true);
    Stats.dump(llvm::outs());

    ASSERT_TRUE(Stats.candidateEdgesPruned >= 2, "At least 2 candidate edges pruned");
    ASSERT_TRUE(Stats.sitesPruned >= 1, "At least 1 site pruned");
    ASSERT_TRUE(Stats.newlyMonomorphicSites >= 1, "At least 1 site became monomorphic");
    ASSERT_TRUE(Stats.sitesDevirtualized >= 1, "At least 1 site devirtualized");

    // Verify after pruning: indirect call in @dispatch should be gone (devirtualized)
    bool HasIndirectInDispatch = false;
    CallBase *DirectCallInDispatch = nullptr;
    for (BasicBlock &BB : *DispatchF) {
        for (Instruction &I : BB) {
            if (auto *CB = dyn_cast<CallBase>(&I)) {
                if (CB->isIndirectCall()) {
                    HasIndirectInDispatch = true;
                } else if (CB->getCalledFunction()) {
                    DirectCallInDispatch = CB;
                }
            }
        }
    }

    ASSERT_TRUE(!HasIndirectInDispatch, "Indirect call in @dispatch successfully eliminated");
    ASSERT_TRUE(DirectCallInDispatch != nullptr, "Direct call found in @dispatch");
    ASSERT_EQ(DirectCallInDispatch->getCalledFunction()->getName().str(), std::string("sub"), "Devirtualized target is @sub");

    // Verify LLVM IR validity
    std::string VerifyStr;
    raw_string_ostream VOS(VerifyStr);
    bool Broken = verifyModule(*M, &VOS);
    if (Broken) {
        std::cerr << "LLVM Verification failed:\n" << VerifyStr << "\n";
    }
    ASSERT_TRUE(!Broken, "Devirtualized Module passes LLVM verifier (opt-14 -verify)");

    return 0;
}

int test_prune_dry_run(const std::string &FixturePath) {
    std::cout << "\n--- Subtest 2: Dry Run (Devirtualize = false) ---\n";

    LLVMContext Ctx;
    SMDiagnostic Err;
    std::unique_ptr<Module> M = parseIRFile(FixturePath, Err, Ctx);
    if (!M) {
        std::cerr << "FAIL: Could not load fixture: " << FixturePath << "\n";
        return 1;
    }

    TableInfo Table = TableInfo::parse(*M);
    ASSERT_TRUE(Table.isValid(), "TableInfo parsed successfully");

    CallGraph CG = CallGraph::buildSignatureFiltered(*M, Table);

    Function *DispatchF = M->getFunction("dispatch");
    CallBase *DispatchCB = nullptr;
    for (BasicBlock &BB : *DispatchF) {
        for (Instruction &I : BB) {
            if (auto *CB = dyn_cast<CallBase>(&I)) {
                if (CB->isIndirectCall()) {
                    DispatchCB = CB;
                    break;
                }
            }
        }
    }
    ASSERT_TRUE(DispatchCB != nullptr, "Found indirect call in @dispatch");

    // Run RHS Pruner with Devirtualize = false
    RHSPrunerStats Stats = RHSPruner::run(*M, CG, Table, /*Devirtualize=*/false);

    ASSERT_TRUE(Stats.candidateEdgesPruned >= 2, "Candidate edges pruned in graph");
    ASSERT_TRUE(Stats.sitesDevirtualized == 0, "No sites devirtualized in dry-run");

    CallGraphEdge *EdgeAfter = CG.getEdge(DispatchCB);
    ASSERT_TRUE(EdgeAfter != nullptr, "Edge found in CallGraph");
    ASSERT_EQ(EdgeAfter->candidates.size(), 1, "Graph candidates reduced to exactly 1");
    ASSERT_EQ(EdgeAfter->candidates[0]->getName().str(), std::string("sub"), "Sole remaining candidate is @sub");
    ASSERT_TRUE(!EdgeAfter->isDevirtualized, "Edge is not marked devirtualized in dry-run");

    // IR still has the indirect call
    ASSERT_TRUE(DispatchCB->isIndirectCall(), "Instruction in IR remains indirect call");

    return 0;
}

int test_prune_buffer_callbacks(const std::string &FixturePath) {
    std::cout << "\n--- Subtest 3: Preserving Multiple Realizable Targets in icall_buffer_callbacks.ll ---\n";

    LLVMContext Ctx;
    SMDiagnostic Err;
    std::unique_ptr<Module> M = parseIRFile(FixturePath, Err, Ctx);
    if (!M) {
        std::cerr << "FAIL: Could not load fixture: " << FixturePath << "\n";
        return 1;
    }

    TableInfo Table = TableInfo::parse(*M);
    ASSERT_TRUE(Table.isValid(), "TableInfo parsed successfully");

    CallGraph CG = CallGraph::buildSignatureFiltered(*M, Table);

    Function *ProcF = M->getFunction("process_buffer");
    ASSERT_TRUE(ProcF != nullptr, "Found @process_buffer");

    CallBase *ProcCB = nullptr;
    for (BasicBlock &BB : *ProcF) {
        for (Instruction &I : BB) {
            if (auto *CB = dyn_cast<CallBase>(&I)) {
                if (CB->isIndirectCall()) {
                    ProcCB = CB;
                    break;
                }
            }
        }
    }
    ASSERT_TRUE(ProcCB != nullptr, "Found indirect call in @process_buffer");

    CallGraphEdge *EdgeBefore = CG.getEdge(ProcCB);
    ASSERT_TRUE(EdgeBefore != nullptr, "Found CallGraph edge for @process_buffer");
    size_t CandsBefore = EdgeBefore->candidates.size();
    ASSERT_EQ(CandsBefore, 2, "Candidate count before RHS is 2");

    // Run RHS Pruner
    RHSPrunerStats Stats = RHSPruner::run(*M, CG, Table, /*Devirtualize=*/true);
    ASSERT_EQ(Stats.sitesDevirtualized, 0, "No sites devirtualized in multi-target callback");

    CallGraphEdge *EdgeAfter = CG.getEdge(ProcCB);
    ASSERT_TRUE(EdgeAfter != nullptr, "Edge found in CallGraph after RHS");
    ASSERT_EQ(EdgeAfter->candidates.size(), 2, "Candidates preserved for multi-target callback ({increment, shift_left})");
    ASSERT_TRUE(ProcCB->isIndirectCall(), "Multi-target site correctly remains indirect");

    bool Broken = verifyModule(*M);
    ASSERT_TRUE(!Broken, "Module verified successfully");

    return 0;
}

int main(int argc, char **argv) {
    std::cout << "=== Running RHS Pruner Unit Tests ===\n";

    std::string FixturesDir = "tests/fixtures";
    if (argc > 1) {
        FixturesDir = argv[1];
    }

    std::string MultiSigFixture = FixturesDir + "/icall_multi_same_sig_tr3.ll";
    if (test_prune_multi_same_sig(MultiSigFixture) != 0) {
        return 1;
    }

    if (test_prune_dry_run(MultiSigFixture) != 0) {
        return 1;
    }

    std::string CallbackFixture = FixturesDir + "/icall_buffer_callbacks.ll";
    if (test_prune_buffer_callbacks(CallbackFixture) != 0) {
        return 1;
    }

    std::cout << "\n============================================================\n";
    std::cout << "    ALL RHS PRUNER TESTS PASSED SUCCESSFULLY!\n";
    std::cout << "============================================================\n";
    return 0;
}
