#include "CallGraph.h"
#include "ICFG.h"
#include "TableInfo.h"
#include "TaintDomain.h"
#include "TaintFlowFunctions.h"
#include "TaintSolver.h"

#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Instructions.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>

#include <cassert>
#include <iostream>
#include <vector>

using namespace wasm_analysis;

static void testIntraproceduralTaintReachability() {
    std::cout << "[Test 1] Intraprocedural Taint Reachability & Trace Reconstruction..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_mod", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    // Create a mock fgets function: i8* (i8*, i32, i8*)
    llvm::Type *I8PtrTy = Builder.getInt8PtrTy();
    llvm::Type *I32Ty = Builder.getInt32Ty();
    llvm::FunctionType *FgetsFT = llvm::FunctionType::get(I8PtrTy, {I8PtrTy, I32Ty, I8PtrTy}, false);
    llvm::Function *FgetsFunc = llvm::Function::Create(FgetsFT, llvm::Function::ExternalLinkage, "fgets", Mod);

    // Create test function
    llvm::FunctionType *MainFT = llvm::FunctionType::get(Builder.getVoidTy(), false);
    llvm::Function *MainFunc = llvm::Function::Create(MainFT, llvm::Function::ExternalLinkage, "main", Mod);
    llvm::BasicBlock *EntryBB = llvm::BasicBlock::Create(Ctx, "entry", MainFunc);
    Builder.SetInsertPoint(EntryBB);

    // Allocate buffer
    llvm::AllocaInst *Buf = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(64), "buf");
    Builder.CreateCall(FgetsFunc, {Buf, Builder.getInt32(64), llvm::Constant::getNullValue(I8PtrTy)});

    // Untainted constant
    llvm::Value *CleanConst = Builder.getInt32(42);

    // Arithmetic on tainted return value (or buffer)
    llvm::Value *BufPtrInt = Builder.CreatePtrToInt(Buf, I32Ty, "buf_int");
    llvm::Instruction *AddInst = llvm::cast<llvm::Instruction>(Builder.CreateAdd(BufPtrInt, Builder.getInt32(10), "add"));
    llvm::Instruction *CastInst = llvm::cast<llvm::Instruction>(Builder.CreateZExt(AddInst, Builder.getInt64Ty(), "zext"));
    llvm::Instruction *Ret = Builder.CreateRetVoid();

    TableInfo TI = TableInfo::parse(Mod);
    CallGraph CG = CallGraph::buildSignatureFiltered(Mod, TI);
    ICFG G(Mod, CG);
    TaintFlowFunctions TFF(Mod, G);
    TaintSolver Solver(Mod, G, TFF);

    Solver.solve();
    assert(Solver.hasRun());

    // FgetsCall should have introduced taint on Buf (Buffer source)
    assert(Solver.isTaintedAt(AddInst, Buf));
    assert(Solver.isTaintedAt(CastInst, AddInst));
    assert(Solver.isTaintedAt(Ret, CastInst));

    // CleanConst is not tainted
    assert(!Solver.isTaintedAt(Ret, CleanConst));

    // Trace reconstruction
    std::vector<const llvm::Instruction*> Trace = Solver.getTaintTrace(Ret, CastInst);
    assert(!Trace.empty());
    assert(Trace.back() == Ret || Trace.back() == CastInst);
    std::cout << "  -> Passed. Trace size: " << Trace.size() << std::endl;
}

static void testInterproceduralCallAndReturnTaint() {
    std::cout << "[Test 2] Interprocedural Call-to-Start & Return-to-Caller Flow..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_mod", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    llvm::Type *I32Ty = Builder.getInt32Ty();

    // Callee: int helper(int x) { return x + 100; }
    llvm::FunctionType *HelperFT = llvm::FunctionType::get(I32Ty, {I32Ty}, false);
    llvm::Function *HelperFunc = llvm::Function::Create(HelperFT, llvm::Function::ExternalLinkage, "helper", Mod);
    llvm::BasicBlock *HelperBB = llvm::BasicBlock::Create(Ctx, "entry", HelperFunc);
    Builder.SetInsertPoint(HelperBB);
    llvm::Value *HelperArg = HelperFunc->getArg(0);
    llvm::Instruction *HelperAdd = llvm::cast<llvm::Instruction>(Builder.CreateAdd(HelperArg, Builder.getInt32(100), "callee_add"));
    Builder.CreateRet(HelperAdd);

    // Caller: void main() { int t = 5; int res = helper(t); }
    llvm::FunctionType *MainFT = llvm::FunctionType::get(Builder.getVoidTy(), false);
    llvm::Function *MainFunc = llvm::Function::Create(MainFT, llvm::Function::ExternalLinkage, "main", Mod);
    llvm::BasicBlock *MainBB = llvm::BasicBlock::Create(Ctx, "entry", MainFunc);
    Builder.SetInsertPoint(MainBB);

    // Mock source: getenv()
    llvm::Type *I8PtrTy = Builder.getInt8PtrTy();
    llvm::FunctionType *GetenvFT = llvm::FunctionType::get(I8PtrTy, {I8PtrTy}, false);
    llvm::Function *GetenvFunc = llvm::Function::Create(GetenvFT, llvm::Function::ExternalLinkage, "getenv", Mod);
    llvm::CallInst *GetenvCall = Builder.CreateCall(GetenvFunc, {llvm::Constant::getNullValue(I8PtrTy)});
    llvm::Instruction *TaintedInt = llvm::cast<llvm::Instruction>(Builder.CreatePtrToInt(GetenvCall, I32Ty, "t_int"));

    llvm::CallInst *CallHelper = Builder.CreateCall(HelperFunc, {TaintedInt}, "call_helper");
    llvm::Instruction *AfterCall = llvm::cast<llvm::Instruction>(Builder.CreateAdd(CallHelper, Builder.getInt32(1), "after_call"));
    llvm::Instruction *Ret = Builder.CreateRetVoid();

    TableInfo TI = TableInfo::parse(Mod);
    CallGraph CG = CallGraph::buildSignatureFiltered(Mod, TI);
    ICFG G(Mod, CG);
    TaintFlowFunctions TFF(Mod, G);
    TaintSolver Solver(Mod, G, TFF);

    Solver.solve();

    // 1. In helper: formal param HelperArg is tainted
    assert(Solver.isTaintedAt(HelperAdd, HelperArg));

    // 2. In helper: return value HelperAdd is tainted
    assert(Solver.isTaintedAt(HelperAdd->getNextNode(), HelperAdd));

    // 3. In caller: CallHelper result is tainted
    assert(Solver.isTaintedAt(AfterCall, CallHelper));
    assert(Solver.isTaintedAt(Ret, AfterCall));

    // 4. Summary edge created
    assert(Solver.getNumSummaryEdges() > 0);

    std::cout << "  -> Passed. Summary edges: " << Solver.getNumSummaryEdges() << std::endl;
}

