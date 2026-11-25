#include "CallGraph.h"
#include "ICFG.h"
#include "TableInfo.h"
#include "TaintDomain.h"
#include "TaintFlowFunctions.h"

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

static void testStackOffsetResolution() {
    std::cout << "[Test 1] Stack Offset Resolution..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_mod", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    llvm::FunctionType *FT = llvm::FunctionType::get(Builder.getVoidTy(), false);
    llvm::Function *F = llvm::Function::Create(FT, llvm::Function::ExternalLinkage, "test_func", Mod);
    llvm::BasicBlock *BB = llvm::BasicBlock::Create(Ctx, "entry", F);
    Builder.SetInsertPoint(BB);

    // 1. Direct alloca
    llvm::AllocaInst *StackAlloca = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(128), "stack");
    const llvm::Value *Base = nullptr;
    int64_t Offset = 0;
    assert(TaintFlowFunctions::resolveStackOffset(StackAlloca, Base, Offset));
    assert(Base == StackAlloca);
    assert(Offset == 0);

    // 2. GEP on alloca
    llvm::Value *GEP = Builder.CreateConstInBoundsGEP1_32(Builder.getInt8Ty(), StackAlloca, 16, "gep");
    assert(TaintFlowFunctions::resolveStackOffset(GEP, Base, Offset));
    assert(Base == StackAlloca);
    assert(Offset == 16);

    // 3. NotDec pattern: ptrtoint -> add -4 -> inttoptr
    llvm::Value *StackAddr = Builder.CreatePtrToInt(StackAlloca, Builder.getInt32Ty(), "stack_addr");
    llvm::Value *CalcOffset = Builder.CreateAdd(StackAddr, Builder.getInt32(-4), "calcOffset");
    llvm::Value *PtrCast = Builder.CreateIntToPtr(CalcOffset, Builder.getInt32Ty()->getPointerTo(), "ptr");
    assert(TaintFlowFunctions::resolveStackOffset(PtrCast, Base, Offset));
    assert(Base == StackAlloca);
    assert(Offset == -4);

    Builder.CreateRetVoid();
    std::cout << "  -> Passed." << std::endl;
}

static void testIntraFlowPropagation() {
    std::cout << "[Test 2] Intraprocedural Arithmetic & Cast Propagation..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_mod", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    llvm::Type *I32Ty = Builder.getInt32Ty();
    llvm::FunctionType *FT = llvm::FunctionType::get(Builder.getVoidTy(), {I32Ty}, false);
    llvm::Function *F = llvm::Function::Create(FT, llvm::Function::ExternalLinkage, "math_func", Mod);
    llvm::BasicBlock *BB = llvm::BasicBlock::Create(Ctx, "entry", F);
    Builder.SetInsertPoint(BB);

    llvm::Value *Arg0 = F->getArg(0);

    llvm::Instruction *AddInst = llvm::cast<llvm::Instruction>(Builder.CreateAdd(Arg0, Builder.getInt32(5), "add"));
    llvm::Instruction *CastInst = llvm::cast<llvm::Instruction>(Builder.CreateZExt(AddInst, Builder.getInt64Ty(), "zext"));
    llvm::Instruction *MaskInst = llvm::cast<llvm::Instruction>(Builder.CreateAnd(AddInst, Builder.getInt32(0), "mask_zero"));
    llvm::Instruction *Ret = Builder.CreateRetVoid();

    TableInfo TI = TableInfo::parse(Mod);
    CallGraph CG = CallGraph::buildSignatureFiltered(Mod, TI);
    ICFG G(Mod, CG);
    TaintFlowFunctions FF(Mod, G);

    // Taint Arg0
    TaintFact TaintedArg = TaintFact::createRegister(Arg0, TaintSourceKind::Stdin, nullptr, TaintDataKind::Scalar);

    // 1. AddInst with tainted Arg0 -> AddInst is tainted
    std::vector<TaintFact> OutAdd = FF.getIntraFlow(AddInst, CastInst, TaintedArg);
    bool AddFound = false;
    for (const auto &Fact : OutAdd) {
        if (Fact.isRegister() && Fact.getValue() == AddInst) {
            AddFound = true;
            assert(Fact.getSource() == TaintSourceKind::Stdin);
        }
    }
    assert(AddFound);

    // 2. CastInst with tainted AddInst -> CastInst is tainted
    TaintFact TaintedAdd = TaintFact::createRegister(AddInst, TaintSourceKind::Stdin, nullptr, TaintDataKind::Scalar);
    std::vector<TaintFact> OutCast = FF.getIntraFlow(CastInst, MaskInst, TaintedAdd);
    bool CastFound = false;
    for (const auto &Fact : OutCast) {
        if (Fact.isRegister() && Fact.getValue() == CastInst) {
            CastFound = true;
        }
    }
    assert(CastFound);

    // 3. MaskInst with & 0 -> sanitizer kills propagation!
    std::vector<TaintFact> OutMask = FF.getIntraFlow(MaskInst, Ret, TaintedAdd);
    bool MaskFound = false;
    for (const auto &Fact : OutMask) {
        if (Fact.isRegister() && Fact.getValue() == MaskInst) {
            MaskFound = true;
        }
    }
    assert(!MaskFound); // Sanitizer prevented taint on MaskInst!

    std::cout << "  -> Passed." << std::endl;
}

