#include "WasmSig.h"

#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Type.h>
#include <llvm/Support/raw_ostream.h>

#include <cassert>
#include <iostream>
#include <map>
#include <set>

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
    DataLayout DL("e-m:e-p:32:32-i64:64-n32:64-S128"); // wasm32 datalayout

    // 1. Primitive Scalar Normalization
    assert_test(normalizeType(Type::getInt1Ty(Ctx), DL) == WasmValKind::I32,
                "i1 normalizes to I32");
    assert_test(normalizeType(Type::getInt8Ty(Ctx), DL) == WasmValKind::I32,
                "i8 normalizes to I32");
    assert_test(normalizeType(Type::getInt16Ty(Ctx), DL) == WasmValKind::I32,
                "i16 normalizes to I32");
    assert_test(normalizeType(Type::getInt32Ty(Ctx), DL) == WasmValKind::I32,
                "i32 normalizes to I32");
    assert_test(normalizeType(Type::getInt64Ty(Ctx), DL) == WasmValKind::I64,
                "i64 normalizes to I64");
    assert_test(normalizeType(Type::getFloatTy(Ctx), DL) == WasmValKind::F32,
                "float normalizes to F32");
    assert_test(normalizeType(Type::getDoubleTy(Ctx), DL) == WasmValKind::F64,
                "double normalizes to F64");
    assert_test(normalizeType(Type::getVoidTy(Ctx), DL) == WasmValKind::Void,
                "void normalizes to Void");

    // 2. Pointer Normalization in Wasm32
    Type *I8Ptr = Type::getInt8PtrTy(Ctx);
    Type *I32Ptr = Type::getInt32PtrTy(Ctx);
    StructType *OpaqueStruct = StructType::create(Ctx, "MyStruct");
    Type *StructPtr = PointerType::get(OpaqueStruct, 0);

    assert_test(normalizeType(I8Ptr, DL) == WasmValKind::I32,
                "i8* normalizes to I32");
    assert_test(normalizeType(I32Ptr, DL) == WasmValKind::I32,
                "i32* normalizes to I32");
    assert_test(normalizeType(StructPtr, DL) == WasmValKind::I32,
                "struct MyStruct* normalizes to I32");

    // 3. Structural Equivalence Across Type Recovery
    // Call site: i32 (i32, i32)
    FunctionType *CallSiteFT = FunctionType::get(
        Type::getInt32Ty(Ctx),
        {Type::getInt32Ty(Ctx), Type::getInt32Ty(Ctx)}, false);

    // Target with type recovery: i32 (i8*, i32*)
    FunctionType *RecoveredFT = FunctionType::get(
        Type::getInt32Ty(Ctx),
        {I8Ptr, I32Ptr}, false);

    WasmSig SigCall = WasmSig::fromFunctionType(CallSiteFT, DL);
    WasmSig SigTarget = WasmSig::fromFunctionType(RecoveredFT, DL);

    assert_test(SigCall == SigTarget,
                "i32(i32, i32) matches recovered i32(i8*, i32*)");
    assert_test(SigCall.matches(SigTarget),
                "SigCall.matches(SigTarget) returns true");

    // 4. Arity Mismatch Check (Soundness)
    FunctionType *ArityMismatchFT = FunctionType::get(
        Type::getInt32Ty(Ctx),
        {Type::getInt32Ty(Ctx)}, false); // 1 param instead of 2

    WasmSig SigArityMismatch = WasmSig::fromFunctionType(ArityMismatchFT, DL);
    assert_test(SigCall != SigArityMismatch,
                "Arity mismatch: 2 params does NOT match 1 param");

    // 5. Return Status Mismatch Check (Soundness)
    FunctionType *VoidRetFT = FunctionType::get(
        Type::getVoidTy(Ctx),
        {Type::getInt32Ty(Ctx), Type::getInt32Ty(Ctx)}, false);

    WasmSig SigVoidRet = WasmSig::fromFunctionType(VoidRetFT, DL);
    assert_test(SigCall != SigVoidRet,
                "Return mismatch: i32 return does NOT match void return");

    // 6. String Representation
    assert_test(SigCall.toString() == "(I32, I32) -> I32",
                "toString() produces '(I32, I32) -> I32'");
    WasmSig EmptyVoidSig({}, WasmValKind::Void);
    assert_test(EmptyVoidSig.toString() == "() -> Void",
                "toString() produces '() -> Void'");

    // 7. Usability in std::map and std::set (operator<)
    std::map<WasmSig, int> SigMap;
    SigMap[SigCall] = 1;
    SigMap[SigArityMismatch] = 2;
    SigMap[SigVoidRet] = 3;

    assert_test(SigMap.size() == 3, "std::map correctly stores 3 distinct signatures");
    assert_test(SigMap[SigTarget] == 1,
                "SigTarget looks up the exact entry inserted for SigCall");

    // 8. Robustness: isValid() and Unknown Kind Handling
    assert_test(SigCall.isValid(), "SigCall is valid");
    WasmSig SigWithUnknown({WasmValKind::I32, WasmValKind::Unknown}, WasmValKind::I32);
    assert_test(!SigWithUnknown.isValid(), "SigWithUnknown is not valid");
    assert_test(!SigWithUnknown.matches(SigWithUnknown),
                "Two identical invalid signatures with Unknown MUST NOT match");
    assert_test(!SigCall.matches(SigWithUnknown),
                "Valid signature does not match signature with Unknown");

    std::cout << "\nAll WasmSig unit tests passed successfully!\n";
    return 0;
}
