#include "SigAnalysis.h"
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
    std::cout << "=== Running SigAnalysis Unit Tests ===\n";

    LLVMContext Ctx;
    auto M = std::make_unique<Module>("test_siganalysis_module", Ctx);

    Type *I32 = Type::getInt32Ty(Ctx);
    Type *F32 = Type::getFloatTy(Ctx);
    Type *VoidTy = Type::getVoidTy(Ctx);

    // Target functions:
    // Slot 0: null
    // Slot 1: f_unary_1  : (I32) -> I32
    // Slot 2: f_unary_2  : (I32) -> I32
    // Slot 3: f_binary   : (I32, I32) -> I32
    FunctionType *UnaryFT = FunctionType::get(I32, {I32}, false);
    FunctionType *BinaryFT = FunctionType::get(I32, {I32, I32}, false);
    FunctionType *FloatFT = FunctionType::get(F32, {F32}, false);

    Function *F1 = Function::Create(UnaryFT, Function::ExternalLinkage, "f_unary_1", M.get());
    Function *F2 = Function::Create(UnaryFT, Function::ExternalLinkage, "f_unary_2", M.get());
    Function *F3 = Function::Create(BinaryFT, Function::ExternalLinkage, "f_binary", M.get());

    PointerType *VoidFnPtrTy = PointerType::get(FunctionType::get(VoidTy, false), 0);
    ArrayType *TableArrayTy = ArrayType::get(VoidFnPtrTy, 4);

    Constant *NullEntry = ConstantPointerNull::get(VoidFnPtrTy);
    Constant *F1Cast = ConstantExpr::getBitCast(F1, VoidFnPtrTy);
    Constant *F2Cast = ConstantExpr::getBitCast(F2, VoidFnPtrTy);
    Constant *F3Cast = ConstantExpr::getBitCast(F3, VoidFnPtrTy);

    Constant *Init = ConstantArray::get(TableArrayTy, {NullEntry, F1Cast, F2Cast, F3Cast});
    GlobalVariable *TableGV = new GlobalVariable(
        *M, TableArrayTy, false, GlobalValue::ExternalLinkage, Init, "table_0");

    // Create test caller function
    FunctionType *CallerFT = FunctionType::get(I32, {I32, I32, F32}, false);
    Function *Caller = Function::Create(CallerFT, Function::ExternalLinkage, "test_caller", M.get());
    BasicBlock *BB = BasicBlock::Create(Ctx, "entry", Caller);
    IRBuilder<> Builder(BB);

    Argument *Arg0 = Caller->getArg(0);
    Argument *Arg1 = Caller->getArg(1);
    Argument *Arg2 = Caller->getArg(2);

    // Site 0: Direct call to F1
    CallInst *DirectCall = Builder.CreateCall(UnaryFT, F1, {Arg0}, "call_direct");

    // Site 1: Table indirect with Constant Index 1 (matches F1)
    // Pattern B (folded ConstantExpr)
    Value *ConstGEP1 = ConstantExpr::getGetElementPtr(TableArrayTy, TableGV,
        ArrayRef<Constant*>({Builder.getInt64(0), Builder.getInt64(1)}));
    Value *ConstBC1 = ConstantExpr::getBitCast(cast<Constant>(ConstGEP1),
        PointerType::get(PointerType::get(UnaryFT, 0), 0));
    Value *LoadConst1 = Builder.CreateLoad(PointerType::get(UnaryFT, 0), ConstBC1);
    CallInst *CallConst1 = Builder.CreateCall(UnaryFT, LoadConst1, {Arg0}, "call_const_1");

    // Site 2: Table indirect with Constant Index 0 (null slot -> runtime trap)
    Value *ConstGEP0 = ConstantExpr::getGetElementPtr(TableArrayTy, TableGV,
        ArrayRef<Constant*>({Builder.getInt64(0), Builder.getInt64(0)}));
    Value *ConstBC0 = ConstantExpr::getBitCast(cast<Constant>(ConstGEP0),
        PointerType::get(PointerType::get(UnaryFT, 0), 0));
    Value *LoadConst0 = Builder.CreateLoad(PointerType::get(UnaryFT, 0), ConstBC0);
    CallInst *CallConst0 = Builder.CreateCall(UnaryFT, LoadConst0, {Arg0}, "call_const_null");

    // Site 3: Table indirect with Constant Index 1 but calling with BinaryFT (signature mismatch -> runtime trap)
    Value *ConstBC1_BadSig = ConstantExpr::getBitCast(cast<Constant>(ConstGEP1),
        PointerType::get(PointerType::get(BinaryFT, 0), 0));
    Value *LoadConst1_BadSig = Builder.CreateLoad(PointerType::get(BinaryFT, 0), ConstBC1_BadSig);
    CallInst *CallConst1_BadSig = Builder.CreateCall(BinaryFT, LoadConst1_BadSig, {Arg0, Arg1}, "call_const_badsig");

    // Site 4: Variable index matching exactly 1 function (BinaryFT -> F3)
    Value *IdxVar1 = Builder.CreateZExt(Arg1, Type::getInt64Ty(Ctx));
    Value *GEPVar1 = Builder.CreateGEP(TableArrayTy, TableGV, {Builder.getInt64(0), IdxVar1});
    Value *BCVar1 = Builder.CreateBitCast(GEPVar1, PointerType::get(PointerType::get(BinaryFT, 0), 0));
    Value *LoadVar1 = Builder.CreateLoad(PointerType::get(BinaryFT, 0), BCVar1);
    CallInst *CallVarBinary = Builder.CreateCall(BinaryFT, LoadVar1, {Arg0, Arg1}, "call_var_binary");

    // Site 5: Variable index matching multiple functions (UnaryFT -> F1, F2)
    Value *IdxVar0 = Builder.CreateZExt(Arg0, Type::getInt64Ty(Ctx));
    Value *GEPVar0 = Builder.CreateGEP(TableArrayTy, TableGV, {Builder.getInt64(0), IdxVar0});
    Value *BCVar0 = Builder.CreateBitCast(GEPVar0, PointerType::get(PointerType::get(UnaryFT, 0), 0));
    Value *LoadVar0 = Builder.CreateLoad(PointerType::get(UnaryFT, 0), BCVar0);
    CallInst *CallVarUnary = Builder.CreateCall(UnaryFT, LoadVar0, {Arg0}, "call_var_unary");

    // Site 6: Variable index matching 0 functions in table (FloatFT)
    Value *BCVarFloat = Builder.CreateBitCast(GEPVar0, PointerType::get(PointerType::get(FloatFT, 0), 0));
    Value *LoadVarFloat = Builder.CreateLoad(PointerType::get(FloatFT, 0), BCVarFloat);
    CallInst *CallVarFloat = Builder.CreateCall(FloatFT, LoadVarFloat, {Arg2}, "call_var_float");

    // Site 7: Non-table indirect call (unresolved external pointer)
    GlobalVariable *ExtPtr = new GlobalVariable(*M, PointerType::get(UnaryFT, 0), false,
                                                GlobalValue::ExternalLinkage, nullptr, "ext_ptr");
    Value *LoadExt = Builder.CreateLoad(PointerType::get(UnaryFT, 0), ExtPtr);
    CallInst *CallExt = Builder.CreateCall(UnaryFT, LoadExt, {Arg0}, "call_ext");

    Builder.CreateRet(CallConst1);

    // Parse TableInfo and build initial CallGraph
    TableInfo Table = TableInfo::parse(*M);
    ASSERT_TRUE(Table.isValid(), "TableInfo parsed successfully");

    CallGraph CG = CallGraph::buildSignatureFiltered(*M, Table);
    ASSERT_EQ(CG.size(), 8, "CallGraph has 8 call sites");

    // Run SigAnalysis
    SigAnalysisResult Res = SigAnalysis::run(*M, Table, CG);

    ASSERT_EQ(Res.resolutions.size(), 8, "8 resolutions produced");
    ASSERT_EQ(Res.directCount, 1, "Direct count == 1");
    ASSERT_EQ(Res.constIndexCount, 1, "ConstIndex count == 1");
    ASSERT_EQ(Res.resolvedSingleCount, 1, "ResolvedSingle count == 1");
    ASSERT_EQ(Res.resolvedMultiCount, 1, "ResolvedMulti count == 1");
    ASSERT_EQ(Res.unresolvedCount, 4, "Unresolved count == 4 (null slot, bad sig, 0 matches, ext ptr)");
    ASSERT_EQ(Res.totalDevirtualizable(), 2, "Total devirtualizable == 2 (const index + resolved single)");

    // Verify Site 0 (Direct)
    const CallSiteResolution *R0 = Res.getResolution(DirectCall);
    ASSERT_TRUE(R0 != nullptr, "Resolution found for DirectCall");
    ASSERT_TRUE(R0->category == ResolutionCategory::Direct, "DirectCall is Direct");
    ASSERT_EQ(R0->singleTarget, F1, "DirectCall target is F1");
    ASSERT_TRUE(!R0->isDevirtualizable(), "DirectCall is already direct, not devirtualizable");

    // Verify Site 1 (ResolvedConstIndex)
    const CallSiteResolution *R1 = Res.getResolution(CallConst1);
    ASSERT_TRUE(R1 != nullptr, "Resolution found for CallConst1");
    ASSERT_TRUE(R1->category == ResolutionCategory::ResolvedConstIndex, "CallConst1 is ResolvedConstIndex");
    ASSERT_EQ(R1->singleTarget, F1, "CallConst1 target is F1");
    ASSERT_TRUE(R1->isDevirtualizable(), "CallConst1 is devirtualizable");

    // Verify Site 2 (CallConst0 - Null slot)
    const CallSiteResolution *R2 = Res.getResolution(CallConst0);
    ASSERT_TRUE(R2 != nullptr, "Resolution found for CallConst0");
    ASSERT_TRUE(R2->category == ResolutionCategory::Unresolved, "CallConst0 is Unresolved");
    ASSERT_TRUE(R2->candidates.empty(), "CallConst0 has 0 candidates");
    ASSERT_TRUE(!R2->isDevirtualizable(), "CallConst0 is not devirtualizable");

    // Verify Site 3 (CallConst1_BadSig - Mismatched signature on const index)
    const CallSiteResolution *R3 = Res.getResolution(CallConst1_BadSig);
    ASSERT_TRUE(R3 != nullptr, "Resolution found for CallConst1_BadSig");
    ASSERT_TRUE(R3->category == ResolutionCategory::Unresolved, "CallConst1_BadSig is Unresolved");
    ASSERT_TRUE(R3->candidates.empty(), "CallConst1_BadSig has 0 candidates");

    // Verify Site 4 (ResolvedSingle - BinaryFT matches F3)
    const CallSiteResolution *R4 = Res.getResolution(CallVarBinary);
    ASSERT_TRUE(R4 != nullptr, "Resolution found for CallVarBinary");
    ASSERT_TRUE(R4->category == ResolutionCategory::ResolvedSingle, "CallVarBinary is ResolvedSingle");
    ASSERT_EQ(R4->singleTarget, F3, "CallVarBinary target is F3");
    ASSERT_TRUE(R4->isDevirtualizable(), "CallVarBinary is devirtualizable");

    // Verify Site 5 (ResolvedMulti - UnaryFT matches F1 and F2)
    const CallSiteResolution *R5 = Res.getResolution(CallVarUnary);
    ASSERT_TRUE(R5 != nullptr, "Resolution found for CallVarUnary");
    ASSERT_TRUE(R5->category == ResolutionCategory::ResolvedMulti, "CallVarUnary is ResolvedMulti");
    ASSERT_EQ(R5->candidates.size(), 2, "CallVarUnary has 2 candidates");
    ASSERT_TRUE(!R5->isDevirtualizable(), "CallVarUnary is not devirtualizable (multi-target)");

    // Verify Site 6 (Unresolved - FloatFT matches 0 functions)
    const CallSiteResolution *R6 = Res.getResolution(CallVarFloat);
    ASSERT_TRUE(R6 != nullptr, "Resolution found for CallVarFloat");
    ASSERT_TRUE(R6->category == ResolutionCategory::Unresolved, "CallVarFloat is Unresolved");
    ASSERT_TRUE(R6->candidates.empty(), "CallVarFloat has 0 candidates");

    // Verify Site 7 (Unresolved - External pointer)
    const CallSiteResolution *R7 = Res.getResolution(CallExt);
    ASSERT_TRUE(R7 != nullptr, "Resolution found for CallExt");
    ASSERT_TRUE(R7->category == ResolutionCategory::Unresolved, "CallExt is Unresolved");
    ASSERT_TRUE(R7->candidates.empty(), "CallExt has 0 candidates");

    // Verify CallGraph candidate synchronization
    ASSERT_EQ(CG.getCandidates(CallConst1)->size(), 1, "CG has 1 candidate for CallConst1");
    ASSERT_EQ((*CG.getCandidates(CallConst1))[0], F1, "CG candidate for CallConst1 is F1");
    ASSERT_EQ(CG.getCandidates(CallVarBinary)->size(), 1, "CG has 1 candidate for CallVarBinary");
    ASSERT_EQ((*CG.getCandidates(CallVarBinary))[0], F3, "CG candidate for CallVarBinary is F3");
    ASSERT_EQ(CG.getCandidates(CallVarUnary)->size(), 2, "CG has 2 candidates for CallVarUnary");
    ASSERT_EQ(CG.getCandidates(CallVarFloat)->size(), 0, "CG has 0 candidates for CallVarFloat");

    std::cout << "\nAll SigAnalysis unit tests passed successfully!\n";
    return 0;
}
