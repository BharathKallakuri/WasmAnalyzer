#include "CallGraph.h"
#include "CallSiteFinder.h"
#include "Devirtualize.h"
#include "ICFG.h"
#include "RHSPruner.h"
#include "Report.h"
#include "SigAnalysis.h"
#include "TableInfo.h"
#include "TaintChecker.h"
#include "TaintDomain.h"
#include "TaintFlowFunctions.h"
#include "TaintSolver.h"
#include "WasmSig.h"
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Verifier.h>
#include <llvm/IRReader/IRReader.h>
#include <llvm/Support/CommandLine.h>
#include <llvm/Support/FileSystem.h>
#include <llvm/Support/InitLLVM.h>
#include <llvm/Support/SourceMgr.h>
#include <llvm/Support/raw_ostream.h>
#include <iostream>

using namespace llvm;
using namespace wasm_analysis;

static cl::OptionCategory ICallResolveCat("icall-resolve Options",
                                          "Options for WebAssembly indirect call resolution.");

static cl::opt<std::string> InputFilename(
    cl::Positional, cl::desc("<input .ll/.bc file>"),
    cl::Required, cl::cat(ICallResolveCat));

static cl::opt<std::string> OutputFilename(
    "o", cl::desc("Output file for modified LLVM IR"),
    cl::value_desc("filename"), cl::Optional, cl::cat(ICallResolveCat));

static cl::opt<std::string> DotFilename(
    "dot", cl::desc("Output call graph to Graphviz DOT file"),
    cl::value_desc("filename"), cl::Optional, cl::cat(ICallResolveCat));

static cl::opt<std::string> JsonFilename(
    "json", cl::desc("Output call graph metrics to JSON file"),
    cl::value_desc("filename"), cl::Optional, cl::cat(ICallResolveCat));

static cl::opt<std::string> ReportJsonFilename(
    "report-json", cl::desc("Output 3-baseline comparison report to JSON file"),
    cl::value_desc("filename"), cl::Optional, cl::cat(ICallResolveCat));

static cl::opt<bool> PrintReport(
    "report", cl::desc("Print comparative 3-baseline report table"),
    cl::init(true), cl::cat(ICallResolveCat));

static cl::opt<bool> EnableRHS(
    "rhs", cl::desc("Enable Stage 2 Reps-Horwitz-Sagiv (RHS) interprocedural pruning pass"),
    cl::init(false), cl::cat(ICallResolveCat));

static cl::opt<bool> NoDevirt(
    "no-devirt", cl::desc("Disable LLVM IR devirtualization transform"),
    cl::init(false), cl::cat(ICallResolveCat));

static cl::opt<bool> Verbose(
    "v", cl::desc("Enable verbose logging"),
    cl::init(false), cl::cat(ICallResolveCat));

static cl::opt<bool> EnableTaint(
    "taint", cl::desc("Enable Stage 3 Interprocedural Taint Analysis using CallGraph"),
    cl::init(false), cl::cat(ICallResolveCat));

static cl::opt<bool> TaintNaive(
    "taint-naive", cl::desc("Run taint analysis over unpruned CallGraph (Baseline 2) for comparative benchmarking"),
    cl::init(false), cl::cat(ICallResolveCat));

static cl::opt<std::string> TaintJsonFilename(
    "taint-json", cl::desc("Output security vulnerability findings to JSON file"),
    cl::value_desc("filename"), cl::Optional, cl::cat(ICallResolveCat));

