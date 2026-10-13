#include "Devirtualize.h"
#include "CallGraph.h"
#include "CallSiteFinder.h"
#include "SigAnalysis.h"
#include "TableInfo.h"
#include "WasmSig.h"
#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Verifier.h>
#include <llvm/Support/raw_ostream.h>
#include <cassert>
#include <iostream>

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

int main() {
    std::cout << "=== Running Devirtualizer Unit Tests ===\n";

    LLVMContext Ctx;
    auto M = std::make_unique<Module>("test_devirt_module", Ctx);
    // Set 32-bit datalayout for wasm
    M->setDataLayout("e-m:e-p:32:32-i64:64-n32:64-S128");

    Type *I32 = Type::getInt32Ty(Ctx);
    Type *I8Ptr = PointerType::get(Type::getInt8Ty(Ctx), 0);
    Type *I32Ptr = PointerType::get(Type::getInt32Ty(Ctx), 0);
    Type *VoidTy = Type::getVoidTy(Ctx);

    // Target functions:
    // Slot 0: null
    // Slot 1: f_unary_1         : (I32) -> I32
    // Slot 2: f_unary_2         : (I32) -> I32
    // Slot 3: f_binary          : (I32, I32) -> I32
    // Slot 4: f_recovered_args  : (i8*, i32*) -> i32, WasmSig = (I32, I32) -> I32
    // Slot 5: f_recovered_ret   : (i32) -> i8*,      WasmSig = (I32) -> I32
    FunctionType *UnaryFT = FunctionType::get(I32, {I32}, false);
    FunctionType *BinaryFT = FunctionType::get(I32, {I32, I32}, false);
    FunctionType *RecovArgsFT = FunctionType::get(I32, {I8Ptr, I32Ptr}, false);
    FunctionType *RecovRetFT = FunctionType::get(I8Ptr, {I32}, false);

    Function *F1 = Function::Create(UnaryFT, Function::ExternalLinkage, "f_unary_1", M.get());
    Function *F2 = Function::Create(UnaryFT, Function::ExternalLinkage, "f_unary_2", M.get());
    Function *F3 = Function::Create(BinaryFT, Function::ExternalLinkage, "f_binary", M.get());

    // Basic blocks in targets so they are defined
    BasicBlock *F1BB = BasicBlock::Create(Ctx, "entry", F1);
    IRBuilder<>(F1BB).CreateRet(F1->getArg(0));

    BasicBlock *F2BB = BasicBlock::Create(Ctx, "entry", F2);
    IRBuilder<>(F2BB).CreateRet(F2->getArg(0));

    BasicBlock *F3BB = BasicBlock::Create(Ctx, "entry", F3);
    IRBuilder<>(F3BB).CreateRet(IRBuilder<>(F3BB).CreateAdd(F3->getArg(0), F3->getArg(1)));

    // Create table with 4 slots: [null, F1, F2, F3]
    PointerType *VoidFnPtrTy = PointerType::get(FunctionType::get(VoidTy, false), 0);
    ArrayType *TableArrayTy = ArrayType::get(VoidFnPtrTy, 4);

    Constant *NullEntry = ConstantPointerNull::get(VoidFnPtrTy);
    Constant *F1Cast = ConstantExpr::getBitCast(F1, VoidFnPtrTy);
    Constant *F2Cast = ConstantExpr::getBitCast(F2, VoidFnPtrTy);
    Constant *F3Cast = ConstantExpr::getBitCast(F3, VoidFnPtrTy);

    Constant *Init = ConstantArray::get(TableArrayTy, {NullEntry, F1Cast, F2Cast, F3Cast});
    GlobalVariable *TableGV = new GlobalVariable(
        *M, TableArrayTy, false, GlobalValue::ExternalLinkage, Init, "table_0");

    // Create caller function
    FunctionType *CallerFT = FunctionType::get(I32, {I32, I32}, false);
    Function *Caller = Function::Create(CallerFT, Function::ExternalLinkage, "caller_func", M.get());
    BasicBlock *EntryBB = BasicBlock::Create(Ctx, "entry", Caller);
    IRBuilder<> Builder(EntryBB);

    Argument *Arg0 = Caller->getArg(0);
    Argument *Arg1 = Caller->getArg(1);

    // Call 0: Direct call to F1
    CallInst *DirectCall = Builder.CreateCall(UnaryFT, F1, {Arg0}, "direct_call");

    // Call 1: Constant index 1 indirect call (Pattern B ConstantExpr) -> ResolvedConstIndex (F1)
    Value *ConstGEP1 = ConstantExpr::getGetElementPtr(TableArrayTy, TableGV,
        ArrayRef<Constant*>({Builder.getInt64(0), Builder.getInt64(1)}));
    Value *ConstBC1 = ConstantExpr::getBitCast(cast<Constant>(ConstGEP1),
        PointerType::get(PointerType::get(UnaryFT, 0), 0));
    Value *LoadConst1 = Builder.CreateLoad(PointerType::get(UnaryFT, 0), ConstBC1, "load_const1");
    CallInst *CallConst1 = Builder.CreateCall(UnaryFT, LoadConst1, {Arg0}, "call_const1");

    // Call 2: Variable index indirect call matching F3 (BinaryFT) -> ResolvedSingle (F3)
    Value *IdxVar2 = Builder.CreateZExt(Arg1, Type::getInt64Ty(Ctx));
    Value *GEP2 = Builder.CreateGEP(TableArrayTy, TableGV, {Builder.getInt64(0), IdxVar2}, "gep2");
    Value *BC2 = Builder.CreateBitCast(GEP2, PointerType::get(PointerType::get(BinaryFT, 0), 0), "bc2");
    Value *LoadVar2 = Builder.CreateLoad(PointerType::get(BinaryFT, 0), BC2, "load2");
    CallInst *CallSingleSig = Builder.CreateCall(BinaryFT, LoadVar2, {Arg0, Arg1}, "call_single_sig");

    // Call 3: Variable index indirect call matching F1 and F2 (UnaryFT) -> ResolvedMulti (F1, F2)
    Value *IdxVar3 = Builder.CreateZExt(Arg0, Type::getInt64Ty(Ctx));
    Value *GEP3 = Builder.CreateGEP(TableArrayTy, TableGV, {Builder.getInt64(0), IdxVar3}, "gep3");
    Value *BC3 = Builder.CreateBitCast(GEP3, PointerType::get(PointerType::get(UnaryFT, 0), 0), "bc3");
    Value *LoadVar3 = Builder.CreateLoad(PointerType::get(UnaryFT, 0), BC3, "load3");
    CallInst *CallMultiSig = Builder.CreateCall(UnaryFT, LoadVar3, {Arg0}, "call_multi_sig");

    Value *Sum = Builder.CreateAdd(DirectCall, CallConst1);
    Sum = Builder.CreateAdd(Sum, CallSingleSig);
    Sum = Builder.CreateAdd(Sum, CallMultiSig);
    Builder.CreateRet(Sum);

    // Initial module verification
    ASSERT_TRUE(!verifyModule(*M, &errs()), "Initial module passes verification");

    // Step 1: Parse Table & Build CallGraph
    TableInfo Table = TableInfo::parse(*M);
    ASSERT_TRUE(Table.isValid(), "Table is valid");

    CallGraph CG = CallGraph::buildSignatureFiltered(*M, Table);
    ASSERT_EQ(CG.size(), 4, "4 initial call sites");

    // Step 2: Run SigAnalysis
    SigAnalysisResult SigRes = SigAnalysis::run(*M, Table, CG);
    ASSERT_EQ(SigRes.totalDevirtualizable(), 2, "2 devirtualizable sites (ConstIndex + SingleSig)");

    // Step 3: Run Devirtualizer
    DevirtualizeStats Stats = Devirtualizer::run(*M, SigRes, CG);
    ASSERT_EQ(Stats.sitesDevirtualized, 2, "Devirtualized exactly 2 sites");
    ASSERT_EQ(Stats.constIndexDevirtualized, 1, "1 from const index");
    ASSERT_EQ(Stats.singleSigDevirtualized, 1, "1 from unique signature");
    ASSERT_EQ(Stats.castsInserted, 0, "0 casts needed for identical types");

    // Verify module integrity after Devirtualizer
    ASSERT_TRUE(!verifyModule(*M, &errs()), "Devirtualized module passes verifyModule");

    // Verify CallGraph updated
    CallGraphMetrics CGM = CG.computeMetrics();
    ASSERT_EQ(CGM.directCallSites, 3, "Direct calls increased to 3 (1 orig + 2 devirtualized)");
    ASSERT_EQ(CGM.totalIndirectSites, 1, "Indirect calls decreased to 1 (CallMultiSig)");
    ASSERT_EQ(CGM.multiTargetSites, 1, "1 multi-target site remains indirect");

    // Verify dead code removal: LoadConst1 and LoadVar2 should be erased
    // Check that CallMultiSig is still indirect
    ASSERT_TRUE(CallMultiSig->getCalledFunction() == nullptr, "CallMultiSig remains indirect");

    // Now test Type Recovery Casts on arguments and return values using standalone devirtualizeCallSite:
    std::cout << "\n--- Testing Cast Insertion on Type Recovery ---\n";
    {
        Function *TargetArgs = Function::Create(RecovArgsFT, Function::ExternalLinkage, "f_recov_args", M.get());
        BasicBlock *TArgBB = BasicBlock::Create(Ctx, "entry", TargetArgs);
        IRBuilder<>(TArgBB).CreateRet(Builder.getInt32(123));

        // Create caller with call i32 %fp(i32, i32) where target expects (i8*, i32*)
        Function *TestCastCaller = Function::Create(CallerFT, Function::ExternalLinkage, "test_cast_caller", M.get());
        BasicBlock *TBB = BasicBlock::Create(Ctx, "entry", TestCastCaller);
        IRBuilder<> TBuilder(TBB);

        GlobalVariable *DummyPtr = new GlobalVariable(*M, PointerType::get(BinaryFT, 0), false,
                                                     GlobalValue::ExternalLinkage, nullptr, "dummy_fn_ptr");
        Value *DummyLoad = TBuilder.CreateLoad(PointerType::get(BinaryFT, 0), DummyPtr);
        CallInst *ICall = TBuilder.CreateCall(BinaryFT, DummyLoad, {TestCastCaller->getArg(0), TestCastCaller->getArg(1)});
        TBuilder.CreateRet(ICall);

        ASSERT_TRUE(!verifyModule(*M, &errs()), "Module before arg cast devirtualization is valid");

        unsigned CastsInserted = 0;
        CallBase *NewCB = Devirtualizer::devirtualizeCallSite(ICall, TargetArgs, CastsInserted);
        ASSERT_TRUE(NewCB != nullptr, "devirtualizeCallSite succeeded");
        ASSERT_EQ(CastsInserted, 2, "2 inttoptr argument casts inserted");
        ASSERT_TRUE(NewCB->getCalledFunction() == TargetArgs, "Target is TargetArgs");

        // Verify arguments passed to NewCB are IntToPtr
        ASSERT_TRUE(isa<IntToPtrInst>(NewCB->getArgOperand(0)), "Arg 0 was cast via inttoptr");
        ASSERT_TRUE(isa<IntToPtrInst>(NewCB->getArgOperand(1)), "Arg 1 was cast via inttoptr");

        ASSERT_TRUE(!verifyModule(*M, &errs()), "Module after argument cast devirtualization is valid!");
    }

    // Test Return Value Cast:
    {
        Function *TargetRet = Function::Create(RecovRetFT, Function::ExternalLinkage, "f_recov_ret", M.get());
        BasicBlock *TRetBB = BasicBlock::Create(Ctx, "entry", TargetRet);
        IRBuilder<>(TRetBB).CreateRet(ConstantPointerNull::get(cast<PointerType>(I8Ptr)));

        // Create caller with %val = call i32 %fp(i32 %arg), followed by %add = add i32 %val, 1
        Function *TestRetCaller = Function::Create(CallerFT, Function::ExternalLinkage, "test_ret_caller", M.get());
        BasicBlock *TBB = BasicBlock::Create(Ctx, "entry", TestRetCaller);
        IRBuilder<> TBuilder(TBB);

        GlobalVariable *DummyPtr2 = new GlobalVariable(*M, PointerType::get(UnaryFT, 0), false,
                                                      GlobalValue::ExternalLinkage, nullptr, "dummy_fn_ptr2");
        Value *DummyLoad2 = TBuilder.CreateLoad(PointerType::get(UnaryFT, 0), DummyPtr2);
        CallInst *ICall2 = TBuilder.CreateCall(UnaryFT, DummyLoad2, {TestRetCaller->getArg(0)});
        Value *UserAdd = TBuilder.CreateAdd(ICall2, TBuilder.getInt32(10), "user_add");
        TBuilder.CreateRet(UserAdd);

        ASSERT_TRUE(!verifyModule(*M, &errs()), "Module before return cast devirtualization is valid");

        unsigned CastsInserted2 = 0;
        CallBase *NewCB2 = Devirtualizer::devirtualizeCallSite(ICall2, TargetRet, CastsInserted2);
        ASSERT_TRUE(NewCB2 != nullptr, "devirtualizeCallSite succeeded");
        ASSERT_EQ(CastsInserted2, 1, "1 ptrtoint return cast inserted");
        ASSERT_TRUE(NewCB2->getCalledFunction() == TargetRet, "Target is TargetRet");

        // Verify UserAdd now uses a PtrToIntInst
        auto *AddInst = cast<Instruction>(UserAdd);
        ASSERT_TRUE(isa<PtrToIntInst>(AddInst->getOperand(0)), "UserAdd operand 0 is PtrToIntInst");

        ASSERT_TRUE(!verifyModule(*M, &errs()), "Module after return cast devirtualization is valid!");
    }

    std::cout << "\nAll Devirtualizer unit tests passed successfully!\n";
    return 0;
}
