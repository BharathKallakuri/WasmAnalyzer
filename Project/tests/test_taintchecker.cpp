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

static TaintChecker runPipeline(llvm::Module &Mod, std::unique_ptr<TableInfo> &TIOut,
                                std::unique_ptr<CallGraph> &CGOut, std::unique_ptr<ICFG> &ICFGOut,
                                std::unique_ptr<TaintFlowFunctions> &TFFOut,
                                std::unique_ptr<TaintSolver> &SolverOut) {
    TIOut = std::make_unique<TableInfo>(TableInfo::parse(Mod));
    CGOut = std::make_unique<CallGraph>(CallGraph::buildSignatureFiltered(Mod, *TIOut));
    ICFGOut = std::make_unique<ICFG>(Mod, *CGOut);
    TFFOut = std::make_unique<TaintFlowFunctions>(Mod, *ICFGOut);
    SolverOut = std::make_unique<TaintSolver>(Mod, *ICFGOut, *TFFOut);
    SolverOut->solve();
    return TaintChecker(Mod, *SolverOut, *CGOut);
}

static void testCWE78AndCWE23() {
    std::cout << "[Test 4] CWE-78 Command Injection & CWE-23 Path Traversal..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_cwe78_23", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    llvm::Type *I8PtrTy = Builder.getInt8PtrTy();
    llvm::Type *I32Ty = Builder.getInt32Ty();
    llvm::Function *RecvFunc = llvm::Function::Create(
        llvm::FunctionType::get(I32Ty, {I32Ty, I8PtrTy, I32Ty, I32Ty}, false),
        llvm::Function::ExternalLinkage, "recv", Mod);
    llvm::Function *SystemFunc = llvm::Function::Create(
        llvm::FunctionType::get(I32Ty, {I8PtrTy}, false),
        llvm::Function::ExternalLinkage, "system", Mod);
    llvm::Function *FopenFunc = llvm::Function::Create(
        llvm::FunctionType::get(I8PtrTy, {I8PtrTy, I8PtrTy}, false),
        llvm::Function::ExternalLinkage, "fopen", Mod);

    llvm::Function *BadFunc = llvm::Function::Create(
        llvm::FunctionType::get(Builder.getVoidTy(), false),
        llvm::Function::ExternalLinkage, "cmd_path_bad", Mod);
    Builder.SetInsertPoint(llvm::BasicBlock::Create(Ctx, "entry", BadFunc));
    llvm::AllocaInst *Buf = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(64), "buf");
    Builder.CreateCall(RecvFunc, {Builder.getInt32(4), Buf, Builder.getInt32(64), Builder.getInt32(0)});
    Builder.CreateCall(SystemFunc, {Buf});
    Builder.CreateCall(FopenFunc, {Buf, Builder.CreateGlobalStringPtr("r", "mode")});
    Builder.CreateRetVoid();

    llvm::Function *GoodFunc = llvm::Function::Create(
        llvm::FunctionType::get(Builder.getVoidTy(), false),
        llvm::Function::ExternalLinkage, "cmd_path_good", Mod);
    Builder.SetInsertPoint(llvm::BasicBlock::Create(Ctx, "entry", GoodFunc));
    Builder.CreateCall(SystemFunc, {Builder.CreateGlobalStringPtr("ls", "safe_cmd")});
    Builder.CreateCall(FopenFunc, {Builder.CreateGlobalStringPtr("safe.txt", "safe_path"),
                                   Builder.CreateGlobalStringPtr("r", "mode2")});
    Builder.CreateRetVoid();

    std::unique_ptr<TableInfo> TI;
    std::unique_ptr<CallGraph> CG;
    std::unique_ptr<ICFG> G;
    std::unique_ptr<TaintFlowFunctions> TFF;
    std::unique_ptr<TaintSolver> Solver;
    TaintChecker Checker = runPipeline(Mod, TI, CG, G, TFF, Solver);

    auto V78 = Checker.checkCWE78();
    assert(V78.size() == 1 && V78[0].cweId == "CWE-78" && V78[0].function == BadFunc);

    auto V23 = Checker.checkCWE23();
    assert(V23.size() == 1 && V23[0].cweId == "CWE-23" && V23[0].function == BadFunc);
    std::cout << "  -> Passed." << std::endl;
}

