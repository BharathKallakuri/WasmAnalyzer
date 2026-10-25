#include "ICFG.h"
#include "CallGraph.h"
#include "CallSiteFinder.h"
#include "TableInfo.h"
#include "WasmSig.h"

#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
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

int test_programmatic_intraprocedural() {
    std::cout << "\n--- Subtest 1: Programmatic Intraprocedural CFG ---\n";

    LLVMContext Ctx;
    auto M = std::make_unique<Module>("test_intra_mod", Ctx);
    Type *I32 = Type::getInt32Ty(Ctx);

    // Create function: i32 @test_branch(i32 %arg)
    FunctionType *FT = FunctionType::get(I32, {I32}, false);
    Function *F = Function::Create(FT, Function::ExternalLinkage, "test_branch", M.get());

    BasicBlock *EntryBB = BasicBlock::Create(Ctx, "entry", F);
    BasicBlock *ThenBB = BasicBlock::Create(Ctx, "then_blk", F);
    BasicBlock *ElseBB = BasicBlock::Create(Ctx, "else_blk", F);
    BasicBlock *MergeBB = BasicBlock::Create(Ctx, "merge_blk", F);

    IRBuilder<> Builder(Ctx);

    // Entry block:
    // %cond = icmp sgt i32 %arg, 0
    // br i1 %cond, label %then, label %else
    Builder.SetInsertPoint(EntryBB);
    Argument *Arg = F->getArg(0);
    Value *Cond = Builder.CreateICmpSGT(Arg, ConstantInt::get(I32, 0), "cond");
    Instruction *CondInst = cast<Instruction>(Cond);
    Instruction *BranchInst = Builder.CreateCondBr(Cond, ThenBB, ElseBB);

    // Then block:
    // %add = add i32 %arg, 10
    // br label %merge
    Builder.SetInsertPoint(ThenBB);
    Value *AddVal = Builder.CreateAdd(Arg, ConstantInt::get(I32, 10), "add_val");
    Instruction *AddInst = cast<Instruction>(AddVal);
    Instruction *ThenBr = Builder.CreateBr(MergeBB);

    // Else block:
    // %sub = sub i32 %arg, 10
    // br label %merge
    Builder.SetInsertPoint(ElseBB);
    Value *SubVal = Builder.CreateSub(Arg, ConstantInt::get(I32, 10), "sub_val");
    Instruction *SubInst = cast<Instruction>(SubVal);
    Instruction *ElseBr = Builder.CreateBr(MergeBB);

    // Merge block:
    // %phi = phi i32 [ %add, %then ], [ %sub, %else ]
    // ret i32 %phi
    Builder.SetInsertPoint(MergeBB);
    PHINode *Phi = Builder.CreatePHI(I32, 2, "res_phi");
    Phi->addIncoming(AddVal, ThenBB);
    Phi->addIncoming(SubVal, ElseBB);
    Instruction *RetInst = Builder.CreateRet(Phi);

    TableInfo TI = TableInfo::parse(*M);
    CallGraph CG = CallGraph::buildSignatureFiltered(*M, TI);
    ICFG G(*M, CG);

    ASSERT_EQ(G.getDefinedFunctions().size(), 1, "Exactly 1 defined function");
    ASSERT_TRUE(G.isDefined(F), "Function is defined");

    // Test entry and exit queries
    ASSERT_EQ(G.getEntryNode(F), CondInst, "Entry node is the first instruction of entry block");
    ASSERT_TRUE(G.isEntry(CondInst), "CondInst is marked as entry");
    ASSERT_TRUE(!G.isEntry(BranchInst), "BranchInst is not entry");

    auto Exits = G.getExitNodes(F);
    ASSERT_EQ(Exits.size(), 1, "Exactly 1 exit node");
    ASSERT_EQ(Exits[0], RetInst, "Exit node is ReturnInst");
    ASSERT_TRUE(G.isReturn(RetInst), "RetInst is marked as return");
    ASSERT_TRUE(G.isExit(RetInst), "RetInst is marked as exit");

    // Test intraprocedural successors
    auto CondSuccs = G.getIntraSuccs(CondInst);
    ASSERT_EQ(CondSuccs.size(), 1, "CondInst has 1 successor");
    ASSERT_EQ(CondSuccs[0], BranchInst, "CondInst successor is BranchInst");

    auto BrSuccs = G.getIntraSuccs(BranchInst);
    ASSERT_EQ(BrSuccs.size(), 2, "Conditional branch has 2 successors");
    ASSERT_TRUE(BrSuccs[0] == AddInst || BrSuccs[1] == AddInst, "Branch leads to then block front");
    ASSERT_TRUE(BrSuccs[0] == SubInst || BrSuccs[1] == SubInst, "Branch leads to else block front");

    auto ThenBrSuccs = G.getIntraSuccs(ThenBr);
    ASSERT_EQ(ThenBrSuccs.size(), 1, "Unconditional branch has 1 successor");
    ASSERT_EQ(ThenBrSuccs[0], Phi, "ThenBr leads to Phi in merge block");

    auto RetSuccs = G.getIntraSuccs(RetInst);
    ASSERT_EQ(RetSuccs.size(), 0, "Return instruction has 0 intraprocedural successors");

    // Test intraprocedural predecessors
    auto CondPreds = G.getIntraPreds(CondInst);
    ASSERT_EQ(CondPreds.size(), 0, "Function entry node has 0 intraprocedural predecessors");

    auto BrPreds = G.getIntraPreds(BranchInst);
    ASSERT_EQ(BrPreds.size(), 1, "BranchInst has 1 predecessor");
    ASSERT_EQ(BrPreds[0], CondInst, "BranchInst predecessor is CondInst");

    auto PhiPreds = G.getIntraPreds(Phi);
    ASSERT_EQ(PhiPreds.size(), 2, "Phi has 2 predecessors (terminators of incoming blocks)");
    ASSERT_TRUE(PhiPreds[0] == ThenBr || PhiPreds[1] == ThenBr, "Phi predecessor includes ThenBr");
    ASSERT_TRUE(PhiPreds[0] == ElseBr || PhiPreds[1] == ElseBr, "Phi predecessor includes ElseBr");

    // Test bidirectional CFG consistency across all instructions in F
    for (const BasicBlock &BB : *F) {
        for (const Instruction &I : BB) {
            for (const Instruction *Succ : G.getIntraSuccs(&I)) {
                auto Preds = G.getIntraPreds(Succ);
                bool Found = false;
                for (const Instruction *P : Preds) {
                    if (P == &I) {
                        Found = true;
                        break;
                    }
                }
                ASSERT_TRUE(Found, "Intraprocedural edge is bidirectional (Succ's preds contain I)");
            }
        }
    }

    return 0;
}

