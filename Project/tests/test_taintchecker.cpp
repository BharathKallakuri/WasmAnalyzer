#include "CallGraph.h"
#include "ICFG.h"
#include "TableInfo.h"
#include "TaintChecker.h"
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

static void testCWE134FormatStringDetection() {
    std::cout << "[Test 1] CWE-134 Uncontrolled Format String Detection..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_cwe134", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    llvm::Type *I8PtrTy = Builder.getInt8PtrTy();
    llvm::Type *I32Ty = Builder.getInt32Ty();

    // Declarations: fgets, printf
    llvm::FunctionType *FgetsFT = llvm::FunctionType::get(I8PtrTy, {I8PtrTy, I32Ty, I8PtrTy}, false);
    llvm::Function *FgetsFunc = llvm::Function::Create(FgetsFT, llvm::Function::ExternalLinkage, "fgets", Mod);

    llvm::FunctionType *PrintfFT = llvm::FunctionType::get(I32Ty, {I8PtrTy}, true);
    llvm::Function *PrintfFunc = llvm::Function::Create(PrintfFT, llvm::Function::ExternalLinkage, "printf", Mod);

    // 1. Bad function: printf(data) -> VULNERABLE
    llvm::FunctionType *BadFT = llvm::FunctionType::get(Builder.getVoidTy(), false);
    llvm::Function *BadFunc = llvm::Function::Create(BadFT, llvm::Function::ExternalLinkage, "test_bad", Mod);
    llvm::BasicBlock *BadBB = llvm::BasicBlock::Create(Ctx, "entry", BadFunc);
    Builder.SetInsertPoint(BadBB);
    llvm::AllocaInst *BadBuf = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(64), "buf");
    Builder.CreateCall(FgetsFunc, {BadBuf, Builder.getInt32(64), llvm::Constant::getNullValue(I8PtrTy)});
    Builder.CreateCall(PrintfFunc, {BadBuf}); // Flaw: BadBuf as format string
    Builder.CreateRetVoid();

    // 2. Good function: printf("%s\n", data) -> SAFE
    llvm::FunctionType *GoodFT = llvm::FunctionType::get(Builder.getVoidTy(), false);
    llvm::Function *GoodFunc = llvm::Function::Create(GoodFT, llvm::Function::ExternalLinkage, "test_good", Mod);
    llvm::BasicBlock *GoodBB = llvm::BasicBlock::Create(Ctx, "entry", GoodFunc);
    Builder.SetInsertPoint(GoodBB);
    llvm::AllocaInst *GoodBuf = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(64), "buf");
    Builder.CreateCall(FgetsFunc, {GoodBuf, Builder.getInt32(64), llvm::Constant::getNullValue(I8PtrTy)});
    llvm::Value *ConstFmt = Builder.CreateGlobalStringPtr("%s\n", "fmt");
    Builder.CreateCall(PrintfFunc, {ConstFmt, GoodBuf}); // Safe: ConstFmt is constant string
    Builder.CreateRetVoid();

    TableInfo TI = TableInfo::parse(Mod);
    CallGraph CG = CallGraph::buildSignatureFiltered(Mod, TI);
    ICFG G(Mod, CG);
    TaintFlowFunctions TFF(Mod, G);
    TaintSolver Solver(Mod, G, TFF);
    Solver.solve();

    TaintChecker Checker(Mod, Solver, CG);
    std::vector<VulnerabilityFinding> Findings = Checker.checkCWE134();

    assert(Findings.size() == 1);
    assert(Findings[0].cweId == "CWE-134");
    assert(Findings[0].function == BadFunc);
    std::cout << "  -> Passed: Correctly flagged test_bad, spared test_good." << std::endl;
}

