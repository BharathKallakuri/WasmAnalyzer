#include "TypeDomain.h"

#include <llvm/ADT/DenseMap.h>
#include <llvm/ADT/DenseSet.h>
#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>

#include <cassert>
#include <iostream>
#include <unordered_set>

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
    std::cout << "=== Running Type & Index Domain Unit Tests ===\n";

    LLVMContext Ctx;
    auto M = std::make_unique<Module>("test_domain_module", Ctx);
    Type *I32 = Type::getInt32Ty(Ctx);
    Type *I32Ptr = Type::getInt32PtrTy(Ctx);
    Type *FloatTy = Type::getFloatTy(Ctx);

    // Create a dummy function for instructions
    FunctionType *FT = FunctionType::get(I32, {I32, I32Ptr}, false);
    Function *F = Function::Create(FT, Function::ExternalLinkage, "test_func", M.get());
    BasicBlock *BB = BasicBlock::Create(Ctx, "entry", F);
    IRBuilder<> Builder(Ctx);
    Builder.SetInsertPoint(BB);

    AllocaInst *Alloca = Builder.CreateAlloca(I32, nullptr, "stack_slot");
    Value *PtrToIntVal = Builder.CreatePtrToInt(Alloca, I32, "stack_addr");
    Value *ConstIntVal = ConstantInt::get(I32, 42);
    GlobalVariable *GlobalVal = new GlobalVariable(
        *M, I32, false, GlobalValue::InternalLinkage, ConstantInt::get(I32, 100), "global_var");
    Value *NullPtrVal = ConstantPointerNull::get(cast<PointerType>(I32Ptr));

    // 1. Zero Fact tests
    std::cout << "\n--- Test 1: Zero Fact (0 / Lambda) ---\n";
    Fact Zero1 = Fact::getZero();
    Fact Zero2 = Fact::getZero();
    ASSERT_TRUE(Zero1.isZero(), "Zero1 isZero()");
    ASSERT_TRUE(Zero2.isZero(), "Zero2 isZero()");
    ASSERT_EQ(Zero1, Zero2, "Zero1 == Zero2");
    ASSERT_EQ(Zero1.toString(), "Fact(0)", "Zero toString() is 'Fact(0)'");

    // 2. Index Fact tests
    std::cout << "\n--- Test 2: Layer 1 (D_Index) Facts ---\n";
    Fact Idx1 = Fact::createIndex(ConstIntVal, 1);
    Fact Idx2 = Fact::createIndex(ConstIntVal, 1);
    Fact Idx3 = Fact::createIndex(ConstIntVal, 2);
    Fact Idx4 = Fact::createIndex(Alloca, 1);

    ASSERT_TRUE(Idx1.isIndex(), "Idx1 isIndex()");
    ASSERT_EQ(Idx1.getIndex(), 1, "Idx1 slot is 1");
    ASSERT_EQ(Idx1.getValue(), ConstIntVal, "Idx1 value is ConstIntVal");
    ASSERT_EQ(Idx1, Idx2, "Idx1 == Idx2 (same value, same slot)");
    ASSERT_TRUE(Idx1 != Idx3, "Idx1 != Idx3 (different slot)");
    ASSERT_TRUE(Idx1 != Idx4, "Idx1 != Idx4 (different value)");
    ASSERT_TRUE(Idx1 != Zero1, "Idx1 != Zero");

    // 3. Type Fact tests
    std::cout << "\n--- Test 3: Layer 2 (D_TypeKind) Facts ---\n";
    Fact Type1 = Fact::createType(Alloca, TypeKind::PtrStack);
    Fact Type2 = Fact::createType(Alloca, TypeKind::PtrStack);
    Fact Type3 = Fact::createType(Alloca, TypeKind::ScalarInt);

    ASSERT_TRUE(Type1.isTypeKind(), "Type1 isTypeKind()");
    ASSERT_EQ(static_cast<int>(Type1.getTypeKind()), static_cast<int>(TypeKind::PtrStack), "Type1 kind is PtrStack");
    ASSERT_EQ(Type1, Type2, "Type1 == Type2");
    ASSERT_TRUE(Type1 != Type3, "Type1 != Type3 (PtrStack != ScalarInt)");
    ASSERT_TRUE(Type1 != Zero1, "Type1 != Zero");

    // 4. Hashing and Set tests
    std::cout << "\n--- Test 4: Hashing and Set Containers ---\n";
    // std::unordered_set
    std::unordered_set<Fact> FactUnorderedSet;
    FactUnorderedSet.insert(Zero1);
    FactUnorderedSet.insert(Zero2); // duplicate
    FactUnorderedSet.insert(Idx1);
    FactUnorderedSet.insert(Idx2); // duplicate
    FactUnorderedSet.insert(Idx3);
    FactUnorderedSet.insert(Type1);
    ASSERT_EQ(FactUnorderedSet.size(), 4, "unordered_set size after duplicates is 4");
    ASSERT_TRUE(FactUnorderedSet.count(Zero1) == 1, "Zero1 in unordered_set");
    ASSERT_TRUE(FactUnorderedSet.count(Idx1) == 1, "Idx1 in unordered_set");
    ASSERT_TRUE(FactUnorderedSet.count(Idx3) == 1, "Idx3 in unordered_set");
    ASSERT_TRUE(FactUnorderedSet.count(Type1) == 1, "Type1 in unordered_set");

    // std::set (deterministic ordering with operator<)
    FactSet OrderedSet;
    OrderedSet.insert(Zero1);
    OrderedSet.insert(Idx3);
    OrderedSet.insert(Idx1);
    OrderedSet.insert(Type1);
    ASSERT_EQ(OrderedSet.size(), 4, "Ordered set has 4 elements");
    // Verify operator< produces consistent order
    ASSERT_TRUE(Zero1 < Idx1, "Zero < Index fact");
    ASSERT_TRUE(Idx1 < Idx3, "Index slot 1 < Index slot 2");

    // llvm::DenseSet
    llvm::DenseSet<Fact> DenseFacts;
    DenseFacts.insert(Zero1);
    DenseFacts.insert(Idx1);
    DenseFacts.insert(Idx3);
    DenseFacts.insert(Type1);
    ASSERT_EQ(DenseFacts.size(), 4, "DenseSet size is 4");
    ASSERT_TRUE(DenseFacts.count(Zero1), "Zero1 in DenseSet");
    ASSERT_TRUE(DenseFacts.count(Idx1), "Idx1 in DenseSet");

    // llvm::DenseMap
    llvm::DenseMap<Fact, int> DenseMapFacts;
    DenseMapFacts[Zero1] = 100;
    DenseMapFacts[Idx1] = 200;
    DenseMapFacts[Type1] = 300;
    ASSERT_EQ(DenseMapFacts[Zero1], 100, "DenseMap lookup for Zero");
    ASSERT_EQ(DenseMapFacts[Idx1], 200, "DenseMap lookup for Idx1");
    ASSERT_EQ(DenseMapFacts[Type1], 300, "DenseMap lookup for Type1");

    // 5. Fact Query Helpers
    std::cout << "\n--- Test 5: Reaching Fact Extraction Helpers ---\n";
    std::vector<Fact> ReachingFacts = {
        Zero1,
        Fact::createIndex(ConstIntVal, 1),
        Fact::createIndex(ConstIntVal, 2),
        Fact::createIndex(Alloca, 3),
        Fact::createType(ConstIntVal, TypeKind::ScalarInt),
        Fact::createType(Alloca, TypeKind::PtrStack)
    };

    auto ConstIndices = getReachingIndices(ReachingFacts, ConstIntVal);
    ASSERT_EQ(ConstIndices.size(), 2, "ConstIntVal has 2 reaching indices");
    ASSERT_TRUE(ConstIndices.count(1) == 1, "Index 1 is reaching");
    ASSERT_TRUE(ConstIndices.count(2) == 1, "Index 2 is reaching");

    auto AllocaIndices = getReachingIndices(ReachingFacts, Alloca);
    ASSERT_EQ(AllocaIndices.size(), 1, "Alloca has 1 reaching index (3)");
    ASSERT_TRUE(AllocaIndices.count(3) == 1, "Index 3 is reaching for Alloca");

    auto NonExistentIndices = getReachingIndices(ReachingFacts, GlobalVal);
    ASSERT_EQ(NonExistentIndices.size(), 0, "GlobalVal has 0 reaching indices");

    auto AllocaTypes = getReachingTypeKinds(ReachingFacts, Alloca);
    ASSERT_EQ(AllocaTypes.size(), 1, "Alloca has 1 reaching TypeKind");
    ASSERT_TRUE(AllocaTypes.count(TypeKind::PtrStack) == 1, "Alloca type is PtrStack");

    // 6. Type Compatibility Checking
    std::cout << "\n--- Test 6: Type Compatibility (isTypeCompatible) ---\n";
    // Pointer parameter vs various argument types:
    ASSERT_TRUE(!isTypeCompatible(TypeKind::ScalarInt, I32Ptr), "ScalarInt is incompatible with i32* parameter");
    ASSERT_TRUE(isTypeCompatible(TypeKind::PtrStack, I32Ptr), "PtrStack is compatible with i32* parameter");
    ASSERT_TRUE(isTypeCompatible(TypeKind::PtrGlobal, I32Ptr), "PtrGlobal is compatible with i32* parameter");
    ASSERT_TRUE(isTypeCompatible(TypeKind::PtrHeap, I32Ptr), "PtrHeap is compatible with i32* parameter");
    ASSERT_TRUE(isTypeCompatible(TypeKind::NullPtr, I32Ptr), "NullPtr is compatible with i32* parameter");
    ASSERT_TRUE(isTypeCompatible(TypeKind::Unknown, I32Ptr), "Unknown is conservatively compatible with i32* parameter");

    // Integer parameter vs various argument types:
    ASSERT_TRUE(isTypeCompatible(TypeKind::ScalarInt, I32), "ScalarInt is compatible with i32 parameter");
    ASSERT_TRUE(isTypeCompatible(TypeKind::PtrStack, I32), "PtrStack is compatible with i32 parameter (address)");

    // Float parameter vs pointer types:
    ASSERT_TRUE(!isTypeCompatible(TypeKind::PtrStack, FloatTy), "PtrStack is incompatible with float parameter");
    ASSERT_TRUE(!isTypeCompatible(TypeKind::PtrGlobal, FloatTy), "PtrGlobal is incompatible with float parameter");
    ASSERT_TRUE(isTypeCompatible(TypeKind::ScalarInt, FloatTy), "ScalarInt is compatible with float parameter");

    // 7. Static Value Classification
    std::cout << "\n--- Test 7: Static Classification (classifyTypeKind) ---\n";
    ASSERT_EQ(static_cast<int>(classifyTypeKind(Alloca)), static_cast<int>(TypeKind::PtrStack), "Alloca classifies as PtrStack");
    ASSERT_EQ(static_cast<int>(classifyTypeKind(PtrToIntVal)), static_cast<int>(TypeKind::PtrStack), "PtrToInt(Alloca) classifies as PtrStack");
    ASSERT_EQ(static_cast<int>(classifyTypeKind(GlobalVal)), static_cast<int>(TypeKind::PtrGlobal), "GlobalVariable classifies as PtrGlobal");
    ASSERT_EQ(static_cast<int>(classifyTypeKind(NullPtrVal)), static_cast<int>(TypeKind::NullPtr), "ConstantPointerNull classifies as NullPtr");
    ASSERT_EQ(static_cast<int>(classifyTypeKind(ConstIntVal)), static_cast<int>(TypeKind::ScalarInt), "ConstantInt classifies as ScalarInt");
    ASSERT_EQ(static_cast<int>(classifyTypeKind(nullptr)), static_cast<int>(TypeKind::Unknown), "nullptr classifies as Unknown");

    std::cout << "\n============================================================\n";
    std::cout << "    ALL TYPE & INDEX DOMAIN TESTS PASSED SUCCESSFULLY!\n";
    std::cout << "============================================================\n";
    return 0;
}