static void testCWE190AndCWE191() {
    std::cout << "[Test 5] CWE-190 Integer Overflow & CWE-191 Integer Underflow..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_cwe190_191", Ctx);
    llvm::IRBuilder<> Builder(Ctx);
    llvm::Type *I32Ty = Builder.getInt32Ty();

    llvm::Function *RandFunc = llvm::Function::Create(
        llvm::FunctionType::get(I32Ty, false), llvm::Function::ExternalLinkage, "rand", Mod);

    // Bad overflow & underflow
    llvm::Function *BadFunc = llvm::Function::Create(
        llvm::FunctionType::get(Builder.getVoidTy(), false),
        llvm::Function::ExternalLinkage, "int_bad", Mod);
    Builder.SetInsertPoint(llvm::BasicBlock::Create(Ctx, "entry", BadFunc));
    llvm::Value *BadVal = Builder.CreateCall(RandFunc, {}, "t_rand");
    Builder.CreateAdd(BadVal, Builder.getInt32(1), "ovf");
    Builder.CreateSub(BadVal, Builder.getInt32(1), "udf");
    Builder.CreateRetVoid();

    // Good guarded overflow & underflow
    llvm::Function *GoodFunc = llvm::Function::Create(
        llvm::FunctionType::get(Builder.getVoidTy(), false),
        llvm::Function::ExternalLinkage, "int_good", Mod);
    llvm::BasicBlock *EntryBB = llvm::BasicBlock::Create(Ctx, "entry", GoodFunc);
    llvm::BasicBlock *SafeAddBB = llvm::BasicBlock::Create(Ctx, "safe_add", GoodFunc);
    llvm::BasicBlock *SafeSubBB = llvm::BasicBlock::Create(Ctx, "safe_sub", GoodFunc);
    llvm::BasicBlock *DoneBB = llvm::BasicBlock::Create(Ctx, "done", GoodFunc);

    Builder.SetInsertPoint(EntryBB);
    llvm::Value *GoodVal = Builder.CreateCall(RandFunc, {}, "t_rand_g");
    llvm::Value *UpperCmp = Builder.CreateICmpSLT(GoodVal, Builder.getInt32(INT32_MAX));
    Builder.CreateCondBr(UpperCmp, SafeAddBB, DoneBB);

    Builder.SetInsertPoint(SafeAddBB);
    Builder.CreateAdd(GoodVal, Builder.getInt32(1), "safe_inc");
    llvm::Value *LowerCmp = Builder.CreateICmpSGT(GoodVal, Builder.getInt32(INT32_MIN));
    Builder.CreateCondBr(LowerCmp, SafeSubBB, DoneBB);

    Builder.SetInsertPoint(SafeSubBB);
    Builder.CreateSub(GoodVal, Builder.getInt32(1), "safe_dec");
    Builder.CreateBr(DoneBB);

    Builder.SetInsertPoint(DoneBB);
    Builder.CreateRetVoid();

    std::unique_ptr<TableInfo> TI;
    std::unique_ptr<CallGraph> CG;
    std::unique_ptr<ICFG> G;
    std::unique_ptr<TaintFlowFunctions> TFF;
    std::unique_ptr<TaintSolver> Solver;
    TaintChecker Checker = runPipeline(Mod, TI, CG, G, TFF, Solver);

    auto V190 = Checker.checkCWE190();
    assert(V190.size() == 1 && V190[0].cweId == "CWE-190" && V190[0].function == BadFunc);

    auto V191 = Checker.checkCWE191();
    assert(V191.size() == 1 && V191[0].cweId == "CWE-191" && V191[0].function == BadFunc);
    std::cout << "  -> Passed." << std::endl;
}