static void testCWE369DivideByZeroDetection() {
    std::cout << "[Test 2] CWE-369 Divide by Zero Detection & Branch Sanitizer..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_cwe369", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    llvm::Type *I8PtrTy = Builder.getInt8PtrTy();
    llvm::Type *I32Ty = Builder.getInt32Ty();

    // Declarations: getenv
    llvm::FunctionType *GetenvFT = llvm::FunctionType::get(I8PtrTy, {I8PtrTy}, false);
    llvm::Function *GetenvFunc = llvm::Function::Create(GetenvFT, llvm::Function::ExternalLinkage, "getenv", Mod);

    // 1. Bad function: 100 / tainted_val (unguarded) -> VULNERABLE
    llvm::FunctionType *BadFT = llvm::FunctionType::get(Builder.getVoidTy(), false);
    llvm::Function *BadFunc = llvm::Function::Create(BadFT, llvm::Function::ExternalLinkage, "div_bad", Mod);
    llvm::BasicBlock *BadBB = llvm::BasicBlock::Create(Ctx, "entry", BadFunc);
    Builder.SetInsertPoint(BadBB);
    llvm::CallInst *BadEnv = Builder.CreateCall(GetenvFunc, {llvm::Constant::getNullValue(I8PtrTy)});
    llvm::Value *BadInt = Builder.CreatePtrToInt(BadEnv, I32Ty, "bad_int");
    Builder.CreateSDiv(Builder.getInt32(100), BadInt, "div");
    Builder.CreateRetVoid();

    // 2. Good function: guarded by if (val != 0) -> SAFE
    llvm::FunctionType *GoodFT = llvm::FunctionType::get(Builder.getVoidTy(), false);
    llvm::Function *GoodFunc = llvm::Function::Create(GoodFT, llvm::Function::ExternalLinkage, "div_good", Mod);
    llvm::BasicBlock *EntryBB = llvm::BasicBlock::Create(Ctx, "entry", GoodFunc);
    llvm::BasicBlock *ThenBB = llvm::BasicBlock::Create(Ctx, "then", GoodFunc);
    llvm::BasicBlock *ElseBB = llvm::BasicBlock::Create(Ctx, "else", GoodFunc);
    llvm::BasicBlock *MergeBB = llvm::BasicBlock::Create(Ctx, "merge", GoodFunc);

    Builder.SetInsertPoint(EntryBB);
    llvm::CallInst *GoodEnv = Builder.CreateCall(GetenvFunc, {llvm::Constant::getNullValue(I8PtrTy)});
    llvm::Value *GoodInt = Builder.CreatePtrToInt(GoodEnv, I32Ty, "good_int");
    llvm::Value *Cmp = Builder.CreateICmpNE(GoodInt, Builder.getInt32(0), "cmp_ne_zero");
    Builder.CreateCondBr(Cmp, ThenBB, ElseBB);

    Builder.SetInsertPoint(ThenBB);
    Builder.CreateSDiv(Builder.getInt32(100), GoodInt, "safe_div");
    Builder.CreateBr(MergeBB);

    Builder.SetInsertPoint(ElseBB);
    Builder.CreateBr(MergeBB);

    Builder.SetInsertPoint(MergeBB);
    Builder.CreateRetVoid();

    TableInfo TI = TableInfo::parse(Mod);
    CallGraph CG = CallGraph::buildSignatureFiltered(Mod, TI);
    ICFG G(Mod, CG);
    TaintFlowFunctions TFF(Mod, G);
    TaintSolver Solver(Mod, G, TFF);
    Solver.solve();

    TaintChecker Checker(Mod, Solver, CG);
    std::vector<VulnerabilityFinding> Findings = Checker.checkCWE369();

    assert(Findings.size() == 1);
    assert(Findings[0].cweId == "CWE-369");
    assert(Findings[0].function == BadFunc);
    std::cout << "  -> Passed: Flagged div_bad, recognized dominating guard in div_good." << std::endl;
}

