#include "TaintDomain.h"

#include <llvm/ADT/DenseMap.h>
#include <llvm/ADT/DenseSet.h>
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
#include <set>

using namespace wasm_analysis;

static void testFactBasics() {
    std::cout << "[Test 1] TaintFact Basics & Factories..." << std::endl;

    // Zero fact
    TaintFact Zero = TaintFact::getZero();
    assert(Zero.isZero());
    assert(!Zero.isRegister());
    assert(!Zero.isStackSlot());
    assert(Zero.getSource() == TaintSourceKind::None);
    assert(Zero.getValue() == nullptr);

    // Dummy value pointer
    uintptr_t DummyAddr = 0x1234;
    const auto *DummyVal = reinterpret_cast<const llvm::Value *>(DummyAddr);

    // Register fact
    TaintFact RegFact = TaintFact::createRegister(DummyVal, TaintSourceKind::Stdin,
                                                  nullptr, TaintDataKind::Buffer);
    assert(!RegFact.isZero());
    assert(RegFact.isRegister());
    assert(!RegFact.isStackSlot());
    assert(RegFact.getValue() == DummyVal);
    assert(RegFact.getSource() == TaintSourceKind::Stdin);
    assert(RegFact.getDataKind() == TaintDataKind::Buffer);

    // StackSlot fact
    TaintFact SlotFact = TaintFact::createStackSlot(DummyVal, -4, TaintSourceKind::Stdin,
                                                    nullptr, TaintDataKind::Scalar);
    assert(!SlotFact.isZero());
    assert(!SlotFact.isRegister());
    assert(SlotFact.isStackSlot());
    assert(SlotFact.getValue() == DummyVal);
    assert(SlotFact.getStackOffset() == -4);
    assert(SlotFact.getSource() == TaintSourceKind::Stdin);
    assert(SlotFact.getDataKind() == TaintDataKind::Scalar);

    // Bounding verification
    TaintFact ClampedMin = TaintFact::createStackSlot(DummyVal, -999999, TaintSourceKind::Stdin);
    assert(ClampedMin.getStackOffset() == -65536);
    TaintFact ClampedMax = TaintFact::createStackSlot(DummyVal, 999999, TaintSourceKind::Stdin);
    assert(ClampedMax.getStackOffset() == 65536);

    std::cout << "  -> Passed." << std::endl;
}

static void testFactEqualityAndOrdering() {
    std::cout << "[Test 2] Equality & Relational Ordering..." << std::endl;

    const auto *V1 = reinterpret_cast<const llvm::Value *>(0x1000);
    const auto *V2 = reinterpret_cast<const llvm::Value *>(0x2000);

    TaintFact F1 = TaintFact::createRegister(V1, TaintSourceKind::Stdin, nullptr, TaintDataKind::Buffer);
    TaintFact F1_copy = TaintFact::createRegister(V1, TaintSourceKind::Stdin, nullptr, TaintDataKind::Buffer);
    TaintFact F2 = TaintFact::createRegister(V2, TaintSourceKind::Stdin, nullptr, TaintDataKind::Buffer);
    TaintFact F3 = TaintFact::createRegister(V1, TaintSourceKind::Argv, nullptr, TaintDataKind::Buffer);

    assert(F1 == F1_copy);
    assert(F1 != F2);
    assert(F1 != F3);

    // std::set duplicate suppression
    std::set<TaintFact> Set;
    Set.insert(F1);
    Set.insert(F1_copy);
    Set.insert(F2);
    Set.insert(F3);
    assert(Set.size() == 3);

    std::cout << "  -> Passed." << std::endl;
}

static void testDenseMapInfo() {
    std::cout << "[Test 3] LLVM DenseSet & DenseMap..." << std::endl;

    llvm::DenseSet<TaintFact> FactSet;
    const auto *V1 = reinterpret_cast<const llvm::Value *>(0x100);
    const auto *V2 = reinterpret_cast<const llvm::Value *>(0x200);

    TaintFact Zero = TaintFact::getZero();
    TaintFact F1 = TaintFact::createRegister(V1, TaintSourceKind::Stdin, nullptr, TaintDataKind::Buffer);
    TaintFact F2 = TaintFact::createStackSlot(V2, -8, TaintSourceKind::File, nullptr, TaintDataKind::Scalar);

    FactSet.insert(Zero);
    FactSet.insert(F1);
    FactSet.insert(F2);
    assert(FactSet.size() == 3);
    assert(FactSet.count(Zero) == 1);
    assert(FactSet.count(F1) == 1);
    assert(FactSet.count(F2) == 1);

    // Test DenseMap
    llvm::DenseMap<TaintFact, int> Map;
    Map[F1] = 42;
    Map[F2] = 84;
    assert(Map[F1] == 42);
    assert(Map[F2] == 84);

    std::cout << "  -> Passed." << std::endl;
}

