#pragma once

#include <llvm/IR/DataLayout.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/Type.h>

#include <string>
#include <tuple>
#include <vector>

namespace wasm_analysis {

enum class WasmValKind {
    I32,
    I64,
    F32,
    F64,
    Void,
    Unknown
};

const char *toString(WasmValKind Kind);

/// Normalizes an LLVM type into a WebAssembly value type kind.
/// In Wasm32:
/// - Integers 1-32 bits (i1, i8, i16, i32) and 32-bit pointer types map to I32.
/// - 64-bit integers and 64-bit pointers map to I64.
/// - float maps to F32, double maps to F64.
/// - void maps to Void.
WasmValKind normalizeType(llvm::Type *T, const llvm::DataLayout &DL);

/// Represents a normalized WebAssembly function signature.
struct WasmSig {
    std::vector<WasmValKind> params;
    WasmValKind returnType = WasmValKind::Void;

    WasmSig() = default;
    WasmSig(std::vector<WasmValKind> Params, WasmValKind RetTy)
        : params(std::move(Params)), returnType(RetTy) {}

    /// Construct normalized signature from an LLVM FunctionType.
    static WasmSig fromFunctionType(llvm::FunctionType *FT,
                                    const llvm::DataLayout &DL);

    /// Construct normalized signature from an LLVM Function.
    static WasmSig fromFunction(const llvm::Function &F);

    /// Returns true if all parameter types and return type were successfully resolved
    /// to known WebAssembly kinds.
    bool isValid() const {
        if (returnType == WasmValKind::Unknown)
            return false;
        for (WasmValKind P : params) {
            if (P == WasmValKind::Unknown)
                return false;
        }
        return true;
    }

    /// Checks if this signature matches another signature structurally:
    /// - Both signatures must be valid (no Unknown kinds).
    /// - Exact parameter count must match.
    /// - Return status must match.
    /// - Every parameter kind must match 1:1.
    bool matches(const WasmSig &Other) const {
        if (!isValid() || !Other.isValid())
            return false;
        return *this == Other;
    }

    bool operator==(const WasmSig &Other) const {
        return returnType == Other.returnType && params == Other.params;
    }

    bool operator!=(const WasmSig &Other) const {
        return !(*this == Other);
    }

    bool operator<(const WasmSig &Other) const {
        return std::tie(returnType, params) < std::tie(Other.returnType, Other.params);
    }

    /// Formats signature as human-readable string, e.g. "(I32, I32) -> I32" or "() -> Void".
    std::string toString() const;
};

} // namespace wasm_analysis
