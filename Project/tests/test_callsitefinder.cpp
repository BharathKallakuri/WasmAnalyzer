#include "CallSiteFinder.h"
#include "TableInfo.h"
#include "WasmSig.h"

#include <llvm/IR/Constants.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>

#include <cassert>
#include <iostream>

using namespace wasm_analysis;
using namespace llvm;

static void assert_test(bool condition, const char *msg) {
    if (!condition) {
        std::cerr << "FAIL: " << msg << "\n";
        std::exit(1);
    }
    std::cout << "PASS: " << msg << "\n";
}

int main() {
    LLVMContext Ctx;
    Module M("test_callsites", Ctx);
    M.setDataLayout("e-m:e-p:32:32-i64:64-n32:64-S128");

    Type *I32 = Type::getInt32Ty(Ctx);
    Type *VoidTy = Type::getVoidTy(Ctx);
    FunctionType *UnaryFT = FunctionType::get(I32, {I32}, false);

    // Target functions
    Function *F_Target0 = Function::Create(UnaryFT, Function::InternalLinkage, "target0", M);
    Function *F_Target1 = Function::Create(UnaryFT, Function::InternalLinkage, "target1", M);

    // Build @table_0: [target0, target1]
    FunctionType *VoidFuncTy = FunctionType::get(VoidTy, false);
    PointerType *VoidFuncPtrTy = PointerType::get(VoidFuncTy, 0);

    Constant *Cast0 = ConstantExpr::getBitCast(F_Target0, VoidFuncPtrTy);
    Constant *Cast1 = ConstantExpr::getBitCast(F_Target1, VoidFuncPtrTy);
    ArrayType *ArrTy = ArrayType::get(VoidFuncPtrTy, 2);
    Constant *TableInit = ConstantArray::get(ArrTy, {Cast0, Cast1});

    GlobalVariable *Table = new GlobalVariable(
        M, ArrTy, false, GlobalValue::ExternalLinkage, TableInit, "table_0");

    TableInfo TI = TableInfo::parse(M);
    assert_test(TI.isValid(), "TableInfo parsed successfully");

    // Create a caller function that contains:
    // 1. Direct call to target0
    // 2. Pattern A table-indirect call (variable GEP instruction)
    // 3. Pattern B table-indirect call (ConstantExpr GEP with constant index 1)
    // 4. Unresolved indirect call (loaded from an alloca)
    FunctionType *CallerFT = FunctionType::get(I32, {I32}, false);
    Function *Caller = Function::Create(CallerFT, Function::ExternalLinkage, "caller_func", M);
    BasicBlock *BB = BasicBlock::Create(Ctx, "entry", Caller);
    IRBuilder<> Builder(BB);

    Value *Arg = Caller->getArg(0);

    // 1. Direct call
    CallInst *DirectCall = Builder.CreateCall(UnaryFT, F_Target0, {Arg});

    // 2. Pattern A: Variable GEP instruction into table_0
    Value *Zero = Builder.getInt32(0);
    Value *VarGEP = Builder.CreateGEP(ArrTy, Table, {Zero, Arg});
    Value *TypedPtrA = Builder.CreateBitCast(VarGEP, PointerType::get(UnaryFT, 0)->getPointerTo());
    Value *FuncPtrA = Builder.CreateLoad(PointerType::get(UnaryFT, 0), TypedPtrA);
    CallInst *PatternACall = Builder.CreateCall(UnaryFT, FuncPtrA, {Arg});

    // 3. Pattern B: ConstantExpr GEP into table_0 with constant index 1
    Constant *ConstGEP = ConstantExpr::getGetElementPtr(
        ArrTy, Table, ArrayRef<Constant *>({Builder.getInt32(0), Builder.getInt32(1)}));
    Constant *TypedPtrB = ConstantExpr::getBitCast(
        ConstGEP, PointerType::get(UnaryFT, 0)->getPointerTo());
    Value *FuncPtrB = Builder.CreateLoad(PointerType::get(UnaryFT, 0), TypedPtrB);
    CallInst *PatternBCall = Builder.CreateCall(UnaryFT, FuncPtrB, {Arg});

    // 4. Unresolved indirect call: loaded from a local alloca
    AllocaInst *AllocaFP = Builder.CreateAlloca(PointerType::get(UnaryFT, 0));
    Value *LoadedUnresolved = Builder.CreateLoad(PointerType::get(UnaryFT, 0), AllocaFP);
    CallInst *UnresolvedCall = Builder.CreateCall(UnaryFT, LoadedUnresolved, {Arg});

    Builder.CreateRet(PatternBCall);

    // --- Run CallSiteFinder ---
    std::vector<CallSiteInfo> Sites = CallSiteFinder::findInFunction(*Caller, TI);
    assert_test(Sites.size() == 4, "Found exactly 4 call sites");

    // Test Site 1: Direct
    assert_test(Sites[0].callInst == DirectCall, "Site 0 is DirectCall");
    assert_test(Sites[0].isDirect(), "Site 0 classified as Direct");
    assert_test(Sites[0].directCallee == F_Target0, "Site 0 target is target0");

    // Test Site 2: Pattern A (Table-Indirect with Variable GEP)
    assert_test(Sites[1].callInst == PatternACall, "Site 1 is PatternACall");
    assert_test(Sites[1].isTableIndirect(), "Site 1 classified as TableIndirect");
    assert_test(Sites[1].gepInst == VarGEP, "Site 1 gepInst matches VarGEP");
    assert_test(!Sites[1].hasConstantIndex, "Site 1 does NOT have constant index");
    assert_test(Sites[1].indexValue == Arg, "Site 1 indexValue matches Arg");
    assert_test(Sites[1].expectedSig.toString() == "(I32) -> I32", "Site 1 signature is (I32) -> I32");

    // Test Site 3: Pattern B (Table-Indirect with ConstantExpr)
    assert_test(Sites[2].callInst == PatternBCall, "Site 2 is PatternBCall");
    assert_test(Sites[2].isTableIndirect(), "Site 2 classified as TableIndirect");
    assert_test(Sites[2].gepInst == nullptr, "Site 2 gepInst is nullptr (folded in ConstantExpr)");
    assert_test(Sites[2].hasConstantIndex, "Site 2 has constant index");
    assert_test(Sites[2].constantIndex == 1, "Site 2 constant index is 1");
    assert_test(Sites[2].expectedSig.toString() == "(I32) -> I32", "Site 2 signature is (I32) -> I32");

    // Test Site 4: Unresolved
    assert_test(Sites[3].callInst == UnresolvedCall, "Site 3 is UnresolvedCall");
    assert_test(Sites[3].isUnresolved(), "Site 3 classified as Unresolved");

    std::cout << "\nAll CallSiteFinder unit tests passed successfully!\n";
    return 0;
}
