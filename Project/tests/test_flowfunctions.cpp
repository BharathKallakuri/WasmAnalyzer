#include "FlowFunctions.h"
#include "CallGraph.h"
#include "ICFG.h"
#include "TableInfo.h"
#include "TypeDomain.h"

#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IRReader/IRReader.h>
#include <llvm/Support/SourceMgr.h>
#include <llvm/Support/raw_ostream.h>

#include <cassert>
#include <iostream>
#include <string>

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

int test_memory_model(const std::string &FixturePath) {
    std::cout << "\n--- Subtest 1: MemoryModel Constant Folding on icall_multi_same_sig_tr3.ll ---\n";

    LLVMContext Ctx;
    SMDiagnostic Err;
    std::unique_ptr<Module> M = parseIRFile(FixturePath, Err, Ctx);
    if (!M) {
        std::cerr << "FAIL: Could not load fixture: " << FixturePath << "\n";
        return 1;
    }

    MemoryModel Mem(*M);
    ASSERT_TRUE(Mem.getNumSegments() > 0, "MemoryModel parsed at least 1 memory segment");

    // In icall_multi_same_sig_tr3.ll:
    // @__notdec_mem0_0x400 = internal global [12 x i8] c"\01\00\00\00\02\00\00\00\03\00\00\00", section ".addr_0x400"
    // At addr 1024 (0x400): 1
    // At addr 1028 (0x404): 2 (slot for @sub!)
    // At addr 1032 (0x408): 3

    auto Val1024 = Mem.readInt(1024, 4);
    ASSERT_TRUE(Val1024.hasValue(), "Read at address 1024 succeeded");
    ASSERT_EQ(*Val1024, 1, "Value at 1024 is 1");

    auto Val1028 = Mem.readInt(1028, 4);
    ASSERT_TRUE(Val1028.hasValue(), "Read at address 1028 succeeded");
    ASSERT_EQ(*Val1028, 2, "Value at 1028 is 2 (@sub table index)");

    auto Val1032 = Mem.readInt(1032, 4);
    ASSERT_TRUE(Val1032.hasValue(), "Read at address 1032 succeeded");
    ASSERT_EQ(*Val1032, 3, "Value at 1032 is 3");

    auto ValOutOfBounds = Mem.readInt(9999, 4);
    ASSERT_TRUE(!ValOutOfBounds.hasValue(), "Read at unmapped address returns None");

    return 0;
}

