#include "RHSSolver.h"
#include "CallGraph.h"
#include "CallSiteFinder.h"
#include "FlowFunctions.h"
#include "ICFG.h"
#include "TableInfo.h"
#include "TypeDomain.h"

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

int test_programmatic_solver() {
    std::cout << "\n--- Subtest 1: Programmatic Caller-Callee Tabulation ---\n";

    LLVMContext Ctx;
    auto M = std::make_unique<Module>("test_solver_mod", Ctx);
    Type *I32 = Type::getInt32Ty(Ctx);

    // callee: i32 @callee(i32 %x) { %res = add i32 %x, 10; ret i32 %res; }
    FunctionType *CalleeFT = FunctionType::get(I32, {I32}, false);
    Function *Callee = Function::Create(CalleeFT, Function::ExternalLinkage, "callee", M.get());
    BasicBlock *CalleeBB = BasicBlock::Create(Ctx, "entry", Callee);
    IRBuilder<> Builder(Ctx);
    Builder.SetInsertPoint(CalleeBB);
    Value *AddVal = Builder.CreateAdd(Callee->getArg(0), ConstantInt::get(I32, 10), "res");
    Instruction *CalleeRet = Builder.CreateRet(AddVal);

    // caller: i32 @main() { %call = call i32 @callee(40); ret i32 %call; }
    FunctionType *CallerFT = FunctionType::get(I32, {}, false);
    Function *Caller = Function::Create(CallerFT, Function::ExternalLinkage, "main", M.get());
    BasicBlock *CallerBB = BasicBlock::Create(Ctx, "entry", Caller);
    Builder.SetInsertPoint(CallerBB);
    CallInst *Call = Builder.CreateCall(Callee, {ConstantInt::get(I32, 40)}, "call");
    Instruction *CallerRet = Builder.CreateRet(Call);

    TableInfo TI = TableInfo::parse(*M);
    CallGraph CG = CallGraph::buildSignatureFiltered(*M, TI);
    ICFG G(*M, CG);
    FlowFunctions FF(*M, G);

    RHSSolver Solver(*M, G, FF);
    Solver.addEntryPoint(Caller);
    Solver.solve();

    ASSERT_TRUE(Solver.hasRun(), "Solver finished execution");
    ASSERT_TRUE(Solver.getNumPathEdges() > 0, "Solver created path edges");

    // 1. Verify that callee parameter received fact 40
    auto CalleeEntryFacts = Solver.getReachingFactsAt(cast<Instruction>(AddVal));
    bool FoundArg40 = false;
    for (const Fact &F : CalleeEntryFacts) {
        if (F.isIndex() && F.getValue() == Callee->getArg(0) && F.getIndex() == 40) {
            FoundArg40 = true;
        }
    }
    ASSERT_TRUE(FoundArg40, "Callee received argument fact 40");

    // 2. Verify that callee exit received fact 50
    auto CalleeExitFacts = Solver.getReachingFactsAt(CalleeRet);
    bool FoundAdd50 = false;
    for (const Fact &F : CalleeExitFacts) {
        if (F.isIndex() && F.getValue() == AddVal && F.getIndex() == 50) {
            FoundAdd50 = true;
        }
    }
    ASSERT_TRUE(FoundAdd50, "Callee exit computed 40 + 10 = 50");

    // 3. Verify that caller return site received fact 50 for Call
    auto CallerRetFacts = Solver.getReachingFactsAt(CallerRet);
    bool FoundCall50 = false;
    for (const Fact &F : CallerRetFacts) {
        if (F.isIndex() && F.getValue() == Call && F.getIndex() == 50) {
            FoundCall50 = true;
        }
    }
    ASSERT_TRUE(FoundCall50, "Caller return site received return value 50 for Call");

    return 0;
}