static void testInstructionClassification() {
    std::cout << "[Test 4] Instruction Classification (Sources, Sinks, Conversions)..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_mod", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    llvm::Type *VoidTy = Builder.getVoidTy();
    llvm::Type *I32Ty = Builder.getInt32Ty();
    llvm::Type *I8PtrTy = Builder.getInt8PtrTy();

    // Declare external functions
    llvm::FunctionCallee FgetsCallee = Mod.getOrInsertFunction(
        "fgets", llvm::FunctionType::get(I8PtrTy, {I8PtrTy, I32Ty, I8PtrTy}, false));
    llvm::FunctionCallee PrintfCallee = Mod.getOrInsertFunction(
        "printf", llvm::FunctionType::get(I32Ty, {I8PtrTy}, true));
    llvm::FunctionCallee AtoiCallee = Mod.getOrInsertFunction(
        "atoi", llvm::FunctionType::get(I32Ty, {I8PtrTy}, false));

    // Create a test function
    llvm::FunctionType *FT = llvm::FunctionType::get(VoidTy, {I32Ty, I32Ty}, false);
    llvm::Function *F = llvm::Function::Create(FT, llvm::Function::ExternalLinkage, "test_func", Mod);
    llvm::BasicBlock *BB = llvm::BasicBlock::Create(Ctx, "entry", F);
    Builder.SetInsertPoint(BB);

    llvm::Value *Buf = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(64), "buf");
    llvm::Value *DummyFile = Builder.CreateIntToPtr(Builder.getInt32(1), I8PtrTy);

    // 1. Test source: fgets
    llvm::CallInst *FgetsCall = Builder.CreateCall(FgetsCallee, {Buf, Builder.getInt32(64), DummyFile});
    TaintSourceKind SrcKind;
    TaintDataKind DataKind;
    assert(isTaintSource(FgetsCall, SrcKind, DataKind));
    assert(SrcKind == TaintSourceKind::Stdin);
    assert(DataKind == TaintDataKind::Buffer);

    // 2. Test conversion: atoi
    llvm::CallInst *AtoiCall = Builder.CreateCall(AtoiCallee, {Buf});
    assert(isTaintConversion(AtoiCall));

    // 3. Test sink: printf (CWE-134)
    llvm::CallInst *PrintfCall = Builder.CreateCall(PrintfCallee, {Buf});
    SinkKind SK;
    const llvm::Value *SensitiveOp = nullptr;
    assert(isSinkInstruction(PrintfCall, SK, SensitiveOp));
    assert(SK == SinkKind::FormatString);
    assert(SensitiveOp == Buf);

    // 4. Test sink: sdiv (CWE-369)
    llvm::Value *Divisor = F->getArg(1);
    llvm::Value *SDivInst = Builder.CreateSDiv(F->getArg(0), Divisor);
    assert(isSinkInstruction(llvm::cast<llvm::Instruction>(SDivInst), SK, SensitiveOp));
    assert(SK == SinkKind::Divisor);
    assert(SensitiveOp == Divisor);

    // 5. Test sink: store to pointer (CWE-121)
    llvm::Value *PtrCast = Builder.CreateIntToPtr(Builder.getInt32(0x1000), Builder.getInt32Ty()->getPointerTo());
    llvm::StoreInst *StoreInst = Builder.CreateStore(Builder.getInt32(1), PtrCast);
    assert(isSinkInstruction(StoreInst, SK, SensitiveOp));
    assert(SK == SinkKind::StackStore);
    assert(SensitiveOp == PtrCast);

    // 6. Test Tier 1 sources & output args: read, recv, fscanf, rand
    llvm::FunctionCallee ReadCallee = Mod.getOrInsertFunction(
        "read", llvm::FunctionType::get(I32Ty, {I32Ty, I8PtrTy, I32Ty}, false));
    llvm::CallInst *ReadCall = Builder.CreateCall(ReadCallee, {Builder.getInt32(0), Buf, Builder.getInt32(64)});
    assert(isTaintSource(ReadCall, SrcKind, DataKind));
    assert(SrcKind == TaintSourceKind::Stdin);
    std::vector<unsigned> OutArgs;
    getTaintSourceOutputArgs(ReadCall, OutArgs);
    assert(OutArgs.size() == 1 && OutArgs[0] == 1);

    llvm::FunctionCallee FscanfCallee = Mod.getOrInsertFunction(
        "fscanf", llvm::FunctionType::get(I32Ty, {I8PtrTy, I8PtrTy}, true));
    llvm::CallInst *FscanfCall = Builder.CreateCall(FscanfCallee, {DummyFile, Buf, Buf});
    assert(isTaintSource(FscanfCall, SrcKind, DataKind));
    getTaintSourceOutputArgs(FscanfCall, OutArgs);
    assert(OutArgs.size() == 1 && OutArgs[0] == 2);

    llvm::FunctionCallee RandCallee = Mod.getOrInsertFunction(
        "rand", llvm::FunctionType::get(I32Ty, false));
    llvm::CallInst *RandCall = Builder.CreateCall(RandCallee, {});
    assert(isTaintSource(RandCall, SrcKind, DataKind));
    assert(SrcKind == TaintSourceKind::Random);

    // 7. Test Tier 1 sinks: system, fopen, fdiv, add, sub, load
    llvm::FunctionCallee SystemCallee = Mod.getOrInsertFunction(
        "system", llvm::FunctionType::get(I32Ty, {I8PtrTy}, false));
    llvm::CallInst *SysCall = Builder.CreateCall(SystemCallee, {Buf});
    assert(isSinkInstruction(SysCall, SK, SensitiveOp));
    assert(SK == SinkKind::CommandInjection);
    assert(SensitiveOp == Buf);

    llvm::FunctionCallee FopenCallee = Mod.getOrInsertFunction(
        "fopen", llvm::FunctionType::get(I8PtrTy, {I8PtrTy, I8PtrTy}, false));
    llvm::CallInst *FopenCall = Builder.CreateCall(FopenCallee, {Buf, Buf});
    assert(isSinkInstruction(FopenCall, SK, SensitiveOp));
    assert(SK == SinkKind::PathTraversal);

    llvm::Value *FltDivisor = Builder.CreateSIToFP(F->getArg(1), Builder.getFloatTy(), "flt_div");
    llvm::Value *FDivInst = Builder.CreateFDiv(
        llvm::ConstantFP::get(Builder.getFloatTy(), 10.0),
        FltDivisor);
    assert(isSinkInstruction(llvm::cast<llvm::Instruction>(FDivInst), SK, SensitiveOp));
    assert(SK == SinkKind::Divisor);
    assert(SensitiveOp == FltDivisor);

    llvm::Value *AddInst = Builder.CreateAdd(F->getArg(0), Builder.getInt32(1));
    assert(isSinkInstruction(llvm::cast<llvm::Instruction>(AddInst), SK, SensitiveOp));
    assert(SK == SinkKind::IntegerOverflow);

    llvm::Value *SubInst = Builder.CreateSub(F->getArg(0), Builder.getInt32(1));
    assert(isSinkInstruction(llvm::cast<llvm::Instruction>(SubInst), SK, SensitiveOp));
    assert(SK == SinkKind::IntegerUnderflow);

    llvm::LoadInst *LoadInst = Builder.CreateLoad(I32Ty, PtrCast);
    assert(isSinkInstruction(LoadInst, SK, SensitiveOp));
    assert(SK == SinkKind::BufferRead);

    Builder.CreateRetVoid();

    std::cout << "  -> Passed." << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "     TEST SUITE: TaintDomain (Task 18)  " << std::endl;
    std::cout << "========================================" << std::endl;

    testFactBasics();
    testFactEqualityAndOrdering();
    testDenseMapInfo();
    testInstructionClassification();

    std::cout << "All TaintDomain tests passed successfully!" << std::endl;
    return 0;
}