static void testStackSlotSpillAndReload() {
    std::cout << "[Test 3] Stack Slot Memory Taint across Store & Load..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_mod", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    llvm::Type *I32Ty = Builder.getInt32Ty();
    llvm::FunctionType *FT = llvm::FunctionType::get(Builder.getVoidTy(), false);
    llvm::Function *F = llvm::Function::Create(FT, llvm::Function::ExternalLinkage, "main", Mod);
    llvm::BasicBlock *BB = llvm::BasicBlock::Create(Ctx, "entry", F);
    Builder.SetInsertPoint(BB);

    // Mock source: getenv()
    llvm::Type *I8PtrTy = Builder.getInt8PtrTy();
    llvm::FunctionType *GetenvFT = llvm::FunctionType::get(I8PtrTy, {I8PtrTy}, false);
    llvm::Function *GetenvFunc = llvm::Function::Create(GetenvFT, llvm::Function::ExternalLinkage, "getenv", Mod);
    llvm::CallInst *GetenvCall = Builder.CreateCall(GetenvFunc, {llvm::Constant::getNullValue(I8PtrTy)});
    llvm::Instruction *TaintedVal = llvm::cast<llvm::Instruction>(Builder.CreatePtrToInt(GetenvCall, I32Ty, "tainted_val"));

    // Stack alloca + NotDec pattern: %stack_addr + -8
    llvm::AllocaInst *StackAlloca = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(128), "stack");
    llvm::Value *StackAddr = Builder.CreatePtrToInt(StackAlloca, I32Ty, "stack_addr");
    llvm::Value *OffsetVal = Builder.CreateAdd(StackAddr, Builder.getInt32(-8), "calcOffset");
    llvm::Value *SlotPtr = Builder.CreateIntToPtr(OffsetVal, I32Ty->getPointerTo(), "slot_ptr");

    // Store tainted value into slot -8
    Builder.CreateStore(TaintedVal, SlotPtr);

    // Reload from slot -8 -> should be tainted
    llvm::Instruction *Load1 = Builder.CreateLoad(I32Ty, SlotPtr, "load1");

    // Overwrite slot -8 with clean constant 0 -> kills taint
    llvm::Instruction *StoreClean = Builder.CreateStore(Builder.getInt32(0), SlotPtr);

    // Reload again -> should NOT be tainted
    llvm::Instruction *Load2 = Builder.CreateLoad(I32Ty, SlotPtr, "load2");

    llvm::Instruction *Ret = Builder.CreateRetVoid();

    TableInfo TI = TableInfo::parse(Mod);
    CallGraph CG = CallGraph::buildSignatureFiltered(Mod, TI);
    ICFG G(Mod, CG);
    TaintFlowFunctions TFF(Mod, G);
    TaintSolver Solver(Mod, G, TFF);

    Solver.solve();

    // After Store1: slot -8 is tainted
    assert(Solver.isOffsetTaintedAt(Load1, -8));
    assert(Solver.isTaintedAt(StoreClean, Load1));

    // After StoreClean: slot -8 is killed, Load2 is NOT tainted
    assert(!Solver.isOffsetTaintedAt(Load2, -8));
    assert(!Solver.isTaintedAt(Ret, Load2));

    std::cout << "  -> Passed." << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "      TEST SUITE: TaintSolver (T20)     " << std::endl;
    std::cout << "========================================" << std::endl;

    testIntraproceduralTaintReachability();
    testInterproceduralCallAndReturnTaint();
    testStackSlotSpillAndReload();

    std::cout << "All TaintSolver tests passed successfully!" << std::endl;
    return 0;
}