static void testCWE121BufferOverflowDetection() {
    std::cout << "[Test 3] CWE-121 Stack Buffer Overflow Detection..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_cwe121", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    llvm::Type *I8PtrTy = Builder.getInt8PtrTy();
    llvm::Type *I32Ty = Builder.getInt32Ty();

    // Declarations: getenv
    llvm::FunctionType *GetenvFT = llvm::FunctionType::get(I8PtrTy, {I8PtrTy}, false);
    llvm::Function *GetenvFunc = llvm::Function::Create(GetenvFT, llvm::Function::ExternalLinkage, "getenv", Mod);

    // 1. Bad function: buffer[tainted_idx] = 1 (unguarded) -> VULNERABLE
    llvm::FunctionType *BadFT = llvm::FunctionType::get(Builder.getVoidTy(), false);
    llvm::Function *BadFunc = llvm::Function::Create(BadFT, llvm::Function::ExternalLinkage, "buf_bad", Mod);
    llvm::BasicBlock *BadBB = llvm::BasicBlock::Create(Ctx, "entry", BadFunc);
    Builder.SetInsertPoint(BadBB);
    llvm::AllocaInst *BadStack = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(128), "stack");
    llvm::CallInst *BadEnv = Builder.CreateCall(GetenvFunc, {llvm::Constant::getNullValue(I8PtrTy)});
    llvm::Value *BadIdx = Builder.CreatePtrToInt(BadEnv, I32Ty, "bad_idx");
    llvm::Value *BadAddr = Builder.CreatePtrToInt(BadStack, I32Ty, "stack_addr");
    llvm::Value *BadOffset = Builder.CreateAdd(BadAddr, BadIdx, "calcOffset");
    llvm::Value *BadPtr = Builder.CreateIntToPtr(BadOffset, I32Ty->getPointerTo(), "ptr");
    Builder.CreateStore(Builder.getInt32(1), BadPtr);
    Builder.CreateRetVoid();

    // 2. Good function: guarded by if (idx < 10) -> SAFE
    llvm::FunctionType *GoodFT = llvm::FunctionType::get(Builder.getVoidTy(), false);
    llvm::Function *GoodFunc = llvm::Function::Create(GoodFT, llvm::Function::ExternalLinkage, "buf_good", Mod);
    llvm::BasicBlock *EntryBB = llvm::BasicBlock::Create(Ctx, "entry", GoodFunc);
    llvm::BasicBlock *ThenBB = llvm::BasicBlock::Create(Ctx, "then", GoodFunc);
    llvm::BasicBlock *ElseBB = llvm::BasicBlock::Create(Ctx, "else", GoodFunc);
    llvm::BasicBlock *MergeBB = llvm::BasicBlock::Create(Ctx, "merge", GoodFunc);

    Builder.SetInsertPoint(EntryBB);
    llvm::AllocaInst *GoodStack = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(128), "stack");
    llvm::CallInst *GoodEnv = Builder.CreateCall(GetenvFunc, {llvm::Constant::getNullValue(I8PtrTy)});
    llvm::Value *GoodIdx = Builder.CreatePtrToInt(GoodEnv, I32Ty, "good_idx");
    llvm::Value *Cmp = Builder.CreateICmpSLT(GoodIdx, Builder.getInt32(10), "cmp_bound");
    Builder.CreateCondBr(Cmp, ThenBB, ElseBB);

    Builder.SetInsertPoint(ThenBB);
    llvm::Value *GoodAddr = Builder.CreatePtrToInt(GoodStack, I32Ty, "stack_addr");
    llvm::Value *GoodOffset = Builder.CreateAdd(GoodAddr, GoodIdx, "calcOffset");
    llvm::Value *GoodPtr = Builder.CreateIntToPtr(GoodOffset, I32Ty->getPointerTo(), "ptr");
    Builder.CreateStore(Builder.getInt32(1), GoodPtr);
    Builder.CreateBr(MergeBB);

    Builder.SetInsertPoint(ElseBB);
    Builder.CreateBr(MergeBB);

    Builder.SetInsertPoint(MergeBB);
    Builder.CreateRetVoid();

    TableInfo TI = TableInfo::parse(Mod);
    CallGraph CG = CallGraph::buildSignatureFiltered(Mod, TI);
    ICFG G(Mod, CG);
    TaintFlowFunctions TFF(Mod, G);
    TaintSolver Solver(Mod, G, TFF);
    Solver.solve();

    TaintChecker Checker(Mod, Solver, CG);
    std::vector<VulnerabilityFinding> Findings = Checker.checkCWE121();

    assert(Findings.size() == 1);
    assert(Findings[0].cweId == "CWE-121");
    assert(Findings[0].function == BadFunc);
    std::cout << "  -> Passed: Flagged buf_bad, recognized bound check in buf_good." << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "     TEST SUITE: TaintChecker (T21)     " << std::endl;
    std::cout << "========================================" << std::endl;

    testCWE134FormatStringDetection();
    testCWE369DivideByZeroDetection();
    testCWE121BufferOverflowDetection();

    std::cout << "All TaintChecker tests passed successfully!" << std::endl;
    return 0;
}
