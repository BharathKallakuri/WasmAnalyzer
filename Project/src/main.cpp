#include "CallGraph.h"
#include "CallSiteFinder.h"
#include "SigAnalysis.h"
#include "TableInfo.h"
#include "WasmSig.h"
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Verifier.h>
#include <llvm/IRReader/IRReader.h>
#include <llvm/Support/CommandLine.h>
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

static cl::opt<bool> Verbose(
    "v", cl::desc("Enable verbose logging"),
    cl::init(false), cl::cat(ICallResolveCat));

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

    // Build signature-filtered CallGraph
    CallGraph CG = CallGraph::buildSignatureFiltered(*M, Table);

    // Run SigAnalysis Pass (refines constant index and unique signatures)
    SigAnalysisResult SigRes = SigAnalysis::run(*M, Table, CG);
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

    outs() << "\n";
    CG.dumpSummary(outs());

    if (!DotFilename.empty()) {
        if (CG.writeDOT(DotFilename)) {
            outs() << "Wrote CallGraph DOT to: " << DotFilename << "\n";
        } else {
            errs() << "Error: failed to write DOT to " << DotFilename << "\n";
        }
    }

    if (!JsonFilename.empty()) {
        if (CG.writeJSON(JsonFilename, M->getModuleIdentifier())) {
            outs() << "Wrote CallGraph JSON to: " << JsonFilename << "\n";
        } else {
            errs() << "Error: failed to write JSON to " << JsonFilename << "\n";
        }
    }

    outs() << "\nStatus: Module parsed and analyzed successfully.\n";

    return 0;
}