int test_rhs_multi_target_resolution(const std::string &FixturePath) {
    std::cout << "\n--- Subtest 2: RHS Resolution of icall_multi_same_sig_tr3.ll ---\n";

    LLVMContext Ctx;
    SMDiagnostic Err;
    std::unique_ptr<Module> M = parseIRFile(FixturePath, Err, Ctx);
    if (!M) {
        std::cerr << "FAIL: Could not load fixture: " << FixturePath << "\n";
        return 1;
    }

    TableInfo TI = TableInfo::parse(*M);
    ASSERT_TRUE(TI.isValid(), "TableInfo parsed successfully");

    CallGraph CG = CallGraph::buildSignatureFiltered(*M, TI);
    ICFG G(*M, CG);
    FlowFunctions FF(*M, G);

    RHSSolver Solver(*M, G, FF);
    Solver.solve();

    ASSERT_TRUE(Solver.hasRun(), "RHS solver executed successfully");

    Function *DispatchF = M->getFunction("dispatch");
    ASSERT_TRUE(DispatchF != nullptr, "Found @dispatch");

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

    // Extract table index operand
    CallSiteInfo CSI = CallSiteFinder::classify(*const_cast<CallBase*>(DispatchCB), TI);
    ASSERT_TRUE(CSI.isTableIndirect(), "Call site is classified as TableIndirect");
    ASSERT_TRUE(CSI.indexValue != nullptr, "Found indexValue for call site");

    // Query reaching indices at the indirect call site
    auto ReachingSlots = Solver.getReachingIndicesAt(DispatchCB, CSI.indexValue);

    std::cout << "Reaching table slots at @dispatch indirect call: { ";
    for (int64_t Slot : ReachingSlots) {
        std::cout << Slot << " ";
    }
    std::cout << "}\n";

    // In icall_multi_same_sig_tr3.ll:
    // Slot 1 is @add, Slot 2 is @sub, Slot 3 is @mul.
    // Under context from @__original_main (%_arg_0 = 1),
    // 1024 + (1 << 2) = 1028 -> memory load yields 2 (@sub).
    ASSERT_EQ(ReachingSlots.size(), 1, "Exactly 1 table slot reaches indirect call site");
    ASSERT_EQ(*ReachingSlots.begin(), 2, "Reaching slot is uniquely Slot 2 (@sub)");
    ASSERT_TRUE(ReachingSlots.count(1) == 0, "Slot 1 (@add) is NOT reaching");
    ASSERT_TRUE(ReachingSlots.count(3) == 0, "Slot 3 (@mul) is NOT reaching");

    Solver.printStats(llvm::outs());

    return 0;
}

int test_rhs_buffer_callbacks(const std::string &FixturePath) {
    std::cout << "\n--- Subtest 3: Multiple Realizable Targets in icall_buffer_callbacks.ll ---\n";

    LLVMContext Ctx;
    SMDiagnostic Err;
    std::unique_ptr<Module> M = parseIRFile(FixturePath, Err, Ctx);
    if (!M) {
        std::cerr << "FAIL: Could not load fixture: " << FixturePath << "\n";
        return 1;
    }

    TableInfo TI = TableInfo::parse(*M);
    ASSERT_TRUE(TI.isValid(), "TableInfo parsed successfully");

    CallGraph CG = CallGraph::buildSignatureFiltered(*M, TI);
    ICFG G(*M, CG);
    FlowFunctions FF(*M, G);

    RHSSolver Solver(*M, G, FF);
    Solver.solve();

    Function *ProcF = M->getFunction("process_buffer");
    ASSERT_TRUE(ProcF != nullptr, "Found @process_buffer");

    const CallBase *ProcCB = nullptr;
    for (const BasicBlock &BB : *ProcF) {
        for (const Instruction &I : BB) {
            if (const auto *CB = dyn_cast<CallBase>(&I)) {
                if (CB->isIndirectCall()) {
                    ProcCB = CB;
                    break;
                }
            }
        }
    }
    ASSERT_TRUE(ProcCB != nullptr, "Found indirect call in @process_buffer");

    CallSiteInfo CSI = CallSiteFinder::classify(*const_cast<CallBase*>(ProcCB), TI);
    ASSERT_TRUE(CSI.isTableIndirect(), "Call site is classified as TableIndirect");

    auto ReachingSlots = Solver.getReachingIndicesAt(ProcCB, CSI.indexValue);

    std::cout << "Reaching table slots at @process_buffer indirect call: { ";
    for (int64_t Slot : ReachingSlots) {
        std::cout << Slot << " ";
    }
    std::cout << "}\n";

    // In c.ll, @run_processing calls process_buffer twice with arg 1 and arg 2.
    // Table has: Slot 0 = null, Slot 1 = @increment, Slot 2 = @shift_left.
    ASSERT_EQ(ReachingSlots.size(), 2, "Both slot 1 and slot 2 reach indirect call");
    ASSERT_TRUE(ReachingSlots.count(1) == 1, "Slot 1 (@increment) reaches");
    ASSERT_TRUE(ReachingSlots.count(2) == 1, "Slot 2 (@shift_left) reaches");
    ASSERT_TRUE(ReachingSlots.count(0) == 0, "Slot 0 (null) does NOT reach");

    return 0;
}