int main(int argc, char **argv) {
    InitLLVM X(argc, argv);
    cl::HideUnrelatedOptions(ICallResolveCat);
    cl::ParseCommandLineOptions(argc, argv, "icall-resolve: Wasm Indirect Call Resolver\n");

    LLVMContext Context;
    SMDiagnostic Err;

    // Load IR module
    std::unique_ptr<Module> M = parseIRFile(InputFilename, Err, Context);
    if (!M) {
        Err.print(argv[0], errs());
        return 1;
    }

    // Verify module integrity
    if (verifyModule(*M, &errs())) {
        errs() << "Error: Input module fails verification!\n";
        return 1;
    }

    outs() << "=== icall-resolve ===\n";
    outs() << "Loaded module:      " << M->getModuleIdentifier() << "\n";
    outs() << "Target triple:      " << M->getTargetTriple() << "\n";
    outs() << "Data layout:        " << M->getDataLayoutStr() << "\n";

    // Gather initial statistics
    unsigned FuncCount = 0;
    unsigned InstCount = 0;
    for (const Function &F : *M) {
        FuncCount++;
        for (const BasicBlock &BB : F) {
            InstCount += BB.size();
        }
    }

    unsigned GlobalCount =
        std::distance(M->global_begin(), M->global_end());

    outs() << "Functions:          " << FuncCount << "\n";
    outs() << "Global variables:   " << GlobalCount << "\n";
    outs() << "Total instructions: " << InstCount << "\n";

    // Parse TableInfo
    TableInfo Table = TableInfo::parse(*M);
    if (Table.isValid()) {
        outs() << "Function Table:     @" << Table.getName()
               << " (" << Table.size() << " slots, "
               << (Table.isMutable() ? "MUTABLE" : "immutable") << ")\n";
        if (Table.isMutable()) {
            outs() << "  Mutability note:  " << Table.getMutabilityReason() << "\n";
        }
    } else {
        outs() << "Function Table:     none\n";
    }

    // Find and classify all call sites
    std::vector<CallSiteInfo> CallSites = CallSiteFinder::find(*M, Table);
    unsigned DirectCount = 0;
    unsigned TableIndirectCount = 0;
    unsigned ConstIndexCount = 0;
    unsigned UnresolvedCount = 0;

    for (const CallSiteInfo &CSI : CallSites) {
        if (CSI.isDirect()) {
            DirectCount++;
        } else if (CSI.isTableIndirect()) {
            TableIndirectCount++;
            if (CSI.hasConstantIndex)
                ConstIndexCount++;
        } else {
            UnresolvedCount++;
        }
    }

    outs() << "Call sites found:   " << CallSites.size() << "\n";
    outs() << "  Direct calls:     " << DirectCount << "\n";
    outs() << "  Table-indirect:   " << TableIndirectCount
           << " (" << ConstIndexCount << " constant index, "
           << (TableIndirectCount - ConstIndexCount) << " variable index)\n";
    outs() << "  Unresolved calls: " << UnresolvedCount << "\n";

    if (Verbose) {
        if (Table.isValid()) {
            outs() << "\n--- Table Slots (@" << Table.getName() << ") ---\n";
            for (size_t i = 0; i < Table.size(); ++i) {
                const TableSlot *S = Table.getSlot(i);
                if (S->isNull()) {
                    outs() << "  [" << i << "] (null)\n";
                } else {
                    outs() << "  [" << i << "] @" << S->func->getName()
                           << ": " << S->sig.toString() << "\n";
                }
            }
        }

        if (!CallSites.empty()) {
            outs() << "\n--- Call Sites Detail ---\n";
            for (size_t i = 0; i < CallSites.size(); ++i) {
                const CallSiteInfo &CSI = CallSites[i];
                outs() << "  #" << i << " in " << CSI.getLocationString() << ": ["
                       << toString(CSI.kind) << "] sig=" << CSI.expectedSig.toString();
                if (CSI.isDirect()) {
                    outs() << " -> @" << CSI.directCallee->getName();
                } else if (CSI.isTableIndirect()) {
                    if (CSI.hasConstantIndex) {
                        outs() << " (constant index " << CSI.constantIndex << ")";
                    } else {
                        outs() << " (variable index)";
                    }
                }
                outs() << "\n";
            }
        }

        outs() << "\n--- Functions & Normalized Wasm Signatures ---\n";
        for (const Function &F : *M) {
            if (F.isDeclaration())
                continue;
            WasmSig Sig = WasmSig::fromFunction(F);
            outs() << "  " << F.getName() << ": " << Sig.toString() << "\n";
        }
    }

    // Build Baseline 1: All-of-Table
    CallGraph B1 = CallGraph::buildAllOfTable(*M, Table);

    // Build Baseline 2: Signature-Filtered
    CallGraph B2 = CallGraph::buildSignatureFiltered(*M, Table);

    // Build Baseline 3: Final Devirtualized
    CallGraph B3 = B2;

    // Run SigAnalysis Pass (refines constant index and unique signatures on B3)
    SigAnalysisResult SigRes = SigAnalysis::run(*M, Table, B3);
    outs() << "\n";
    SigRes.dumpSummary(outs());

    if (Verbose) {
        outs() << "\n--- Call Site Resolution Details ---\n";
        for (size_t i = 0; i < SigRes.resolutions.size(); ++i) {
            const auto &Res = SigRes.resolutions[i];
            outs() << "  #" << i << " [" << toString(Res.category) << "]: "
                   << Res.reason << "\n";
        }
    }

    // Devirtualize single-target indirect calls (unless disabled)
    DevirtualizeStats DevirtStats;
    if (!NoDevirt) {
        DevirtStats = Devirtualizer::run(*M, SigRes, B3);
        outs() << "\n";
        DevirtStats.dump(outs());
    }

    outs() << "\n";
    B3.dumpSummary(outs());

    // Stage 2: RHS Interprocedural Pruning (Baseline 4)
    CallGraph B4 = B3;
    RHSPrunerStats RHSStats;
    if (EnableRHS) {
        outs() << "\n=== Stage 2: Reps-Horwitz-Sagiv (RHS) Interprocedural Pruning ===\n";
        RHSStats = RHSPruner::run(*M, B4, Table, /*Devirtualize=*/!NoDevirt);
        outs() << "\n";
        RHSStats.dump(outs());
        outs() << "\n";
        B4.dumpSummary(outs());
    }

    // Generate Comparative Report
    ComparisonReport Rep = EnableRHS ?
        ReportGenerator::generate(M->getModuleIdentifier(), B1, B2, B3, DevirtStats, B4, RHSStats) :
        ReportGenerator::generate(M->getModuleIdentifier(), B1, B2, B3, DevirtStats);

    const CallGraph &FinalCG = EnableRHS ? B4 : B3;

    // Stage 3: Interprocedural Taint Analysis
    if (EnableTaint || TaintNaive) {
        outs() << "\n=== Stage 3: Interprocedural Taint Analysis ===\n";
        const CallGraph &SelectedCG = TaintNaive ? B2 : FinalCG;
        outs() << "Target Call Graph:  " << (TaintNaive ? "Baseline 2 (Signature-Filtered Naive)" :
                                             (EnableRHS ? "Baseline 4 (Stage 2 RHS-Pruned Refined)" : "Baseline 3 (Devirtualized)")) << "\n";
        ICFG G(*M, SelectedCG);
        TaintFlowFunctions TFF(*M, G);
        TaintSolver TS(*M, G, TFF);
        TS.solve();

        TaintChecker Checker(*M, TS, SelectedCG);
        Checker.checkAll();
        outs() << "\n";
        Checker.dumpFindings(outs());

        unsigned C134 = 0, C369 = 0, C121 = 0;
        for (const auto &F : Checker.getFindings()) {
            if (F.cweId == "CWE-134") C134++;
            else if (F.cweId == "CWE-369") C369++;
            else if (F.cweId == "CWE-121") C121++;
        }

        unsigned NaiveTotal = 0;
        if (EnableTaint && EnableRHS) {
            // Run on naive B2 to quantify False Positive reduction
            ICFG NaiveG(*M, B2);
            TaintFlowFunctions NaiveTFF(*M, NaiveG);
            TaintSolver NaiveTS(*M, NaiveG, NaiveTFF);
            NaiveTS.solve();
            TaintChecker NaiveChecker(*M, NaiveTS, B2);
            NaiveChecker.checkAll();
            NaiveTotal = NaiveChecker.getNumFindings();
        }

        Rep.setTaintResults(Checker.getNumFindings(), C134, C369, C121, NaiveTotal);

        if (!TaintJsonFilename.empty()) {
            if (Checker.writeJSON(TaintJsonFilename)) {
                outs() << "Wrote taint vulnerability JSON to: " << TaintJsonFilename << "\n";
            } else {
                errs() << "Error: failed to write taint JSON to " << TaintJsonFilename << "\n";
            }
        }
    }

    if (PrintReport) {
        outs() << "\n";
        Rep.dumpText(outs());
    }

    if (!ReportJsonFilename.empty()) {
        if (Rep.writeJSON(ReportJsonFilename)) {
            outs() << "Wrote comparison report JSON to: " << ReportJsonFilename << "\n";
        } else {
            errs() << "Error: failed to write report JSON to " << ReportJsonFilename << "\n";
        }
    }

    if (!DotFilename.empty()) {
        if (FinalCG.writeDOT(DotFilename)) {
            outs() << "Wrote CallGraph DOT to: " << DotFilename << "\n";
        } else {
            errs() << "Error: failed to write DOT to " << DotFilename << "\n";
        }
    }

    if (!JsonFilename.empty()) {
        if (FinalCG.writeJSON(JsonFilename, M->getModuleIdentifier())) {
            outs() << "Wrote CallGraph JSON to: " << JsonFilename << "\n";
        } else {
            errs() << "Error: failed to write JSON to " << JsonFilename << "\n";
        }
    }

    if (!OutputFilename.empty()) {
        if (verifyModule(*M, &errs())) {
            errs() << "Error: Transformed module failed LLVM verification!\n";
            return 1;
        }
        std::error_code EC;
        raw_fd_ostream Out(OutputFilename, EC, sys::fs::OF_Text);
        if (EC) {
            errs() << "Error: Failed to open output file " << OutputFilename << ": " << EC.message() << "\n";
            return 1;
        }
        M->print(Out, nullptr);
        outs() << "Wrote devirtualized IR to: " << OutputFilename << "\n";
    }

    outs() << "\nStatus: Module parsed, analyzed, and devirtualized successfully.\n";

    return 0;
}
