#include "TypeDomain.h"

#include <llvm/IR/Constants.h>
#include <llvm/IR/Instructions.h>
#include <sstream>

namespace wasm_analysis {

const char *toString(FactKind Kind) {
    switch (Kind) {
    case FactKind::Zero:
        return "Zero";
    case FactKind::Index:
        return "Index";
    case FactKind::TypeKind:
        return "TypeKind";
    case FactKind::StackSlotIndex:
        return "StackSlotIndex";
    case FactKind::Sentinel:
        return "Sentinel";
    }
    return "Unknown";
}

const char *toString(TypeKind TK) {
    switch (TK) {
    case TypeKind::Unknown:
        return "Unknown";
    case TypeKind::ScalarInt:
        return "ScalarInt";
    case TypeKind::PtrStack:
        return "PtrStack";
    case TypeKind::PtrGlobal:
        return "PtrGlobal";
    case TypeKind::PtrHeap:
        return "PtrHeap";
    case TypeKind::NullPtr:
        return "NullPtr";
    }
    return "Unknown";
}

Fact Fact::getZero() {
    return Fact(FactKind::Zero, nullptr, 0);
}

Fact Fact::createIndex(const llvm::Value *V, int64_t Slot) {
    return Fact(FactKind::Index, V, Slot);
}

Fact Fact::createType(const llvm::Value *V, TypeKind TK) {
    return Fact(FactKind::TypeKind, V, static_cast<int64_t>(TK));
}

bool Fact::operator==(const Fact &Other) const {
    if (Kind != Other.Kind) {
        return false;
    }
    if (Kind == FactKind::Zero) {
        return true;
    }
    return Val == Other.Val && RawData == Other.RawData;
}

bool Fact::operator<(const Fact &Other) const {
    if (Kind != Other.Kind) {
        return Kind < Other.Kind;
    }
    if (Kind == FactKind::Zero) {
        return false;
    }
    if (Val != Other.Val) {
        return Val < Other.Val;
    }
    return RawData < Other.RawData;
}

std::string Fact::toString() const {
    if (isZero()) {
        return "Fact(0)";
    }
    std::string Str;
    llvm::raw_string_ostream OS(Str);
    print(OS);
    return OS.str();
}

void Fact::print(llvm::raw_ostream &OS) const {
    if (isZero()) {
        OS << "Fact(0)";
        return;
    }
    if (isIndex()) {
        OS << "Fact(Index, ";
        if (Val) {
            if (Val->hasName()) {
                OS << "%" << Val->getName();
            } else {
                OS << "<anon>";
            }
        } else {
            OS << "null";
        }
        OS << " = " << RawData << ")";
        return;
    }
    if (isTypeKind()) {
        OS << "Fact(Type, ";
        if (Val) {
            if (Val->hasName()) {
                OS << "%" << Val->getName();
            } else {
                OS << "<anon>";
            }
        } else {
            OS << "null";
        }
        OS << " = " << wasm_analysis::toString(getTypeKind()) << ")";
        return;
    }
    if (isStackSlotIndex()) {
        OS << "Fact(StackSlotIndex, Offset=" << getStackOffset() << ", Slot=" << getIndex() << ")";
        return;
    }
    OS << "Fact(Sentinel)";
}

bool isTypeCompatible(TypeKind ArgKind, const llvm::Type *ParamTy) {
    if (ArgKind == TypeKind::Unknown || !ParamTy) {
        return true;
    }

    if (ParamTy->isPointerTy()) {
        // Scalar integer is incompatible with pointer parameter
        if (ArgKind == TypeKind::ScalarInt) {
            return false;
        }
        return true;
    }

    if (ParamTy->isIntegerTy()) {
        // Integers can hold scalar counts or pointer addresses in Wasm
        return true;
    }

    if (ParamTy->isFloatingPointTy()) {
        // Pointers cannot be passed to floating point arguments
        if (ArgKind == TypeKind::PtrStack || ArgKind == TypeKind::PtrGlobal ||
            ArgKind == TypeKind::PtrHeap || ArgKind == TypeKind::NullPtr) {
            return false;
        }
        return true;
    }

    return true;
}

TypeKind classifyTypeKind(const llvm::Value *V) {
    if (!V) return TypeKind::Unknown;

    if (llvm::isa<llvm::AllocaInst>(V)) {
        return TypeKind::PtrStack;
    }
    if (llvm::isa<llvm::GlobalVariable>(V)) {
        return TypeKind::PtrGlobal;
    }
    if (llvm::isa<llvm::ConstantPointerNull>(V)) {
        return TypeKind::NullPtr;
    }

    if (const auto *PTI = llvm::dyn_cast<llvm::PtrToIntInst>(V)) {
        TypeKind OpKind = classifyTypeKind(PTI->getOperand(0));
        if (OpKind != TypeKind::Unknown) {
            return OpKind;
        }
    }

    if (const auto *GEP = llvm::dyn_cast<llvm::GetElementPtrInst>(V)) {
        return classifyTypeKind(GEP->getPointerOperand());
    }

    if (const auto *BC = llvm::dyn_cast<llvm::BitCastInst>(V)) {
        return classifyTypeKind(BC->getOperand(0));
    }

    if (const auto *ITP = llvm::dyn_cast<llvm::IntToPtrInst>(V)) {
        TypeKind OpKind = classifyTypeKind(ITP->getOperand(0));
        if (OpKind != TypeKind::Unknown) {
            return OpKind;
        }
    }

    if (llvm::isa<llvm::ConstantInt>(V)) {
        return TypeKind::ScalarInt;
    }

    return TypeKind::Unknown;
}

} // namespace wasm_analysis
