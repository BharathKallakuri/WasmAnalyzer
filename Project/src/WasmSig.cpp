#include "WasmSig.h"
#include <llvm/IR/Module.h>
#include <sstream>

namespace wasm_analysis {

const char *toString(WasmValKind Kind) {
    switch (Kind) {
    case WasmValKind::I32:
        return "I32";
    case WasmValKind::I64:
        return "I64";
    case WasmValKind::F32:
        return "F32";
    case WasmValKind::F64:
        return "F64";
    case WasmValKind::Void:
        return "Void";
    case WasmValKind::Unknown:
    default:
        return "Unknown";
    }
}

WasmValKind normalizeType(llvm::Type *T, const llvm::DataLayout &DL) {
    if (!T)
        return WasmValKind::Unknown;
    if (T->isVoidTy())
        return WasmValKind::Void;

    if (T->isIntegerTy()) {
        unsigned bits = T->getIntegerBitWidth();
        if (bits <= 32)
            return WasmValKind::I32;
        if (bits == 64)
            return WasmValKind::I64;
        return WasmValKind::Unknown;
    }

    if (T->isPointerTy()) {
        // Query pointer width from datalayout (32-bit in wasm32, 64-bit in wasm64)
        unsigned ptrBits = DL.getPointerSizeInBits(T->getPointerAddressSpace());
        if (ptrBits <= 32)
            return WasmValKind::I32;
        if (ptrBits == 64)
            return WasmValKind::I64;
        return WasmValKind::I32;
    }

    if (T->isFloatTy())
        return WasmValKind::F32;
    if (T->isDoubleTy())
        return WasmValKind::F64;

    return WasmValKind::Unknown;
}

WasmSig WasmSig::fromFunctionType(llvm::FunctionType *FT,
                                  const llvm::DataLayout &DL) {
    WasmSig Sig;
    if (!FT)
        return Sig;

    Sig.returnType = normalizeType(FT->getReturnType(), DL);

    Sig.params.reserve(FT->getNumParams());
    for (unsigned i = 0; i < FT->getNumParams(); ++i) {
        Sig.params.push_back(normalizeType(FT->getParamType(i), DL));
    }

    return Sig;
}

WasmSig WasmSig::fromFunction(const llvm::Function &F) {
    const llvm::Module *M = F.getParent();
    if (M) {
        return fromFunctionType(F.getFunctionType(), M->getDataLayout());
    }
    llvm::DataLayout DefaultDL("");
    return fromFunctionType(F.getFunctionType(), DefaultDL);
}

std::string WasmSig::toString() const {
    std::ostringstream OSS;
    OSS << "(";
    for (size_t i = 0; i < params.size(); ++i) {
        if (i > 0)
            OSS << ", ";
        OSS << wasm_analysis::toString(params[i]);
    }
    OSS << ") -> " << wasm_analysis::toString(returnType);
    return OSS.str();
}

} // namespace wasm_analysis