int test_arithmetic_and_memory_chain(const std::string &FixturePath) {
    std::cout << "\n--- Subtest 2: Full Arithmetic & Load Folding Chain in @dispatch ---\n";

    LLVMContext Ctx;
    SMDiagnostic Err;
    std::unique_ptr<Module> M = parseIRFile(FixturePath, Err, Ctx);
    if (!M) return 1;

    TableInfo TI = TableInfo::parse(*M);
    CallGraph CG = CallGraph::buildSignatureFiltered(*M, TI);
    ICFG G(*M, CG);
    FlowFunctions FF(*M, G);

    Function *DispatchF = M->getFunction("dispatch");
    ASSERT_TRUE(DispatchF != nullptr, "Found @dispatch");

    // Locate the sequential instructions inside brif_next7:
    // %new_384 = shl i32 %_arg_0, 2
    // %new_394 = add i32 %new_384, 1024
    // %new_398 = inttoptr i32 %new_394 to i32*
    // %new_402 = load i32, i32* %new_398, align 4
    Instruction *ShlInst = nullptr;
    Instruction *AddInst = nullptr;
    Instruction *IntToPtrInst = nullptr;
    Instruction *LoadInst = nullptr;

    for (BasicBlock &BB : *DispatchF) {
        if (BB.getName() == "brif_next7") {
            for (Instruction &I : BB) {
                if (I.getOpcode() == Instruction::Shl) ShlInst = &I;
                if (I.getOpcode() == Instruction::Add) AddInst = &I;
                if (I.getOpcode() == Instruction::IntToPtr) IntToPtrInst = &I;
                if (I.getOpcode() == Instruction::Load && !LoadInst) LoadInst = &I;
            }
        }
    }

    ASSERT_TRUE(ShlInst != nullptr, "Found ShlInst in @dispatch");
    ASSERT_TRUE(AddInst != nullptr, "Found AddInst in @dispatch");
    ASSERT_TRUE(IntToPtrInst != nullptr, "Found IntToPtrInst in @dispatch");
    ASSERT_TRUE(LoadInst != nullptr, "Found LoadInst in @dispatch");

    Argument *Arg0 = DispatchF->getArg(0);

    // Step 1: Input fact (%_arg_0 = 1) through ShlInst (%new_384 = shl %_arg_0, 2)
    Fact FactArg0 = Fact::createIndex(Arg0, 1);
    auto OutShl = FF.getIntraFlow(ShlInst, AddInst, FactArg0);

    bool FoundShl4 = false;
    for (const Fact &F : OutShl) {
        if (F.isIndex() && F.getValue() == ShlInst && F.getIndex() == 4) {
            FoundShl4 = true;
        }
    }
    ASSERT_TRUE(FoundShl4, "ShlInst evaluated (1 << 2) = 4 for %new_384");

    // Step 2: Input fact (%new_384 = 4) through AddInst (%new_394 = add %new_384, 1024)
    Fact FactShl = Fact::createIndex(ShlInst, 4);
    auto OutAdd = FF.getIntraFlow(AddInst, IntToPtrInst, FactShl);

    bool FoundAdd1028 = false;
    for (const Fact &F : OutAdd) {
        if (F.isIndex() && F.getValue() == AddInst && F.getIndex() == 1028) {
            FoundAdd1028 = true;
        }
    }
    ASSERT_TRUE(FoundAdd1028, "AddInst evaluated (4 + 1024) = 1028 for %new_394");

    // Step 3: Input fact (%new_394 = 1028) through IntToPtr (%new_398 = inttoptr %new_394)
    Fact FactAdd = Fact::createIndex(AddInst, 1028);
    auto OutCast = FF.getIntraFlow(IntToPtrInst, LoadInst, FactAdd);

    bool FoundPtr1028 = false;
    for (const Fact &F : OutCast) {
        if (F.isIndex() && F.getValue() == IntToPtrInst && F.getIndex() == 1028) {
            FoundPtr1028 = true;
        }
    }
    ASSERT_TRUE(FoundPtr1028, "IntToPtrInst propagated pointer address 1028 to %new_398");

    // Step 4: Input fact (%new_398 = 1028) through LoadInst (%new_402 = load i32* %new_398)
    Fact FactPtr = Fact::createIndex(IntToPtrInst, 1028);
    auto OutLoad = FF.getIntraFlow(LoadInst, LoadInst->getNextNode(), FactPtr);

    bool FoundLoad2 = false;
    for (const Fact &F : OutLoad) {
        if (F.isIndex() && F.getValue() == LoadInst && F.getIndex() == 2) {
            FoundLoad2 = true;
        }
    }
    ASSERT_TRUE(FoundLoad2, "LoadInst folded constant memory at 1028 yielding table slot 2 (@sub)");

    return 0;
}