int test_rhs_constant_callee_return() {
    std::cout << "\n--- Subtest 4: Callee Returning Constant ---\n";

    LLVMContext Ctx;
    auto M = std::make_unique<Module>("test_const_ret", Ctx);
    Type *I32 = Type::getInt32Ty(Ctx);

    // callee: i32 @get_slot() { ret i32 7; }
    FunctionType *CalleeFT = FunctionType::get(I32, {}, false);
    Function *Callee = Function::Create(CalleeFT, Function::ExternalLinkage, "get_slot", M.get());
    BasicBlock *CalleeBB = BasicBlock::Create(Ctx, "entry", Callee);
    IRBuilder<> Builder(Ctx);
    Builder.SetInsertPoint(CalleeBB);
    Builder.CreateRet(ConstantInt::get(I32, 7));

    // caller: i32 @main() { %slot = call i32 @get_slot(); ret i32 %slot; }
    FunctionType *CallerFT = FunctionType::get(I32, {}, false);
    Function *Caller = Function::Create(CallerFT, Function::ExternalLinkage, "main", M.get());
    BasicBlock *CallerBB = BasicBlock::Create(Ctx, "entry", Caller);
    Builder.SetInsertPoint(CallerBB);
    CallInst *Call = Builder.CreateCall(Callee, {}, "slot");
    Instruction *CallerRet = Builder.CreateRet(Call);

    TableInfo TI = TableInfo::parse(*M);
    CallGraph CG = CallGraph::buildSignatureFiltered(*M, TI);
    ICFG G(*M, CG);
    FlowFunctions FF(*M, G);

    RHSSolver Solver(*M, G, FF);
    Solver.addEntryPoint(Caller);
    Solver.solve();

    ASSERT_TRUE(Solver.hasRun(), "Solver finished execution");

    auto RetFacts = Solver.getReachingFactsAt(CallerRet);
    bool FoundSlot7 = false;
    for (const Fact &F : RetFacts) {
        if (F.isIndex() && F.getValue() == Call && F.getIndex() == 7) {
            FoundSlot7 = true;
        }
    }
    ASSERT_TRUE(FoundSlot7, "Caller received constant return value 7");

    return 0;
}

int main(int argc, char **argv) {
    std::cout << "=== Running RHS / IFDS Worklist Solver Unit Tests ===\n";

    if (test_programmatic_solver() != 0) {
        return 1;
    }

    if (test_rhs_constant_callee_return() != 0) {
        return 1;
    }

    std::string FixturesDir = "tests/fixtures";
    if (argc > 1) {
        FixturesDir = argv[1];
    }

    std::string MultiSigFixture = FixturesDir + "/icall_multi_same_sig_tr3.ll";
    if (test_rhs_multi_target_resolution(MultiSigFixture) != 0) {
        return 1;
    }

    std::string CallbackFixture = FixturesDir + "/icall_buffer_callbacks.ll";
    if (test_rhs_buffer_callbacks(CallbackFixture) != 0) {
        return 1;
    }

    std::cout << "\n============================================================\n";
    std::cout << "    ALL RHS SOLVER TESTS PASSED SUCCESSFULLY!\n";
    std::cout << "============================================================\n";
    return 0;
}
