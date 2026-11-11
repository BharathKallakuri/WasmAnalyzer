#include "Report.h"
#include "CallGraph.h"
#include "CallSiteFinder.h"
#include "Devirtualize.h"
#include "SigAnalysis.h"
#include "TableInfo.h"
#include "WasmSig.h"
#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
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
    std::cout << "=== Running ReportGenerator Unit Tests ===\n";

    LLVMContext Ctx;
    auto M = std::make_unique<Module>("test_report_module", Ctx);
    M->setDataLayout("e-m:e-p:32:32-i64:64-n32:64-S128");

    Type *I32 = Type::getInt32Ty(Ctx);
    Type *VoidTy = Type::getVoidTy(Ctx);

    // Target functions:
    // Slot 0: null
    // Slot 1: f_unary_1 : (I32) -> I32
    // Slot 2: f_unary_2 : (I32) -> I32
    // Slot 3: f_binary  : (I32, I32) -> I32
    FunctionType *UnaryFT = FunctionType::get(I32, {I32}, false);
    FunctionType *BinaryFT = FunctionType::get(I32, {I32, I32}, false);

    Function *F1 = Function::Create(UnaryFT, Function::ExternalLinkage, "f_unary_1", M.get());
    Function *F2 = Function::Create(UnaryFT, Function::ExternalLinkage, "f_unary_2", M.get());
    Function *F3 = Function::Create(BinaryFT, Function::ExternalLinkage, "f_binary", M.get());

    BasicBlock *F1BB = BasicBlock::Create(Ctx, "entry", F1);
    IRBuilder<>(F1BB).CreateRet(F1->getArg(0));
    BasicBlock *F2BB = BasicBlock::Create(Ctx, "entry", F2);
    IRBuilder<>(F2BB).CreateRet(F2->getArg(0));
    BasicBlock *F3BB = BasicBlock::Create(Ctx, "entry", F3);
    IRBuilder<>(F3BB).CreateRet(IRBuilder<>(F3BB).CreateAdd(F3->getArg(0), F3->getArg(1)));

    PointerType *VoidFnPtrTy = PointerType::get(FunctionType::get(VoidTy, false), 0);
    ArrayType *TableArrayTy = ArrayType::get(VoidFnPtrTy, 4);

    Constant *NullEntry = ConstantPointerNull::get(VoidFnPtrTy);
    Constant *F1Cast = ConstantExpr::getBitCast(F1, VoidFnPtrTy);
    Constant *F2Cast = ConstantExpr::getBitCast(F2, VoidFnPtrTy);
    Constant *F3Cast = ConstantExpr::getBitCast(F3, VoidFnPtrTy);

    Constant *Init = ConstantArray::get(TableArrayTy, {NullEntry, F1Cast, F2Cast, F3Cast});
    GlobalVariable *TableGV = new GlobalVariable(
        *M, TableArrayTy, false, GlobalValue::ExternalLinkage, Init, "table_0");

    // Create caller function
    FunctionType *CallerFT = FunctionType::get(I32, {I32, I32}, false);
    Function *Caller = Function::Create(CallerFT, Function::ExternalLinkage, "caller_func", M.get());
    BasicBlock *BB = BasicBlock::Create(Ctx, "entry", Caller);
    IRBuilder<> Builder(BB);

    Argument *Arg0 = Caller->getArg(0);
    Argument *Arg1 = Caller->getArg(1);

    // Call 0: Direct call to F1
    CallInst *DirectCall = Builder.CreateCall(UnaryFT, F1, {Arg0}, "direct_call");

    // Call 1: Constant index 1 indirect call -> ResolvedConstIndex (F1)
    Value *ConstGEP1 = ConstantExpr::getGetElementPtr(TableArrayTy, TableGV,
        ArrayRef<Constant*>({Builder.getInt64(0), Builder.getInt64(1)}));
    Value *ConstBC1 = ConstantExpr::getBitCast(cast<Constant>(ConstGEP1),
        PointerType::get(PointerType::get(UnaryFT, 0), 0));
    Value *LoadConst1 = Builder.CreateLoad(PointerType::get(UnaryFT, 0), ConstBC1, "load_const1");
    CallInst *CallConst1 = Builder.CreateCall(UnaryFT, LoadConst1, {Arg0}, "call_const1");

    // Call 2: Variable index indirect call matching F3 (BinaryFT) -> ResolvedSingle (F3)
    Value *IdxVar2 = Builder.CreateZExt(Arg1, Type::getInt64Ty(Ctx));
    Value *GEP2 = Builder.CreateGEP(TableArrayTy, TableGV, {Builder.getInt64(0), IdxVar2}, "gep2");
    Value *BC2 = Builder.CreateBitCast(GEP2, PointerType::get(PointerType::get(BinaryFT, 0), 0), "bc2");
    Value *LoadVar2 = Builder.CreateLoad(PointerType::get(BinaryFT, 0), BC2, "load2");
    CallInst *CallSingleSig = Builder.CreateCall(BinaryFT, LoadVar2, {Arg0, Arg1}, "call_single_sig");

    // Call 3: Variable index indirect call matching F1 and F2 (UnaryFT) -> ResolvedMulti (F1, F2)
    Value *IdxVar3 = Builder.CreateZExt(Arg0, Type::getInt64Ty(Ctx));
    Value *GEP3 = Builder.CreateGEP(TableArrayTy, TableGV, {Builder.getInt64(0), IdxVar3}, "gep3");
    Value *BC3 = Builder.CreateBitCast(GEP3, PointerType::get(PointerType::get(UnaryFT, 0), 0), "bc3");
    Value *LoadVar3 = Builder.CreateLoad(PointerType::get(UnaryFT, 0), BC3, "load3");
    CallInst *CallMultiSig = Builder.CreateCall(UnaryFT, LoadVar3, {Arg0}, "call_multi_sig");

    Value *Sum = Builder.CreateAdd(DirectCall, CallConst1);
    Sum = Builder.CreateAdd(Sum, CallSingleSig);
    Sum = Builder.CreateAdd(Sum, CallMultiSig);
    Builder.CreateRet(Sum);

    TableInfo Table = TableInfo::parse(*M);
    ASSERT_TRUE(Table.isValid(), "Table is valid");

    // Build Baseline 1: All-of-Table
    CallGraph B1 = CallGraph::buildAllOfTable(*M, Table);

    // Build Baseline 2: Signature-Filtered
    CallGraph B2 = CallGraph::buildSignatureFiltered(*M, Table);

    // Prepare Baseline 3: Final Devirtualized
    CallGraph B3 = B2;
    SigAnalysisResult SigRes = SigAnalysis::run(*M, Table, B3);
    DevirtualizeStats DStats = Devirtualizer::run(*M, SigRes, B3);

    // Generate Comparison Report
    ComparisonReport Report = ReportGenerator::generate("test_report_module", B1, B2, B3, DStats);

    // Assert Baseline 1 (All-of-Table)
    ASSERT_EQ(Report.b1Metrics.totalCallSites, 4, "B1 total sites == 4");
    ASSERT_EQ(Report.b1Metrics.directCallSites, 1, "B1 direct sites == 1");
    ASSERT_EQ(Report.b1Metrics.totalIndirectSites, 3, "B1 indirect sites == 3");
    // In B1, each indirect site targets all 3 table functions: 3 * 3 = 9 edges
    ASSERT_EQ(Report.b1Metrics.totalIndirectEdges, 9, "B1 indirect edges == 9");
    ASSERT_EQ(Report.b1Metrics.maxCandidatesPerIndirect, 3, "B1 max targets == 3");

    // Assert Baseline 2 (Signature-Filtered)
    ASSERT_EQ(Report.b2Metrics.totalCallSites, 4, "B2 total sites == 4");
    ASSERT_EQ(Report.b2Metrics.directCallSites, 1, "B2 direct sites == 1");
    ASSERT_EQ(Report.b2Metrics.totalIndirectSites, 3, "B2 indirect sites == 3");
    // In B2:
    // CallConst1 (Unary): {F1, F2} = 2
    // CallSingleSig (Binary): {F3} = 1
    // CallMultiSig (Unary): {F1, F2} = 2
    // Total indirect edges = 2 + 1 + 2 = 5 edges
    ASSERT_EQ(Report.b2Metrics.totalIndirectEdges, 5, "B2 indirect edges == 5");
    ASSERT_EQ(Report.b2Metrics.maxCandidatesPerIndirect, 2, "B2 max targets == 2");
    ASSERT_EQ(Report.b2Metrics.monomorphicSites, 1, "B2 monomorphic sites == 1");
    ASSERT_EQ(Report.b2Metrics.multiTargetSites, 2, "B2 multi-target sites == 2");

    // Assert Baseline 3 (Devirtualized)
    ASSERT_EQ(Report.b3Metrics.totalCallSites, 4, "B3 total sites == 4");
    // CallConst1 and CallSingleSig became direct: direct = 1 + 2 = 3
    ASSERT_EQ(Report.b3Metrics.directCallSites, 3, "B3 direct sites == 3");
    // Only CallMultiSig remains indirect
    ASSERT_EQ(Report.b3Metrics.totalIndirectSites, 1, "B3 indirect sites == 1");
    ASSERT_EQ(Report.b3Metrics.totalIndirectEdges, 2, "B3 indirect edges == 2");
    ASSERT_EQ(Report.b3Metrics.multiTargetSites, 1, "B3 multi-target sites == 1");

    // Assert Shrinkage Metrics
    // Sig vs Table reduction: 9 - 5 = 4 edges (44.4%)
    ASSERT_EQ(Report.sigVsTableEdgeReduction(), 4, "Sig vs Table edge reduction == 4");
    ASSERT_TRUE(Report.sigVsTablePct() > 44.0 && Report.sigVsTablePct() < 45.0, "Sig vs Table pct ~ 44.4%");

    // Devirt vs Sig reduction: 5 - 2 = 3 edges (60.0%)
    ASSERT_EQ(Report.devirtVsSigEdgeReduction(), 3, "Devirt vs Sig edge reduction == 3");
    ASSERT_EQ(Report.devirtVsSigPct(), 60.0, "Devirt vs Sig pct == 60.0%");

    // Overall reduction (B1 -> B3): 9 - 2 = 7 edges (77.8%)
    ASSERT_EQ(Report.overallEdgeReduction(), 7, "Overall edge reduction == 7");
    ASSERT_TRUE(Report.overallPct() > 77.0 && Report.overallPct() < 78.0, "Overall pct ~ 77.8%");

    // Devirtualization stats check
    ASSERT_EQ(Report.devirtStats.sitesDevirtualized, 2, "Devirtualized 2 sites");
    ASSERT_EQ(Report.devirtStats.constIndexDevirtualized, 1, "1 const index");
    ASSERT_EQ(Report.devirtStats.singleSigDevirtualized, 1, "1 unique sig");

    // Test text dump output
    std::string textStr;
    raw_string_ostream textOS(textStr);
    Report.dumpText(textOS);
    ASSERT_TRUE(!textOS.str().empty(), "Text report generated");
    ASSERT_TRUE(textOS.str().find("INDIRECT CALL RESOLUTION REPORT") != std::string::npos, "Found report title");
    ASSERT_TRUE(textOS.str().find("Baseline 1") != std::string::npos, "Found Baseline 1");
    ASSERT_TRUE(textOS.str().find("Baseline 2") != std::string::npos, "Found Baseline 2");
    ASSERT_TRUE(textOS.str().find("Baseline 3") != std::string::npos, "Found Baseline 3");

    // Test JSON dump output
    std::string jsonStr;
    raw_string_ostream jsonOS(jsonStr);
    Report.dumpJSON(jsonOS);
    ASSERT_TRUE(!jsonOS.str().empty(), "JSON report generated");
    ASSERT_TRUE(jsonOS.str().find("\"baseline_1_all_of_table\"") != std::string::npos, "JSON has B1");
    ASSERT_TRUE(jsonOS.str().find("\"baseline_2_signature_only\"") != std::string::npos, "JSON has B2");
    ASSERT_TRUE(jsonOS.str().find("\"baseline_3_devirtualized\"") != std::string::npos, "JSON has B3");
    ASSERT_TRUE(jsonOS.str().find("\"overall_edge_reduction\": 7") != std::string::npos, "JSON has overall_edge_reduction");

    std::cout << "\nReport dump preview (3-Baseline):\n";
    Report.dumpText(outs());

    // --- Subtest: 4-Baseline Report with RHS Pruning (Stage 2) ---
    CallGraph B4 = B3;
    RHSPrunerStats RStats;
    RStats.indirectSitesAnalyzed = 1;
    RStats.candidateEdgesPruned = 1;
    RStats.sitesPruned = 1;
    RStats.newlyMonomorphicSites = 1;
    RStats.sitesDevirtualized = 1;
    RStats.castsInserted = 0;

    // In B4, remove F2 candidate from CallMultiSig and devirtualize to F1
    B4.removeCandidate(CallMultiSig, F2);
    B4.markDevirtualized(CallMultiSig, F1);

    ComparisonReport Rep4 = ReportGenerator::generate("test_report_module", B1, B2, B3, DStats, B4, RStats);
    ASSERT_TRUE(Rep4.hasBaseline4, "Report has Baseline 4 enabled");
    ASSERT_EQ(Rep4.b4Metrics.totalIndirectSites, 0, "B4 has 0 indirect sites");
    ASSERT_EQ(Rep4.b4Metrics.totalIndirectEdges, 0, "B4 has 0 indirect edges");
    ASSERT_EQ(Rep4.b4Metrics.directCallSites, 4, "B4 has 4 direct sites");
    ASSERT_EQ(Rep4.rhsVsDevirtEdgeReduction(), 2, "B3 -> B4 edge reduction == 2");
    ASSERT_EQ(Rep4.rhsVsDevirtPct(), 100.0, "B3 -> B4 reduction pct == 100%");
    ASSERT_EQ(Rep4.overallEdgeReduction(), 9, "Overall B1 -> B4 reduction == 9 edges");
    ASSERT_EQ(Rep4.overallPct(), 100.0, "Overall reduction pct == 100%");

    std::string text4;
    raw_string_ostream textOS4(text4);
    Rep4.dumpText(textOS4);
    ASSERT_TRUE(textOS4.str().find("Baseline 4") != std::string::npos, "Found Baseline 4 in text report");
    ASSERT_TRUE(textOS4.str().find("(RHS-Pruned)") != std::string::npos, "Found (RHS-Pruned) in text report");
    ASSERT_TRUE(textOS4.str().find("RHS Pruning vs Stage 1 Devirt") != std::string::npos, "Found RHS shrinkage line");

    std::string json4;
    raw_string_ostream jsonOS4(json4);
    Rep4.dumpJSON(jsonOS4);
    ASSERT_TRUE(jsonOS4.str().find("\"baseline_4_rhs_pruned\"") != std::string::npos, "Found B4 in JSON");
    ASSERT_TRUE(jsonOS4.str().find("\"rhs_pruning\"") != std::string::npos, "Found rhs_pruning in JSON");
    ASSERT_TRUE(jsonOS4.str().find("\"rhs_vs_devirt_edge_reduction\": 2") != std::string::npos, "Found rhs reduction in JSON");

    std::cout << "\nReport dump preview (4-Baseline with Stage 2 RHS):\n";
    Rep4.dumpText(outs());

    // --- Subtest: Stage 3 Taint Analysis Reporting ---
    Rep4.setTaintResults(/*total=*/1, /*cwe134=*/1, /*cwe369=*/0, /*cwe121=*/0, /*naiveTotal=*/2);
    ASSERT_TRUE(Rep4.hasTaint, "Report has Stage 3 Taint enabled");
    ASSERT_EQ(Rep4.taintTotalFindings, 1, "Taint total findings == 1");
    ASSERT_EQ(Rep4.taintNaiveFalsePositives, 1, "Naive false positives pruned == 1");

    std::string taintText;
    raw_string_ostream taintTextOS(taintText);
    Rep4.dumpText(taintTextOS);
    ASSERT_TRUE(taintTextOS.str().find("Stage 3 Interprocedural Taint Analysis") != std::string::npos, "Found Stage 3 in text report");
    ASSERT_TRUE(taintTextOS.str().find("False Positives Pruned by RHS") != std::string::npos, "Found FP pruned in text report");

    std::string taintJson;
    raw_string_ostream taintJsonOS(taintJson);
    Rep4.dumpJSON(taintJsonOS);
    ASSERT_TRUE(taintJsonOS.str().find("\"taint_analysis\"") != std::string::npos, "Found taint_analysis in JSON");
    ASSERT_TRUE(taintJsonOS.str().find("\"false_positives_pruned\": 1") != std::string::npos, "Found false_positives_pruned in JSON");

    std::cout << "\nAll ReportGenerator unit tests passed successfully!\n";
    return 0;
}