static void testCWE194_195_197() {
    std::cout << "[Test 6] CWE-194 / CWE-195 / CWE-197 Numeric & Sign Conversion..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_cwe194_195_197", Ctx);
    llvm::IRBuilder<> Builder(Ctx);
    llvm::Type *I8PtrTy = Builder.getInt8PtrTy();
    llvm::Type *I32Ty = Builder.getInt32Ty();
    llvm::Type *I64Ty = Builder.getInt64Ty();

    llvm::Function *RandFunc = llvm::Function::Create(
        llvm::FunctionType::get(I32Ty, false), llvm::Function::ExternalLinkage, "rand", Mod);
    llvm::Function *MallocFunc = llvm::Function::Create(
        llvm::FunctionType::get(I8PtrTy, {I64Ty}, false), llvm::Function::ExternalLinkage, "malloc", Mod);
    llvm::Function *MemcpyFunc = llvm::Function::Create(
        llvm::FunctionType::get(I8PtrTy, {I8PtrTy, I8PtrTy, I32Ty}, false),
        llvm::Function::ExternalLinkage, "memcpy", Mod);

    // Bad: sext->malloc (CWE-194), direct signed->memcpy with only < 100 (CWE-195), trunc (CWE-197)
    llvm::Function *BadFunc = llvm::Function::Create(
        llvm::FunctionType::get(Builder.getVoidTy(), false),
        llvm::Function::ExternalLinkage, "conv_bad", Mod);
    llvm::BasicBlock *BadEntry = llvm::BasicBlock::Create(Ctx, "entry", BadFunc);
    llvm::BasicBlock *BadUpper = llvm::BasicBlock::Create(Ctx, "upper_only", BadFunc);
    llvm::BasicBlock *BadExit = llvm::BasicBlock::Create(Ctx, "exit", BadFunc);
    Builder.SetInsertPoint(BadEntry);
    llvm::Value *Raw = Builder.CreateCall(RandFunc, {}, "raw");
    llvm::Value *Ext = Builder.CreateSExt(Raw, I64Ty, "ext");
    Builder.CreateCall(MallocFunc, {Ext});
    Builder.CreateTrunc(Ext, Builder.getInt16Ty(), "tr");
    llvm::Value *OnlyUpper = Builder.CreateICmpSLT(Raw, Builder.getInt32(100));
    Builder.CreateCondBr(OnlyUpper, BadUpper, BadExit);
    Builder.SetInsertPoint(BadUpper);
    llvm::AllocaInst *Dst = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(100));
    llvm::AllocaInst *Src = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(100));
    Builder.CreateCall(MemcpyFunc, {Dst, Src, Raw});
    Builder.CreateBr(BadExit);
    Builder.SetInsertPoint(BadExit);
    Builder.CreateRetVoid();

    // Good: guarded >= 0 && < 100
    llvm::Function *GoodFunc = llvm::Function::Create(
        llvm::FunctionType::get(Builder.getVoidTy(), false),
        llvm::Function::ExternalLinkage, "conv_good", Mod);
    llvm::BasicBlock *GEntry = llvm::BasicBlock::Create(Ctx, "entry", GoodFunc);
    llvm::BasicBlock *GNonNeg = llvm::BasicBlock::Create(Ctx, "nonneg", GoodFunc);
    llvm::BasicBlock *GBounded = llvm::BasicBlock::Create(Ctx, "bounded", GoodFunc);
    llvm::BasicBlock *GExit = llvm::BasicBlock::Create(Ctx, "exit", GoodFunc);
    Builder.SetInsertPoint(GEntry);
    llvm::Value *GRaw = Builder.CreateCall(RandFunc, {}, "graw");
    Builder.CreateCondBr(Builder.CreateICmpSGE(GRaw, Builder.getInt32(0)), GNonNeg, GExit);
    Builder.SetInsertPoint(GNonNeg);
    Builder.CreateCondBr(Builder.CreateICmpSLT(GRaw, Builder.getInt32(100)), GBounded, GExit);
    Builder.SetInsertPoint(GBounded);
    llvm::Value *GExt = Builder.CreateSExt(GRaw, I64Ty, "gext");
    Builder.CreateCall(MallocFunc, {GExt});
    Builder.CreateTrunc(GExt, Builder.getInt16Ty(), "gtr");
    llvm::AllocaInst *GDst = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(100));
    llvm::AllocaInst *GSrc = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(100));
    Builder.CreateCall(MemcpyFunc, {GDst, GSrc, GRaw});
    Builder.CreateBr(GExit);
    Builder.SetInsertPoint(GExit);
    Builder.CreateRetVoid();

    std::unique_ptr<TableInfo> TI;
    std::unique_ptr<CallGraph> CG;
    std::unique_ptr<ICFG> G;
    std::unique_ptr<TaintFlowFunctions> TFF;
    std::unique_ptr<TaintSolver> Solver;
    TaintChecker Checker = runPipeline(Mod, TI, CG, G, TFF, Solver);

    auto V194 = Checker.checkCWE194();
    assert(V194.size() == 1 && V194[0].cweId == "CWE-194" && V194[0].function == BadFunc);

    auto V195 = Checker.checkCWE195();
    assert(V195.size() == 1 && V195[0].cweId == "CWE-195" && V195[0].function == BadFunc);

    auto V197 = Checker.checkCWE197();
    assert(V197.size() == 1 && V197[0].cweId == "CWE-197" && V197[0].function == BadFunc);
    std::cout << "  -> Passed." << std::endl;
}