int test_programmatic_interprocedural() {
    std::cout << "\n--- Subtest 2: Programmatic Interprocedural Call & Return Flow ---\n";

    LLVMContext Ctx;
    auto M = std::make_unique<Module>("test_inter_mod", Ctx);
    Type *I32 = Type::getInt32Ty(Ctx);

    // callee: i32 @callee(i32 %x) { ret i32 (%x + 1) }
    FunctionType *CalleeFT = FunctionType::get(I32, {I32}, false);
    Function *Callee = Function::Create(CalleeFT, Function::ExternalLinkage, "callee", M.get());
    BasicBlock *CalleeBB = BasicBlock::Create(Ctx, "entry", Callee);
    IRBuilder<> Builder(Ctx);
    Builder.SetInsertPoint(CalleeBB);
    Value *Inc = Builder.CreateAdd(Callee->getArg(0), ConstantInt::get(I32, 1), "inc");
    Instruction *CalleeRet = Builder.CreateRet(Inc);

    // caller: i32 @caller() { %res = call i32 @callee(42); ret i32 %res; }
    FunctionType *CallerFT = FunctionType::get(I32, {}, false);
    Function *Caller = Function::Create(CallerFT, Function::ExternalLinkage, "caller", M.get());
    BasicBlock *CallerBB = BasicBlock::Create(Ctx, "entry", Caller);
    Builder.SetInsertPoint(CallerBB);
    CallInst *Call = Builder.CreateCall(Callee, {ConstantInt::get(I32, 42)}, "call_callee");
    Instruction *CallerRet = Builder.CreateRet(Call);

    TableInfo TI = TableInfo::parse(*M);
    CallGraph CG = CallGraph::buildSignatureFiltered(*M, TI);
    ICFG G(*M, CG);

    ASSERT_TRUE(G.isCall(Call), "Call is recognized as call node");
    ASSERT_TRUE(!G.isCall(CallerRet), "CallerRet is not call node");

    // Test getCallees and getCalleeEntries
    auto Callees = G.getCallees(Call);
    ASSERT_EQ(Callees.size(), 1, "Call has exactly 1 callee");
    ASSERT_EQ(Callees[0], Callee, "Callee is @callee");

    auto CalleeEntries = G.getCalleeEntries(Call);
    ASSERT_EQ(CalleeEntries.size(), 1, "Call has 1 callee entry");
    ASSERT_EQ(CalleeEntries[0], G.getEntryNode(Callee), "Callee entry matches entry of @callee");

    // Test return site (call-to-return edge)
    const Instruction *RS = G.getReturnSite(Call);
    ASSERT_TRUE(RS != nullptr, "Return site is non-null");
    ASSERT_EQ(RS, CallerRet, "Return site of call is CallerRet");

    auto ReturnSites = G.getReturnSites(Call);
    ASSERT_EQ(ReturnSites.size(), 1, "getReturnSites has 1 element");
    ASSERT_EQ(ReturnSites[0], CallerRet, "Return site matches CallerRet");

    // Test callee return to caller return site
    auto RetSuccs = G.getReturnSuccsForExit(CalleeRet);
    ASSERT_EQ(RetSuccs.size(), 1, "CalleeRet has 1 return successor");
    ASSERT_EQ(RetSuccs[0], CallerRet, "CalleeRet returns to CallerRet in caller");

    // Test reverse queries
    auto Callers = G.getCallersOf(Callee);
    ASSERT_EQ(Callers.size(), 1, "Callee has 1 caller");
    ASSERT_EQ(Callers[0], Call, "Caller of @callee is Call");

    auto ExitPreds = G.getExitPredsForReturnSite(CallerRet);
    ASSERT_EQ(ExitPreds.size(), 1, "CallerRet has 1 exit predecessor");
    ASSERT_EQ(ExitPreds[0], CalleeRet, "Exit predecessor of CallerRet is CalleeRet");

    return 0;
}