static void testStackSlotLoadStore() {
    std::cout << "[Test 3] Stack Slot Memory Modeling (Store / Load)..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_mod", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    llvm::Type *I32Ty = Builder.getInt32Ty();
    llvm::FunctionType *FT = llvm::FunctionType::get(Builder.getVoidTy(), {I32Ty}, false);
    llvm::Function *F = llvm::Function::Create(FT, llvm::Function::ExternalLinkage, "mem_func", Mod);
    llvm::BasicBlock *BB = llvm::BasicBlock::Create(Ctx, "entry", F);
    Builder.SetInsertPoint(BB);

    llvm::AllocaInst *StackAlloca = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(64), "stack");
    llvm::Value *StackAddr = Builder.CreatePtrToInt(StackAlloca, I32Ty, "stack_addr");
    llvm::Value *CalcOffset = Builder.CreateAdd(StackAddr, Builder.getInt32(-4), "calcOffset");
    llvm::Value *PtrCast = Builder.CreateIntToPtr(CalcOffset, I32Ty->getPointerTo(), "ptr");

    llvm::Value *TaintedVal = F->getArg(0);
    llvm::Instruction *StoreInst = Builder.CreateStore(TaintedVal, PtrCast);
    llvm::Instruction *LoadInst = Builder.CreateLoad(I32Ty, PtrCast, "loaded");
    llvm::Instruction *Ret = Builder.CreateRetVoid();

    TableInfo TI = TableInfo::parse(Mod);
    CallGraph CG = CallGraph::buildSignatureFiltered(Mod, TI);
    ICFG G(Mod, CG);
    TaintFlowFunctions FF(Mod, G);

    TaintFact TaintedArg = TaintFact::createRegister(TaintedVal, TaintSourceKind::Stdin, nullptr, TaintDataKind::Scalar);

    // 1. Store tainted value into stack slot -4 -> produces StackSlot fact at -4
    std::vector<TaintFact> OutStore = FF.getIntraFlow(StoreInst, LoadInst, TaintedArg);
    bool SlotFactFound = false;
    for (const auto &Fact : OutStore) {
        if (Fact.isStackSlot() && Fact.getStackOffset() == -4) {
            SlotFactFound = true;
            assert(Fact.getSource() == TaintSourceKind::Stdin);
        }
    }
    assert(SlotFactFound);

    // 2. Load from stack slot -4 with reaching StackSlot fact -> produces Register fact for LoadInst
    TaintFact SlotFact = TaintFact::createStackSlot(StackAlloca, -4, TaintSourceKind::Stdin, nullptr, TaintDataKind::Scalar);
    std::vector<TaintFact> OutLoad = FF.getIntraFlow(LoadInst, Ret, SlotFact);
    bool LoadFactFound = false;
    for (const auto &Fact : OutLoad) {
        if (Fact.isRegister() && Fact.getValue() == LoadInst) {
            LoadFactFound = true;
            assert(Fact.getSource() == TaintSourceKind::Stdin);
        }
    }
    assert(LoadFactFound);

    // 3. Store of clean constant into stack slot -4 -> kills old StackSlot fact!
    llvm::Instruction *CleanStore = Builder.CreateStore(Builder.getInt32(42), PtrCast);
    std::vector<TaintFact> OutCleanStore = FF.getIntraFlow(CleanStore, Ret, SlotFact);
    bool OldSlotRemains = false;
    for (const auto &Fact : OutCleanStore) {
        if (Fact.isStackSlot() && Fact.getStackOffset() == -4) {
            OldSlotRemains = true;
        }
    }
    assert(!OldSlotRemains); // Verified: overwrite killed the old fact!

    // 4. Separate alloca at same offset (0) must NOT alias or kill StackAlloca's slot
    llvm::AllocaInst *OtherAlloca = Builder.CreateAlloca(I32Ty, nullptr, "other_alloca");
    llvm::Instruction *LoadOther = Builder.CreateLoad(I32Ty, OtherAlloca, "load_other");
    TaintFact ZeroSlot = TaintFact::createStackSlot(StackAlloca, 0, TaintSourceKind::Stdin, nullptr, TaintDataKind::Scalar);
    std::vector<TaintFact> OutOtherLoad = FF.getIntraFlow(LoadOther, Ret, ZeroSlot);
    for (const auto &Fact : OutOtherLoad) {
        assert(!(Fact.isRegister() && Fact.getValue() == LoadOther));
    }
    llvm::Instruction *CleanOtherStore = Builder.CreateStore(Builder.getInt32(7), OtherAlloca);
    std::vector<TaintFact> OutOtherStore = FF.getIntraFlow(CleanOtherStore, Ret, ZeroSlot);
    bool ZeroSlotPreserved = false;
    for (const auto &Fact : OutOtherStore) {
        if (Fact == ZeroSlot) ZeroSlotPreserved = true;
    }
    assert(ZeroSlotPreserved);

    std::cout << "  -> Passed." << std::endl;
}