static void testCWE124_126_127_And_CWE606() {
    std::cout << "[Test 7] CWE-124 / CWE-126 / CWE-127 Memory Bounds & CWE-606 Loop Condition..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_cwe124_126_127_606", Ctx);
    llvm::IRBuilder<> Builder(Ctx);
    llvm::Type *I32Ty = Builder.getInt32Ty();

    llvm::Function *RandFunc = llvm::Function::Create(
        llvm::FunctionType::get(I32Ty, false), llvm::Function::ExternalLinkage, "rand", Mod);

    // Bad: over-read load (CWE-126), underwrite store with only < 10 (CWE-124), under-read load with only < 10 (CWE-127), and unguarded loop (CWE-606)
    llvm::Function *BadFunc = llvm::Function::Create(
        llvm::FunctionType::get(Builder.getVoidTy(), false),
        llvm::Function::ExternalLinkage, "mem_loop_bad", Mod);
    llvm::BasicBlock *Entry = llvm::BasicBlock::Create(Ctx, "entry", BadFunc);
    llvm::BasicBlock *UpperOnly = llvm::BasicBlock::Create(Ctx, "upper_only", BadFunc);
    llvm::BasicBlock *LoopHdr = llvm::BasicBlock::Create(Ctx, "loop_hdr", BadFunc);
    llvm::BasicBlock *LoopBody = llvm::BasicBlock::Create(Ctx, "loop_body", BadFunc);
    llvm::BasicBlock *Exit = llvm::BasicBlock::Create(Ctx, "exit", BadFunc);

    Builder.SetInsertPoint(Entry);
    llvm::AllocaInst *Arr = Builder.CreateAlloca(I32Ty, Builder.getInt32(10), "arr");
    llvm::Value *Idx = Builder.CreateCall(RandFunc, {}, "idx");
    llvm::Value *OverGEP = Builder.CreateGEP(I32Ty, Arr, Idx, "over_gep");
    Builder.CreateLoad(I32Ty, OverGEP, "over_read"); // CWE-126
    Builder.CreateCondBr(Builder.CreateICmpSLT(Idx, Builder.getInt32(10)), UpperOnly, LoopHdr);

    Builder.SetInsertPoint(UpperOnly);
    llvm::Value *UnderGEP = Builder.CreateGEP(I32Ty, Arr, Idx, "under_gep");
    Builder.CreateStore(Builder.getInt32(1), UnderGEP); // CWE-124
    Builder.CreateLoad(I32Ty, UnderGEP, "under_read"); // CWE-127
    Builder.CreateBr(LoopHdr);

    Builder.SetInsertPoint(LoopHdr);
    llvm::PHINode *IV = Builder.CreatePHI(I32Ty, 2, "i");
    IV->addIncoming(Builder.getInt32(0), Entry);
    IV->addIncoming(Builder.getInt32(0), UpperOnly);
    llvm::Value *LoopCond = Builder.CreateICmpSLT(IV, Idx, "loop_cmp");
    Builder.CreateCondBr(LoopCond, LoopBody, Exit); // CWE-606

    Builder.SetInsertPoint(LoopBody);
    llvm::Value *NextIV = Builder.CreateAdd(IV, Builder.getInt32(1), "next_i");
    IV->addIncoming(NextIV, LoopBody);
    Builder.CreateBr(LoopHdr);

    Builder.SetInsertPoint(Exit);
    Builder.CreateRetVoid();

    // Good: guarded >= 0 && < 10 before load/store/loop
    llvm::Function *GoodFunc = llvm::Function::Create(
        llvm::FunctionType::get(Builder.getVoidTy(), false),
        llvm::Function::ExternalLinkage, "mem_loop_good", Mod);
    llvm::BasicBlock *GEntry = llvm::BasicBlock::Create(Ctx, "entry", GoodFunc);
    llvm::BasicBlock *GNonNeg = llvm::BasicBlock::Create(Ctx, "nonneg", GoodFunc);
    llvm::BasicBlock *GBounded = llvm::BasicBlock::Create(Ctx, "bounded", GoodFunc);
    llvm::BasicBlock *GLoopHdr = llvm::BasicBlock::Create(Ctx, "g_loop_hdr", GoodFunc);
    llvm::BasicBlock *GLoopBody = llvm::BasicBlock::Create(Ctx, "g_loop_body", GoodFunc);
    llvm::BasicBlock *GExit = llvm::BasicBlock::Create(Ctx, "exit", GoodFunc);

    Builder.SetInsertPoint(GEntry);
    llvm::AllocaInst *GArr = Builder.CreateAlloca(I32Ty, Builder.getInt32(10), "garr");
    llvm::Value *GIdx = Builder.CreateCall(RandFunc, {}, "gidx");
    Builder.CreateCondBr(Builder.CreateICmpSGE(GIdx, Builder.getInt32(0)), GNonNeg, GExit);

    Builder.SetInsertPoint(GNonNeg);
    Builder.CreateCondBr(Builder.CreateICmpSLT(GIdx, Builder.getInt32(10)), GBounded, GExit);

    Builder.SetInsertPoint(GBounded);
    llvm::Value *SafeGEP = Builder.CreateGEP(I32Ty, GArr, GIdx, "safe_gep");
    Builder.CreateStore(Builder.getInt32(1), SafeGEP);
    Builder.CreateLoad(I32Ty, SafeGEP, "safe_read");
    Builder.CreateBr(GLoopHdr);

    Builder.SetInsertPoint(GLoopHdr);
    llvm::PHINode *GIV = Builder.CreatePHI(I32Ty, 2, "gi");
    GIV->addIncoming(Builder.getInt32(0), GBounded);
    llvm::Value *GLoopCond = Builder.CreateICmpSLT(GIV, GIdx, "g_loop_cmp");
    Builder.CreateCondBr(GLoopCond, GLoopBody, GExit);

    Builder.SetInsertPoint(GLoopBody);
    llvm::Value *GNextIV = Builder.CreateAdd(GIV, Builder.getInt32(1), "g_next_i");
    GIV->addIncoming(GNextIV, GLoopBody);
    Builder.CreateBr(GLoopHdr);

    Builder.SetInsertPoint(GExit);
    Builder.CreateRetVoid();

    std::unique_ptr<TableInfo> TI;
    std::unique_ptr<CallGraph> CG;
    std::unique_ptr<ICFG> G;
    std::unique_ptr<TaintFlowFunctions> TFF;
    std::unique_ptr<TaintSolver> Solver;
    TaintChecker Checker = runPipeline(Mod, TI, CG, G, TFF, Solver);

    auto V124 = Checker.checkCWE124();
    assert(V124.size() == 1 && V124[0].cweId == "CWE-124" && V124[0].function == BadFunc);

    auto V126 = Checker.checkCWE126();
    assert(V126.size() == 1 && V126[0].cweId == "CWE-126" && V126[0].function == BadFunc);

    auto V127 = Checker.checkCWE127();
    assert(V127.size() == 1 && V127[0].cweId == "CWE-127" && V127[0].function == BadFunc);

    auto V606 = Checker.checkCWE606();
    assert(V606.size() == 1 && V606[0].cweId == "CWE-606" && V606[0].function == BadFunc);
    std::cout << "  -> Passed." << std::endl;
}