int test_real_fixture_multi_target(const std::string &FixturePath) {
    std::cout << "\n--- Subtest 3: Multi-Target Indirect Call Fixture (icall_multi_same_sig_tr3.ll) ---\n";

    LLVMContext Ctx;
    SMDiagnostic Err;
    std::unique_ptr<Module> M = parseIRFile(FixturePath, Err, Ctx);
    if (!M) {
        std::cerr << "FAIL: Could not load fixture: " << FixturePath << "\n";
        Err.print("test_icfg", llvm::errs());
        return 1;
    }

    TableInfo TI = TableInfo::parse(*M);
    ASSERT_TRUE(TI.isValid(), "TableInfo parsed successfully");

    CallGraph CG = CallGraph::buildSignatureFiltered(*M, TI);
    ICFG G(*M, CG);

    // Verify functions present
    Function *AddF = M->getFunction("add");
    Function *SubF = M->getFunction("sub");
    Function *MulF = M->getFunction("mul");
    Function *DispatchF = M->getFunction("dispatch");
    Function *OrigMainF = M->getFunction("__original_main");
    Function *MainF = M->getFunction("main");

    ASSERT_TRUE(AddF != nullptr, "Found @add");
    ASSERT_TRUE(SubF != nullptr, "Found @sub");
    ASSERT_TRUE(MulF != nullptr, "Found @mul");
    ASSERT_TRUE(DispatchF != nullptr, "Found @dispatch");
    ASSERT_TRUE(OrigMainF != nullptr, "Found @__original_main");
    ASSERT_TRUE(MainF != nullptr, "Found @main");

    // Locate the indirect call site inside @dispatch
    const CallBase *DispatchCB = nullptr;
    for (const BasicBlock &BB : *DispatchF) {
        for (const Instruction &I : BB) {
            if (const auto *CB = dyn_cast<CallBase>(&I)) {
                if (CB->isIndirectCall()) {
                    DispatchCB = CB;
                    break;
                }
            }
        }
    }
    ASSERT_TRUE(DispatchCB != nullptr, "Found indirect call in @dispatch");

    // Under signature filtering, @dispatch indirect call should have 3 candidates: @add, @sub, @mul
    auto Callees = G.getCallees(DispatchCB);
    ASSERT_EQ(Callees.size(), 3, "Indirect call in @dispatch has 3 candidate callees");

    auto CalleeEntries = G.getCalleeEntries(DispatchCB);
    ASSERT_EQ(CalleeEntries.size(), 3, "Indirect call in @dispatch has 3 callee entry edges");

    // Verify all 3 functions have DispatchCB in getCallersOf
    auto AddCallers = G.getCallersOf(AddF);
    ASSERT_EQ(AddCallers.size(), 1, "@add has 1 caller");
    ASSERT_EQ(AddCallers[0], DispatchCB, "Caller of @add is DispatchCB");

    auto SubCallers = G.getCallersOf(SubF);
    ASSERT_EQ(SubCallers.size(), 1, "@sub has 1 caller");
    ASSERT_EQ(SubCallers[0], DispatchCB, "Caller of @sub is DispatchCB");

    auto MulCallers = G.getCallersOf(MulF);
    ASSERT_EQ(MulCallers.size(), 1, "@mul has 1 caller");
    ASSERT_EQ(MulCallers[0], DispatchCB, "Caller of @mul is DispatchCB");

    // Verify return site in @dispatch
    const Instruction *DispatchRS = G.getReturnSite(DispatchCB);
    ASSERT_TRUE(DispatchRS != nullptr, "Dispatch return site exists");

    // Return successors of @sub's return instruction must include DispatchRS
    auto SubExits = G.getExitNodes(SubF);
    ASSERT_EQ(SubExits.size(), 1, "@sub has 1 exit node");
    auto SubRetSuccs = G.getReturnSuccsForExit(SubExits[0]);
    ASSERT_EQ(SubRetSuccs.size(), 1, "@sub exit has 1 return successor");
    ASSERT_EQ(SubRetSuccs[0], DispatchRS, "@sub returns to DispatchRS in @dispatch");

    // Exit predecessors of DispatchRS must include exits of all 3 functions
    auto DispatchExitPreds = G.getExitPredsForReturnSite(DispatchRS);
    ASSERT_EQ(DispatchExitPreds.size(), 3, "DispatchRS has 3 exit predecessors (add, sub, mul)");

    // Test caller chain: main -> __original_main -> dispatch
    auto DispatchCallers = G.getCallersOf(DispatchF);
    ASSERT_EQ(DispatchCallers.size(), 1, "@dispatch has 1 caller");
    ASSERT_EQ(DispatchCallers[0]->getFunction(), OrigMainF, "Caller of @dispatch is in @__original_main");

    auto OrigMainCallers = G.getCallersOf(OrigMainF);
    ASSERT_EQ(OrigMainCallers.size(), 1, "@__original_main has 1 caller");
    ASSERT_EQ(OrigMainCallers[0]->getFunction(), MainF, "Caller of @__original_main is in @main");

    // Test dynamic coupling: mutate CallGraph by pruning @add and @mul
    ASSERT_TRUE(CG.removeCandidate(const_cast<CallBase*>(DispatchCB), AddF), "Pruned @add");
    Callees = G.getCallees(DispatchCB);
    ASSERT_EQ(Callees.size(), 2, "After pruning @add, candidates = 2");

    ASSERT_TRUE(CG.removeCandidate(const_cast<CallBase*>(DispatchCB), MulF), "Pruned @mul");
    Callees = G.getCallees(DispatchCB);
    ASSERT_EQ(Callees.size(), 1, "After pruning @mul, candidates = 1");
    ASSERT_EQ(Callees[0], SubF, "Remaining candidate is @sub");

    // Verify callers query reflects pruned state
    AddCallers = G.getCallersOf(AddF);
    ASSERT_EQ(AddCallers.size(), 0, "@add now has 0 callers");
    SubCallers = G.getCallersOf(SubF);
    ASSERT_EQ(SubCallers.size(), 1, "@sub retains 1 caller");

    // Check ICFG metrics output
    ASSERT_TRUE(G.getNumNodes() > 0, "ICFG has non-zero nodes");
    ASSERT_TRUE(G.getNumIntraEdges() > 0, "ICFG has non-zero intra edges");
    ASSERT_TRUE(G.getNumInterEdges() > 0, "ICFG has non-zero inter edges");

    return 0;
}

int main(int argc, char **argv) {
    std::cout << "=== Running ICFG Unit Test Suite ===\n";

    if (test_programmatic_intraprocedural() != 0) {
        return 1;
    }

    if (test_programmatic_interprocedural() != 0) {
        return 1;
    }

    std::string FixturesDir = "tests/fixtures";
    if (argc > 1) {
        FixturesDir = argv[1];
    }

    std::string MultiSigFixture = FixturesDir + "/icall_multi_same_sig_tr3.ll";
    if (test_real_fixture_multi_target(MultiSigFixture) != 0) {
        return 1;
    }

    std::cout << "\n============================================================\n";
    std::cout << "    ALL ICFG UNIT TESTS PASSED SUCCESSFULLY!\n";
    std::cout << "============================================================\n";
    return 0;
}
