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

    // --- TEST 1: Normal Static Table Parsing ---
    {
        Module M("test_static_table", Ctx);
        M.setDataLayout("e-m:e-p:32:32-i64:64-n32:64-S128");

        Type *I32 = Type::getInt32Ty(Ctx);
        Type *VoidTy = Type::getVoidTy(Ctx);
        FunctionType *FT_Unary = FunctionType::get(I32, {I32}, false);
        FunctionType *FT_Binary = FunctionType::get(VoidTy, {I32, I32}, false);

        Function *F1 = Function::Create(FT_Unary, Function::InternalLinkage, "func1", M);
        Function *F2 = Function::Create(FT_Unary, Function::InternalLinkage, "func2", M);
        Function *F3 = Function::Create(FT_Binary, Function::InternalLinkage, "func3", M);

        // Function pointer type void ()*
        FunctionType *VoidFuncTy = FunctionType::get(VoidTy, false);
        PointerType *VoidFuncPtrTy = PointerType::get(VoidFuncTy, 0);

        // Constant array: [null, bitcast(F1), bitcast(F2), bitcast(F3)]
        Constant *NullElem = ConstantPointerNull::get(VoidFuncPtrTy);
        Constant *F1Cast = ConstantExpr::getBitCast(F1, VoidFuncPtrTy);
        Constant *F2Cast = ConstantExpr::getBitCast(F2, VoidFuncPtrTy);
        Constant *F3Cast = ConstantExpr::getBitCast(F3, VoidFuncPtrTy);

        ArrayType *ArrTy = ArrayType::get(VoidFuncPtrTy, 4);
        Constant *Init = ConstantArray::get(ArrTy, {NullElem, F1Cast, F2Cast, F3Cast});

        GlobalVariable *Table = new GlobalVariable(
            M, ArrTy, false, GlobalValue::ExternalLinkage, Init, "table_0");
        (void)Table;

        TableInfo TI = TableInfo::parse(M);
        assert_test(TI.isValid(), "TableInfo parsed successfully");
        assert_test(TI.getName() == "table_0", "Table name is table_0");
        assert_test(TI.size() == 4, "Table size is 4");
        assert_test(!TI.isMutable(), "Table is statically immutable");

        assert_test(TI.isSlotNull(0), "Slot 0 is null");
        assert_test(!TI.isSlotNull(1), "Slot 1 is not null");
        assert_test(TI.getFunction(1) == F1, "Slot 1 function is F1");
        assert_test(TI.getFunction(2) == F2, "Slot 2 function is F2");
        assert_test(TI.getFunction(3) == F3, "Slot 3 function is F3");
        assert_test(TI.getFunction(99) == nullptr, "Out-of-bounds slot returns nullptr");

        // Signature filtering
        WasmSig UnarySig({WasmValKind::I32}, WasmValKind::I32);
        std::vector<unsigned> UnarySlots = TI.getMatchingSlots(UnarySig);
        assert_test(UnarySlots.size() == 2 && UnarySlots[0] == 1 && UnarySlots[1] == 2,
                    "Unary signature matches slots 1 and 2");

        std::set<Function *> UnaryFuncs = TI.getMatchingFunctions(UnarySig);
        assert_test(UnaryFuncs.size() == 2 && UnaryFuncs.count(F1) && UnaryFuncs.count(F2),
                    "Unary candidate set contains {F1, F2}");

        WasmSig BinarySig({WasmValKind::I32, WasmValKind::I32}, WasmValKind::Void);
        std::set<Function *> BinaryFuncs = TI.getMatchingFunctions(BinarySig);
        assert_test(BinaryFuncs.size() == 1 && BinaryFuncs.count(F3),
                    "Binary candidate set contains exactly {F3}");
    }

    // --- TEST 2: Deduplication by Function (Same Function in Multiple Slots) ---
    {
        Module M("test_dedup", Ctx);
        M.setDataLayout("e-m:e-p:32:32-i64:64-n32:64-S128");

        Type *I32 = Type::getInt32Ty(Ctx);
        FunctionType *FT = FunctionType::get(I32, {I32}, false);
        Function *F_Dup = Function::Create(FT, Function::InternalLinkage, "dup_func", M);

        FunctionType *VoidFuncTy = FunctionType::get(Type::getVoidTy(Ctx), false);
        PointerType *VoidFuncPtrTy = PointerType::get(VoidFuncTy, 0);

        Constant *FCast = ConstantExpr::getBitCast(F_Dup, VoidFuncPtrTy);
        ArrayType *ArrTy = ArrayType::get(VoidFuncPtrTy, 3);
        // Slots: [dup_func, dup_func, null]
        Constant *Init = ConstantArray::get(ArrTy, {FCast, FCast, ConstantPointerNull::get(VoidFuncPtrTy)});

        new GlobalVariable(M, ArrTy, false, GlobalValue::ExternalLinkage, Init, "table_0");

        TableInfo TI = TableInfo::parse(M);
        WasmSig Sig({WasmValKind::I32}, WasmValKind::I32);

        std::vector<unsigned> Slots = TI.getMatchingSlots(Sig);
        assert_test(Slots.size() == 2, "Matches 2 slots (0 and 1)");

        std::set<Function *> Funcs = TI.getMatchingFunctions(Sig);
        assert_test(Funcs.size() == 1 && Funcs.count(F_Dup),
                    "Deduplication: exactly 1 unique candidate function in set");
    }

    // --- TEST 3: Mutability Detection via Store ---
    {
        Module M("test_mutable_store", Ctx);
        FunctionType *VoidFuncTy = FunctionType::get(Type::getVoidTy(Ctx), false);
        PointerType *VoidFuncPtrTy = PointerType::get(VoidFuncTy, 0);
        ArrayType *ArrTy = ArrayType::get(VoidFuncPtrTy, 2);
        Constant *Init = ConstantAggregateZero::get(ArrTy);

        GlobalVariable *Table = new GlobalVariable(
            M, ArrTy, false, GlobalValue::ExternalLinkage, Init, "table_0");

        // Create a function that writes to table_0
        Function *Mutator = Function::Create(
            VoidFuncTy, Function::ExternalLinkage, "mutator", M);
        BasicBlock *BB = BasicBlock::Create(Ctx, "entry", Mutator);
        IRBuilder<> Builder(BB);

        Value *Zero = Builder.getInt32(0);
        Value *GEP = Builder.CreateGEP(ArrTy, Table, {Zero, Zero});
        Builder.CreateStore(ConstantPointerNull::get(VoidFuncPtrTy), GEP);
        Builder.CreateRetVoid();

        TableInfo TI = TableInfo::parse(M);
        assert_test(TI.isMutable(), "Table correctly detected as mutable due to store");
        std::cout << "  Mutability reason: " << TI.getMutabilityReason() << "\n";
    }

    // --- TEST 4: Mutability Detection via Uninitialized Global ---
    {
        Module M("test_uninit", Ctx);
        FunctionType *VoidFuncTy = FunctionType::get(Type::getVoidTy(Ctx), false);
        ArrayType *ArrTy = ArrayType::get(PointerType::get(VoidFuncTy, 0), 2);
        new GlobalVariable(M, ArrTy, false, GlobalValue::ExternalLinkage, nullptr, "table_0");

        TableInfo TI = TableInfo::parse(M);
        assert_test(TI.isMutable(), "Uninitialized table detected as mutable");
        std::cout << "  Mutability reason: " << TI.getMutabilityReason() << "\n";
    }

    // --- TEST 5: Mutability Detection via PtrToInt Cast ---
    {
        Module M("test_ptrtoint", Ctx);
        FunctionType *VoidFuncTy = FunctionType::get(Type::getVoidTy(Ctx), false);
        PointerType *VoidFuncPtrTy = PointerType::get(VoidFuncTy, 0);
        ArrayType *ArrTy = ArrayType::get(VoidFuncPtrTy, 2);
        Constant *Init = ConstantAggregateZero::get(ArrTy);
        GlobalVariable *Table = new GlobalVariable(
            M, ArrTy, false, GlobalValue::ExternalLinkage, Init, "table_0");

        Function *F = Function::Create(VoidFuncTy, Function::ExternalLinkage, "caster", M);
        BasicBlock *BB = BasicBlock::Create(Ctx, "entry", F);
        IRBuilder<> Builder(BB);
        Builder.CreatePtrToInt(Table, Builder.getInt32Ty());
        Builder.CreateRetVoid();

        TableInfo TI = TableInfo::parse(M);
        assert_test(TI.isMutable(), "Table detected as mutable due to PtrToInt");
        std::cout << "  Mutability reason: " << TI.getMutabilityReason() << "\n";
    }

    // --- TEST 6: Mutability Detection via Escaping Call Argument ---
    {
        Module M("test_call_arg", Ctx);
        FunctionType *VoidFuncTy = FunctionType::get(Type::getVoidTy(Ctx), false);
        PointerType *VoidFuncPtrTy = PointerType::get(VoidFuncTy, 0);
        ArrayType *ArrTy = ArrayType::get(VoidFuncPtrTy, 2);
        Constant *Init = ConstantAggregateZero::get(ArrTy);
        GlobalVariable *Table = new GlobalVariable(
            M, ArrTy, false, GlobalValue::ExternalLinkage, Init, "table_0");

        FunctionType *CalleeTy = FunctionType::get(
            Type::getVoidTy(Ctx), {Table->getType()}, false);
        Function *ExternalCallee = Function::Create(
            CalleeTy, Function::ExternalLinkage, "foreign_func", M);

        Function *Caller = Function::Create(VoidFuncTy, Function::ExternalLinkage, "caller", M);
        BasicBlock *BB = BasicBlock::Create(Ctx, "entry", Caller);
        IRBuilder<> Builder(BB);
        Builder.CreateCall(CalleeTy, ExternalCallee, {Table});
        Builder.CreateRetVoid();

        TableInfo TI = TableInfo::parse(M);
        assert_test(TI.isMutable(), "Table detected as mutable due to call argument escape");
        std::cout << "  Mutability reason: " << TI.getMutabilityReason() << "\n";
    }

    std::cout << "\nAll TableInfo unit tests passed successfully!\n";
    return 0;
}