static void testCWE369FDivAndCWE121Copy() {
    std::cout << "[Test 8] CWE-369 FDiv & CWE-121 strcpy/memcpy..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_cwe369_fdiv_cwe121_copy", Ctx);
    llvm::IRBuilder<> Builder(Ctx);
    llvm::Type *I8PtrTy = Builder.getInt8PtrTy();
    llvm::Type *I32Ty = Builder.getInt32Ty();
    llvm::Type *FltTy = Builder.getFloatTy();

    llvm::Function *RandFunc = llvm::Function::Create(
        llvm::FunctionType::get(I32Ty, false), llvm::Function::ExternalLinkage, "rand", Mod);
    llvm::Function *GetenvFunc = llvm::Function::Create(
        llvm::FunctionType::get(I8PtrTy, {I8PtrTy}, false), llvm::Function::ExternalLinkage, "getenv", Mod);
    llvm::Function *StrcpyFunc = llvm::Function::Create(
        llvm::FunctionType::get(I8PtrTy, {I8PtrTy, I8PtrTy}, false), llvm::Function::ExternalLinkage, "strcpy", Mod);
    llvm::Function *MemcpyFunc = llvm::Function::Create(
        llvm::FunctionType::get(I8PtrTy, {I8PtrTy, I8PtrTy, I32Ty}, false), llvm::Function::ExternalLinkage, "memcpy", Mod);

    llvm::Function *BadFunc = llvm::Function::Create(
        llvm::FunctionType::get(Builder.getVoidTy(), false), llvm::Function::ExternalLinkage, "copy_fdiv_bad", Mod);
    Builder.SetInsertPoint(llvm::BasicBlock::Create(Ctx, "entry", BadFunc));
    llvm::Value *RInt = Builder.CreateCall(RandFunc, {}, "rint");
    llvm::Value *RFlt = Builder.CreateSIToFP(RInt, FltTy, "rflt");
    Builder.CreateFDiv(llvm::ConstantFP::get(FltTy, 100.0), RFlt, "fdiv_bad");
    llvm::AllocaInst *Dst = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(32), "dst");
    llvm::Value *Env = Builder.CreateCall(GetenvFunc, {llvm::Constant::getNullValue(I8PtrTy)});
    Builder.CreateCall(StrcpyFunc, {Dst, Env});
    Builder.CreateCall(MemcpyFunc, {Dst, Dst, RInt});
    Builder.CreateRetVoid();

    std::unique_ptr<TableInfo> TI;
    std::unique_ptr<CallGraph> CG;
    std::unique_ptr<ICFG> G;
    std::unique_ptr<TaintFlowFunctions> TFF;
    std::unique_ptr<TaintSolver> Solver;
    TaintChecker Checker = runPipeline(Mod, TI, CG, G, TFF, Solver);

    auto V369 = Checker.checkCWE369();
    assert(V369.size() == 1 && V369[0].cweId == "CWE-369");

    auto V121 = Checker.checkCWE121();
    assert(V121.size() == 2 && V121[0].cweId == "CWE-121" && V121[1].cweId == "CWE-121");
    std::cout << "  -> Passed." << std::endl;
}

