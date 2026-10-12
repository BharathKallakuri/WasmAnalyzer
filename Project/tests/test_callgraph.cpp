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
#include <llvm/Support/raw_ostream.h>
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
    std::cout << "=== Running CallGraph Unit Tests ===\n";

    LLVMContext Ctx;
    auto M = std::make_unique<Module>("test_callgraph_module", Ctx);

    Type *I32 = Type::getInt32Ty(Ctx);
    Type *VoidTy = Type::getVoidTy(Ctx);

    // Create target functions
    FunctionType *UnaryFT = FunctionType::get(I32, {I32}, false);
    FunctionType *BinaryFT = FunctionType::get(I32, {I32, I32}, false);

    Function *F1 = Function::Create(UnaryFT, Function::ExternalLinkage, "f_unary_1", M.get());
    Function *F2 = Function::Create(UnaryFT, Function::ExternalLinkage, "f_unary_2", M.get());
    Function *F3 = Function::Create(BinaryFT, Function::ExternalLinkage, "f_binary", M.get());

    // Create @table_0 containing [null, F1, F2, F3]
    PointerType *VoidFnPtrTy = PointerType::get(FunctionType::get(VoidTy, false), 0);
    ArrayType *TableArrayTy = ArrayType::get(VoidFnPtrTy, 4);

    Constant *NullEntry = ConstantPointerNull::get(VoidFnPtrTy);
    Constant *F1Cast = ConstantExpr::getBitCast(F1, VoidFnPtrTy);
    Constant *F2Cast = ConstantExpr::getBitCast(F2, VoidFnPtrTy);
    Constant *F3Cast = ConstantExpr::getBitCast(F3, VoidFnPtrTy);

    Constant *Init = ConstantArray::get(TableArrayTy, {NullEntry, F1Cast, F2Cast, F3Cast});
    GlobalVariable *TableGV = new GlobalVariable(
        *M, TableArrayTy, false, GlobalValue::ExternalLinkage, Init, "table_0");

    // Create caller function with:
    // 1. Direct call to F1
    // 2. Unary indirect call via table_0
    // 3. Binary indirect call via table_0
    // 4. Unresolved indirect call via an external pointer
    FunctionType *CallerFT = FunctionType::get(I32, {I32, I32}, false);
    Function *Caller = Function::Create(CallerFT, Function::ExternalLinkage, "caller_func", M.get());
    BasicBlock *BB = BasicBlock::Create(Ctx, "entry", Caller);
    IRBuilder<> Builder(BB);

    Argument *Arg0 = Caller->getArg(0);
    Argument *Arg1 = Caller->getArg(1);

    // 1. Direct call
    CallInst *DirectCall = Builder.CreateCall(UnaryFT, F1, {Arg0}, "direct_call");

    // 2. Unary indirect call via GEP
    Value *Idx0 = Builder.CreateZExt(Arg0, Type::getInt64Ty(Ctx));
    Value *GEP0 = Builder.CreateGEP(TableArrayTy, TableGV, {Builder.getInt64(0), Idx0});
    Value *BC0 = Builder.CreateBitCast(GEP0, PointerType::get(PointerType::get(UnaryFT, 0), 0));
    Value *Load0 = Builder.CreateLoad(PointerType::get(UnaryFT, 0), BC0);
    CallInst *UnaryICall = Builder.CreateCall(UnaryFT, Load0, {Arg0}, "unary_icall");

    // 3. Binary indirect call via GEP
    Value *Idx1 = Builder.CreateZExt(Arg1, Type::getInt64Ty(Ctx));
    Value *GEP1 = Builder.CreateGEP(TableArrayTy, TableGV, {Builder.getInt64(0), Idx1});
    Value *BC1 = Builder.CreateBitCast(GEP1, PointerType::get(PointerType::get(BinaryFT, 0), 0));
    Value *Load1 = Builder.CreateLoad(PointerType::get(BinaryFT, 0), BC1);
    CallInst *BinaryICall = Builder.CreateCall(BinaryFT, Load1, {Arg0, Arg1}, "binary_icall");

    // 4. Unresolved call via arbitrary pointer
    GlobalVariable *ExtPtr = new GlobalVariable(*M, PointerType::get(UnaryFT, 0), false,
                                                GlobalValue::ExternalLinkage, nullptr, "ext_fn_ptr");
    Value *LoadExt = Builder.CreateLoad(PointerType::get(UnaryFT, 0), ExtPtr);
    CallInst *UnresolvedCall = Builder.CreateCall(UnaryFT, LoadExt, {Arg0}, "unresolved_call");

    Builder.CreateRet(UnaryICall);

    // Parse TableInfo
    TableInfo Table = TableInfo::parse(*M);
    ASSERT_TRUE(Table.isValid(), "TableInfo parsed valid table");
    ASSERT_EQ(Table.size(), 4, "Table has 4 slots");

    // Test All-of-Table baseline CallGraph
    {
        CallGraph CG = CallGraph::buildAllOfTable(*M, Table);
        ASSERT_EQ(CG.size(), 4, "CG All-of-table has 4 call sites");

        CallGraphMetrics M0 = CG.computeMetrics();
        ASSERT_EQ(M0.totalCallSites, 4, "Total call sites == 4");
        ASSERT_EQ(M0.directCallSites, 1, "Direct call sites == 1");
        ASSERT_EQ(M0.tableIndirectSites, 2, "Table indirect sites == 2");
        ASSERT_EQ(M0.unresolvedSites, 1, "Unresolved sites == 1");
        ASSERT_EQ(M0.totalIndirectSites, 3, "Total indirect sites == 3");
        // Each table indirect site has all 3 functions: F1, F2, F3. Unresolved has 0.
        // Total indirect edges = 3 + 3 + 0 = 6
        ASSERT_EQ(M0.totalIndirectEdges, 6, "Total indirect edges == 6");
        ASSERT_EQ(M0.maxCandidatesPerIndirect, 3, "Max candidates per indirect == 3");
        ASSERT_EQ(M0.multiTargetSites, 2, "Multi-target sites == 2");
        ASSERT_EQ(M0.monomorphicSites, 0, "Monomorphic sites == 0 in all-of-table");
        ASSERT_EQ(M0.zeroTargetSites, 1, "Zero-target sites == 1 (unresolved)");
    }

    // Test Signature-filtered CallGraph
    CallGraph CG = CallGraph::buildSignatureFiltered(*M, Table);
    ASSERT_EQ(CG.size(), 4, "CG Signature-filtered has 4 call sites");

    CallGraphMetrics M1 = CG.computeMetrics();
    ASSERT_EQ(M1.totalCallSites, 4, "Total call sites == 4");
    ASSERT_EQ(M1.directCallSites, 1, "Direct call sites == 1");
    ASSERT_EQ(M1.tableIndirectSites, 2, "Table indirect sites == 2");
    ASSERT_EQ(M1.unresolvedSites, 1, "Unresolved sites == 1");
    ASSERT_EQ(M1.totalIndirectSites, 3, "Total indirect sites == 3");
    // Unary indirect site matches {F1, F2} (2 candidates)
    // Binary indirect site matches {F3} (1 candidate)
    // Unresolved has 0 candidates
    // Total indirect edges = 2 + 1 + 0 = 3
    ASSERT_EQ(M1.totalIndirectEdges, 3, "Total indirect edges == 3");
    ASSERT_EQ(M1.maxCandidatesPerIndirect, 2, "Max candidates per indirect == 2");
    ASSERT_EQ(M1.monomorphicSites, 1, "Monomorphic sites == 1 ({F3})");
    ASSERT_EQ(M1.multiTargetSites, 1, "Multi-target sites == 1 ({F1, F2})");
    ASSERT_EQ(M1.zeroTargetSites, 1, "Zero-target sites == 1 (unresolved)");

    // Test candidate queries
    const std::vector<Function*> *DirCand = CG.getCandidates(DirectCall);
    ASSERT_TRUE(DirCand != nullptr, "DirectCall candidates found");
    ASSERT_EQ(DirCand->size(), 1, "DirectCall has 1 candidate");
    ASSERT_EQ((*DirCand)[0], F1, "DirectCall candidate is F1");

    const std::vector<Function*> *UnaryCand = CG.getCandidates(UnaryICall);
    ASSERT_TRUE(UnaryCand != nullptr, "UnaryICall candidates found");
    ASSERT_EQ(UnaryCand->size(), 2, "UnaryICall has 2 candidates");

    const std::vector<Function*> *BinaryCand = CG.getCandidates(BinaryICall);
    ASSERT_TRUE(BinaryCand != nullptr, "BinaryICall candidates found");
    ASSERT_EQ(BinaryCand->size(), 1, "BinaryICall has 1 candidate");
    ASSERT_EQ((*BinaryCand)[0], F3, "BinaryICall candidate is F3");

    const std::vector<Function*> *UnresCand = CG.getCandidates(UnresolvedCall);
    ASSERT_TRUE(UnresCand != nullptr, "UnresolvedCall candidates found");
    ASSERT_EQ(UnresCand->size(), 0, "UnresolvedCall has 0 candidates");

    // Test removeCandidate
    bool RemovedF2 = CG.removeCandidate(UnaryICall, F2);
    ASSERT_TRUE(RemovedF2, "Successfully removed F2 from UnaryICall candidates");
    ASSERT_EQ(CG.getCandidates(UnaryICall)->size(), 1, "UnaryICall now has 1 candidate");
    ASSERT_EQ((*CG.getCandidates(UnaryICall))[0], F1, "UnaryICall candidate is now F1");

    // Re-removing should return false
    bool RemovedF2Again = CG.removeCandidate(UnaryICall, F2);
    ASSERT_TRUE(!RemovedF2Again, "Removing non-existent candidate returns false");

    // Verify metrics after pruning
    CallGraphMetrics M2 = CG.computeMetrics();
    ASSERT_EQ(M2.monomorphicSites, 2, "Monomorphic sites now == 2");
    ASSERT_EQ(M2.multiTargetSites, 0, "Multi-target sites now == 0");
    ASSERT_EQ(M2.totalIndirectEdges, 2, "Total indirect edges now == 2");

    // Test setCandidates
    bool SetOk = CG.setCandidates(UnaryICall, {F1, F2, F3});
    ASSERT_TRUE(SetOk, "setCandidates succeeded");
    ASSERT_EQ(CG.getCandidates(UnaryICall)->size(), 3, "UnaryICall reset to 3 candidates");

    // Test markDevirtualized
    bool DevirtOk = CG.markDevirtualized(UnaryICall, F1);
    ASSERT_TRUE(DevirtOk, "markDevirtualized succeeded");
    const CallGraphEdge *EdgeUnary = CG.getEdge(UnaryICall);
    ASSERT_TRUE(EdgeUnary != nullptr, "UnaryICall edge found");
    ASSERT_TRUE(EdgeUnary->isDirect(), "Devirtualized edge is now direct");
    ASSERT_TRUE(EdgeUnary->isDevirtualized, "isDevirtualized is true");
    ASSERT_EQ(EdgeUnary->devirtualizedTarget, F1, "Target is F1");

    CallGraphMetrics M3 = CG.computeMetrics();
    ASSERT_EQ(M3.directCallSites, 2, "Direct call sites increased to 2");
    ASSERT_EQ(M3.totalIndirectSites, 2, "Indirect sites decreased to 2");

    // Test caller queries
    std::vector<const CallGraphEdge*> CallerEdges = CG.getEdgesForCaller(Caller);
    ASSERT_EQ(CallerEdges.size(), 4, "Caller has 4 edges");

    // Test serialization: dumpDOT and dumpJSON to string
    std::string dotOutput;
    raw_string_ostream dotOS(dotOutput);
    CG.dumpDOT(dotOS);
    ASSERT_TRUE(!dotOS.str().empty(), "DOT output generated");
    ASSERT_TRUE(dotOS.str().find("digraph CallGraph") != std::string::npos, "DOT contains digraph");
    ASSERT_TRUE(dotOS.str().find("caller_func") != std::string::npos, "DOT contains caller_func");

    std::string jsonOutput;
    raw_string_ostream jsonOS(jsonOutput);
    CG.dumpJSON(jsonOS, "test_callgraph_module");
    ASSERT_TRUE(!jsonOS.str().empty(), "JSON output generated");
    ASSERT_TRUE(jsonOS.str().find("\"module\": \"test_callgraph_module\"") != std::string::npos, "JSON has module");
    ASSERT_TRUE(jsonOS.str().find("\"total_call_sites\": 4") != std::string::npos, "JSON has total_call_sites");

    std::cout << "\nAll CallGraph unit tests passed successfully!\n";
    return 0;
}
