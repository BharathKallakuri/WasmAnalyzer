#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Verifier.h>
#include <llvm/IRReader/IRReader.h>
#include <llvm/Support/CommandLine.h>
#include <llvm/Support/InitLLVM.h>
#include <llvm/Support/SourceMgr.h>
#include <llvm/Support/raw_ostream.h>

#include "WasmSig.h"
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

    if (Verbose) {
        outs() << "\n--- Functions & Normalized Wasm Signatures ---\n";
        for (const Function &F : *M) {
            if (F.isDeclaration())
                continue;
            WasmSig Sig = WasmSig::fromFunction(F);
            outs() << "  " << F.getName() << ": " << Sig.toString() << "\n";
        }
    }

    outs() << "Status: Module parsed and verified successfully.\n";

    return 0;
}