static void testInterveningStoreInvalidatesGuard() {
    std::cout << "[Test 9] Intervening Stack Store Invalidates Earlier Guard..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_intervening_store", Ctx);
    llvm::IRBuilder<> Builder(Ctx);
    llvm::Type *I32Ty = Builder.getInt32Ty();

    llvm::Function *RandFunc = llvm::Function::Create(
        llvm::FunctionType::get(I32Ty, false), llvm::Function::ExternalLinkage, "rand", Mod);

    // if (n < 10) { n = rand(); arr[n] = 1; } -> MUST still be flagged!
    llvm::Function *BadFunc = llvm::Function::Create(
        llvm::FunctionType::get(Builder.getVoidTy(), false),
        llvm::Function::ExternalLinkage, "reassigned_after_guard_bad", Mod);
    llvm::BasicBlock *Entry = llvm::BasicBlock::Create(Ctx, "entry", BadFunc);
    llvm::BasicBlock *ThenBB = llvm::BasicBlock::Create(Ctx, "then", BadFunc);
    llvm::BasicBlock *Exit = llvm::BasicBlock::Create(Ctx, "exit", BadFunc);

    Builder.SetInsertPoint(Entry);
    llvm::AllocaInst *NSlot = Builder.CreateAlloca(I32Ty, nullptr, "n_slot");
    llvm::AllocaInst *Arr = Builder.CreateAlloca(I32Ty, Builder.getInt32(10), "arr");
    Builder.CreateStore(Builder.getInt32(1), NSlot);
    llvm::Value *N1 = Builder.CreateLoad(I32Ty, NSlot, "n1");
    Builder.CreateCondBr(Builder.CreateICmpSLT(N1, Builder.getInt32(10)), ThenBB, Exit);

    Builder.SetInsertPoint(ThenBB);
    llvm::Value *TaintedN = Builder.CreateCall(RandFunc, {}, "t_n");
    Builder.CreateStore(TaintedN, NSlot);
    llvm::Value *N2 = Builder.CreateLoad(I32Ty, NSlot, "n2");
    llvm::Value *GEP = Builder.CreateGEP(I32Ty, Arr, N2, "gep");
    Builder.CreateStore(Builder.getInt32(1), GEP);
    Builder.CreateBr(Exit);

    Builder.SetInsertPoint(Exit);
    Builder.CreateRetVoid();

    std::unique_ptr<TableInfo> TI;
    std::unique_ptr<CallGraph> CG;
    std::unique_ptr<ICFG> G;
    std::unique_ptr<TaintFlowFunctions> TFF;
    std::unique_ptr<TaintSolver> Solver;
    TaintChecker Checker = runPipeline(Mod, TI, CG, G, TFF, Solver);

    auto V121 = Checker.checkCWE121();
    assert(V121.size() == 1 && V121[0].cweId == "CWE-121" && V121[0].function == BadFunc);
    std::cout << "  -> Passed." << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "     TEST SUITE: TaintChecker (T21)     " << std::endl;
    std::cout << "========================================" << std::endl;

    testCWE134FormatStringDetection();
    testCWE369DivideByZeroDetection();
    testCWE121BufferOverflowDetection();
    testCWE78AndCWE23();
    testCWE190AndCWE191();
    testCWE194_195_197();
    testCWE124_126_127_And_CWE606();
    testCWE369FDivAndCWE121Copy();
    testInterveningStoreInvalidatesGuard();

    std::cout << "All TaintChecker tests passed successfully!" << std::endl;
    return 0;
}