static void testInterproceduralFlow() {
    std::cout << "[Test 4] Interprocedural Call & Return Flows..." << std::endl;

    llvm::LLVMContext Ctx;
    llvm::Module Mod("test_mod", Ctx);
    llvm::IRBuilder<> Builder(Ctx);

    llvm::Type *I32Ty = Builder.getInt32Ty();

    // Callee: int callee(int a) { return a + 1; }
    llvm::FunctionType *CalleeFT = llvm::FunctionType::get(I32Ty, {I32Ty}, false);
    llvm::Function *Callee = llvm::Function::Create(CalleeFT, llvm::Function::ExternalLinkage, "callee", Mod);
    llvm::BasicBlock *CalleeBB = llvm::BasicBlock::Create(Ctx, "entry", Callee);
    Builder.SetInsertPoint(CalleeBB);
    llvm::Value *CalleeArg = Callee->getArg(0);
    llvm::Value *CalleeAdd = Builder.CreateAdd(CalleeArg, Builder.getInt32(1));
    llvm::ReturnInst *CalleeRet = Builder.CreateRet(CalleeAdd);

    // Caller: void caller(int x) { int y = callee(x); }
    llvm::FunctionType *CallerFT = llvm::FunctionType::get(Builder.getVoidTy(), {I32Ty}, false);
    llvm::Function *Caller = llvm::Function::Create(CallerFT, llvm::Function::ExternalLinkage, "caller", Mod);
    llvm::BasicBlock *CallerBB = llvm::BasicBlock::Create(Ctx, "entry", Caller);
    Builder.SetInsertPoint(CallerBB);
    llvm::Value *CallerArg = Caller->getArg(0);
    llvm::CallInst *Call = Builder.CreateCall(Callee, {CallerArg}, "call_callee");
    llvm::Instruction *CallerRet = Builder.CreateRetVoid();

    TableInfo TI = TableInfo::parse(Mod);
    CallGraph CG = CallGraph::buildSignatureFiltered(Mod, TI);
    ICFG G(Mod, CG);
    TaintFlowFunctions FF(Mod, G);

    // 1. Call-to-start flow: tainted CallerArg maps to CalleeArg
    TaintFact TaintedArg = TaintFact::createRegister(CallerArg, TaintSourceKind::Stdin, nullptr, TaintDataKind::Scalar);
    std::vector<TaintFact> CalleeIn = FF.getCallToStartFlow(Call, Callee, TaintedArg);
    assert(CalleeIn.size() == 1);
    assert(CalleeIn[0].isRegister());
    assert(CalleeIn[0].getValue() == CalleeArg);
    assert(CalleeIn[0].getSource() == TaintSourceKind::Stdin);

    // 2. Return-to-caller flow: tainted CalleeAdd maps to Call in caller
    TaintFact TaintedCalleeRes = TaintFact::createRegister(CalleeAdd, TaintSourceKind::Stdin, nullptr, TaintDataKind::Scalar);
    std::vector<TaintFact> CallerOut = FF.getReturnFlow(Call, Callee, CalleeRet, CallerRet, TaintedCalleeRes);
    assert(CallerOut.size() == 1);
    assert(CallerOut[0].isRegister());
    assert(CallerOut[0].getValue() == Call);

    // 3. Call-to-return bypass: caller facts bypass callee execution
    std::vector<TaintFact> Bypass = FF.getCallToReturnFlow(Call, CallerRet, TaintedArg);
    assert(Bypass.size() == 1);
    assert(Bypass[0] == TaintedArg);

    // 4. Multi-arg source seeding: read(fd, buf, n) taints arg 1 (buf) and its stack slot, NOT arg 0 (fd)
    llvm::Type *I8PtrTy = Builder.getInt8PtrTy();
    llvm::FunctionCallee ReadCallee = Mod.getOrInsertFunction(
        "read", llvm::FunctionType::get(I32Ty, {I32Ty, I8PtrTy, I32Ty}, false));
    llvm::AllocaInst *ReadBuf = Builder.CreateAlloca(Builder.getInt8Ty(), Builder.getInt32(32), "read_buf");
    llvm::CallInst *ReadCall = Builder.CreateCall(ReadCallee, {Builder.getInt32(0), ReadBuf, Builder.getInt32(32)});
    std::vector<TaintFact> ReadFacts = FF.getCallToReturnFlow(ReadCall, CallerRet, TaintFact::getZero());
    bool TaintedFd = false;
    bool TaintedBufReg = false;
    bool TaintedBufSlot = false;
    for (const auto &Fact : ReadFacts) {
        if (Fact.isRegister() && Fact.getValue() == Builder.getInt32(0)) TaintedFd = true;
        if (Fact.isRegister() && Fact.getValue() == ReadBuf) TaintedBufReg = true;
        if (Fact.isStackSlot() && Fact.getValue() == ReadBuf) TaintedBufSlot = true;
    }
    assert(!TaintedFd);
    assert(TaintedBufReg);
    assert(TaintedBufSlot);

    std::cout << "  -> Passed." << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   TEST SUITE: TaintFlowFunctions (T19) " << std::endl;
    std::cout << "========================================" << std::endl;

    testStackOffsetResolution();
    testIntraFlowPropagation();
    testStackSlotLoadStore();
    testInterproceduralFlow();

    std::cout << "All TaintFlowFunctions tests passed successfully!" << std::endl;
    return 0;
}
