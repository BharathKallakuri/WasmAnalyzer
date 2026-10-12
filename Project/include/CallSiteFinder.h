#pragma once

#include "TableInfo.h"
#include "WasmSig.h"

#include <llvm/IR/Instructions.h>
#include <llvm/IR/Module.h>

#include <string>
#include <vector>

namespace wasm_analysis {

enum class CallKind {
    Direct,
    TableIndirect,
    Unresolved
};

const char *toString(CallKind Kind);

/// Information gathered about a call site.
struct CallSiteInfo {
    llvm::CallBase *callInst = nullptr;
    CallKind kind = CallKind::Unresolved;

    // For Direct calls:
    llvm::Function *directCallee = nullptr;

    // For TableIndirect calls:
    llvm::GlobalVariable *tableGlobal = nullptr;
    llvm::Value *indexValue = nullptr;
    bool hasConstantIndex = false;
    uint64_t constantIndex = 0;

    llvm::LoadInst *loadInst = nullptr;
    llvm::Instruction *gepInst = nullptr; // nullptr if GEP is inside ConstantExpr (Pattern B)

    // Expected signature at the call site (from the call instruction's FunctionType)
    WasmSig expectedSig;

    bool isDirect() const { return kind == CallKind::Direct; }
    bool isTableIndirect() const { return kind == CallKind::TableIndirect; }
    bool isUnresolved() const { return kind == CallKind::Unresolved; }
    llvm::Function *getCaller() const { return callInst ? callInst->getFunction() : nullptr; }

    /// Human-readable description of call site location (function and/or debug line).
    std::string getLocationString() const;
};

class CallSiteFinder {
public:
    /// Traverses all functions in the module and classifies every call site.
    static std::vector<CallSiteInfo> find(llvm::Module &M, const TableInfo &TI);

    /// Classifies all call sites within a specific function.
    static std::vector<CallSiteInfo> findInFunction(llvm::Function &F, const TableInfo &TI);

    /// Classifies a single call instruction.
    static CallSiteInfo classify(llvm::CallBase &CB, const TableInfo &TI);
};

} // namespace wasm_analysis