int test_interprocedural_call_return(const std::string &FixturePath) {
    std::cout << "\n--- Subtest 3: Interprocedural Call-to-Start & Return Transfer Flow ---\n";

    LLVMContext Ctx;
    SMDiagnostic Err;
    std::unique_ptr<Module> M = parseIRFile(FixturePath, Err, Ctx);
    if (!M) return 1;

    TableInfo TI = TableInfo::parse(*M);
    CallGraph CG = CallGraph::buildSignatureFiltered(*M, TI);
    ICFG G(*M, CG);
    FlowFunctions FF(*M, G);

    Function *OrigMainF = M->getFunction("__original_main");
    Function *DispatchF = M->getFunction("dispatch");
    ASSERT_TRUE(OrigMainF != nullptr && DispatchF != nullptr, "Found functions");

    // In __original_main:
    // %new_479 = call i32 @dispatch(i32 1, i32 20, i32 10)
    CallBase *CallDispatch = nullptr;
    for (BasicBlock &BB : *OrigMainF) {
        for (Instruction &I : BB) {
            if (auto *CB = dyn_cast<CallBase>(&I)) {
                if (CB->getCalledFunction() == DispatchF) {
                    CallDispatch = CB;
                    break;
                }
            }
        }
    }
    ASSERT_TRUE(CallDispatch != nullptr, "Found call to @dispatch in @__original_main");

    // Test Call-to-Start: InFact = Fact(0)
    Fact Zero = Fact::getZero();
    auto OutCallToStart = FF.getCallToStartFlow(CallDispatch, DispatchF, Zero);

    bool FoundArg0Is1 = false;
    bool FoundArg1Is20 = false;
    bool FoundArg2Is10 = false;

    for (const Fact &F : OutCallToStart) {
        if (F.isIndex()) {
            if (F.getValue() == DispatchF->getArg(0) && F.getIndex() == 1) FoundArg0Is1 = true;
            if (F.getValue() == DispatchF->getArg(1) && F.getIndex() == 20) FoundArg1Is20 = true;
            if (F.getValue() == DispatchF->getArg(2) && F.getIndex() == 10) FoundArg2Is10 = true;
        }
    }

    ASSERT_TRUE(FoundArg0Is1, "CallToStart mapped constant 1 to formal %_arg_0");
    ASSERT_TRUE(FoundArg1Is20, "CallToStart mapped constant 20 to formal %_arg_1");
    ASSERT_TRUE(FoundArg2Is10, "CallToStart mapped constant 10 to formal %_arg_2");

    // Test Return Flow: callee exit returns value 42
    auto DispatchExits = G.getExitNodes(DispatchF);
    ASSERT_TRUE(!DispatchExits.empty(), "Dispatch has exit nodes");
    const Instruction *ExitInst = DispatchExits[0];

    // Create a mock returned fact
    const auto *RI = cast<ReturnInst>(ExitInst);
    const Value *RetVal = RI->getReturnValue();
    Fact CalleeRetFact = Fact::createIndex(RetVal, 42);

    auto OutReturn = FF.getReturnFlow(CallDispatch, DispatchF, ExitInst, CallDispatch->getNextNode(), CalleeRetFact);

    bool FoundCallResult42 = false;
    for (const Fact &F : OutReturn) {
        if (F.isIndex() && F.getValue() == CallDispatch && F.getIndex() == 42) {
            FoundCallResult42 = true;
        }
    }
    ASSERT_TRUE(FoundCallResult42, "ReturnFlow mapped callee return value to CallDispatch SSA result");

    // Test Call-to-Return Flow: caller-local variable passes through
    AllocaInst *MockLocal = nullptr;
    for (BasicBlock &BB : *OrigMainF) {
        for (Instruction &I : BB) {
            if (auto *AI = dyn_cast<AllocaInst>(&I)) {
                MockLocal = AI;
                break;
            }
        }
    }

    if (MockLocal) {
        Fact LocalFact = Fact::createType(MockLocal, TypeKind::PtrStack);
        auto OutCallToRet = FF.getCallToReturnFlow(CallDispatch, CallDispatch->getNextNode(), LocalFact);
        ASSERT_EQ(OutCallToRet.size(), 1, "CallToReturn passes through 1 fact");
        ASSERT_EQ(OutCallToRet[0], LocalFact, "Caller-local fact preserved across call");
    }

    return 0;
}

int main(int argc, char **argv) {
    std::cout << "=== Running FlowFunctions & Transfer Logic Unit Tests ===\n";

    std::string FixturesDir = "tests/fixtures";
    if (argc > 1) {
        FixturesDir = argv[1];
    }

    std::string MultiSigFixture = FixturesDir + "/icall_multi_same_sig_tr3.ll";

    if (test_memory_model(MultiSigFixture) != 0) {
        return 1;
    }

    if (test_arithmetic_and_memory_chain(MultiSigFixture) != 0) {
        return 1;
    }

    if (test_interprocedural_call_return(MultiSigFixture) != 0) {
        return 1;
    }

    std::cout << "\n============================================================\n";
    std::cout << "    ALL FLOW FUNCTION TESTS PASSED SUCCESSFULLY!\n";
    std::cout << "============================================================\n";
    return 0;
}
