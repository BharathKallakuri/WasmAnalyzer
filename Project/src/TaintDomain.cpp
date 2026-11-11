#include "TaintDomain.h"

#include <llvm/IR/Constants.h>
#include <llvm/IR/Instructions.h>
#include <llvm/Support/raw_ostream.h>

namespace wasm_analysis {

const char *toString(TaintFactKind Kind) {
    switch (Kind) {
    case TaintFactKind::Zero:      return "Zero";
    case TaintFactKind::Register:  return "Register";
    case TaintFactKind::StackSlot: return "StackSlot";
    case TaintFactKind::Sentinel:  return "Sentinel";
    }
    return "Unknown";
}

const char *toString(TaintSourceKind Src) {
    switch (Src) {
    case TaintSourceKind::None:         return "None";
    case TaintSourceKind::Stdin:        return "Stdin";
    case TaintSourceKind::Argv:         return "Argv";
    case TaintSourceKind::File:         return "File";
    case TaintSourceKind::Environment:  return "Environment";
    case TaintSourceKind::GenericInput: return "GenericInput";
    }
    return "Unknown";
}

const char *toString(TaintDataKind DK) {
    switch (DK) {
    case TaintDataKind::Unknown: return "Unknown";
    case TaintDataKind::Buffer:  return "Buffer";
    case TaintDataKind::Scalar:  return "Scalar";
    case TaintDataKind::Pointer: return "Pointer";
    }
    return "Unknown";
}

const char *toString(SinkKind SK) {
    switch (SK) {
    case SinkKind::None:               return "None";
    case SinkKind::FormatString:       return "FormatString";
    case SinkKind::Divisor:            return "Divisor";
    case SinkKind::StackStore:         return "StackStore";
    case SinkKind::HeapStore:          return "HeapStore";
    case SinkKind::IndirectCallIndex:  return "IndirectCallIndex";
    case SinkKind::CommandInjection:   return "CommandInjection";
    }
    return "Unknown";
}

const char *toString(SanitizerKind SK) {
    switch (SK) {
    case SanitizerKind::None:          return "None";
    case SanitizerKind::FormatLiteral: return "FormatLiteral";
    case SanitizerKind::NonZeroGuard:  return "NonZeroGuard";
    case SanitizerKind::BoundsGuard:   return "BoundsGuard";
    }
    return "Unknown";
}

TaintFact TaintFact::getZero() {
    return TaintFact(TaintFactKind::Zero, nullptr, TaintSourceKind::None,
                     TaintDataKind::Unknown, nullptr, 0);
}

TaintFact TaintFact::createRegister(const llvm::Value *V, TaintSourceKind Src,
                                    const llvm::Instruction *SrcInst,
                                    TaintDataKind DK) {
    return TaintFact(TaintFactKind::Register, V, Src, DK, SrcInst, 0);
}

TaintFact TaintFact::createStackSlot(const llvm::Value *StackBase, int64_t Offset,
                                     TaintSourceKind Src,
                                     const llvm::Instruction *SrcInst,
                                     TaintDataKind DK) {
    // Domain bounding invariant: clamp offset to [-65536, 65536] to guarantee
    // a finite lattice domain in the IFDS solver
    if (Offset < -65536) Offset = -65536;
    if (Offset > 65536) Offset = 65536;
    return TaintFact(TaintFactKind::StackSlot, StackBase, Src, DK, SrcInst, Offset);
}

bool TaintFact::operator==(const TaintFact &O) const {
    return Kind == O.Kind && Val == O.Val && Source == O.Source &&
           DataKind == O.DataKind && StackOffset == O.StackOffset;
}

bool TaintFact::operator<(const TaintFact &O) const {
    if (Kind != O.Kind) return Kind < O.Kind;
    if (Val != O.Val) return Val < O.Val;
    if (Source != O.Source) return Source < O.Source;
    if (DataKind != O.DataKind) return DataKind < O.DataKind;
    return StackOffset < O.StackOffset;
}

std::string TaintFact::toString() const {
    std::string Str;
    llvm::raw_string_ostream OS(Str);
    print(OS);
    return OS.str();
}

void TaintFact::print(llvm::raw_ostream &OS) const {
    switch (Kind) {
    case TaintFactKind::Zero:
        OS << "TaintFact(0)";
        return;
    case TaintFactKind::Register:
        OS << "TaintFact(Reg: ";
        if (Val && Val->hasName()) {
            OS << "%" << Val->getName();
        } else if (Val) {
            OS << "<" << Val << ">";
        } else {
            OS << "null";
        }
        OS << ", Src: " << wasm_analysis::toString(Source)
           << ", Kind: " << wasm_analysis::toString(DataKind) << ")";
        return;
    case TaintFactKind::StackSlot:
        OS << "TaintFact(StackSlot[Offset=" << StackOffset << "], Src: "
           << wasm_analysis::toString(Source)
           << ", Kind: " << wasm_analysis::toString(DataKind) << ")";
        return;
    case TaintFactKind::Sentinel:
        OS << "TaintFact(Sentinel)";
        return;
    }
}

static llvm::StringRef getCalledFunctionName(const llvm::CallBase *CB) {
    if (const llvm::Function *F = CB->getCalledFunction()) {
        llvm::StringRef Name = F->getName();
        if (Name.startswith("$")) Name = Name.drop_front(1);
        return Name;
    }
    return "";
}

bool isTaintSource(const llvm::Instruction *I, TaintSourceKind &SrcOut, TaintDataKind &DKOut) {
    const auto *CB = llvm::dyn_cast<llvm::CallBase>(I);
    if (!CB) return false;

    llvm::StringRef Name = getCalledFunctionName(CB);
    if (Name.empty()) return false;

    // Standard input sources
    if (Name == "fgets" || Name == "__fgets_chk" || Name.startswith("fgets")) {
        SrcOut = TaintSourceKind::Stdin;
        DKOut = TaintDataKind::Buffer;
        return true;
    }
    if (Name == "fscanf" || Name == "__isoc99_fscanf" || Name == "scanf" ||
        Name == "__isoc99_scanf") {
        SrcOut = TaintSourceKind::Stdin;
        DKOut = TaintDataKind::Scalar;
        return true;
    }
    if (Name == "getchar" || Name == "getc" || Name == "fgetc") {
        SrcOut = TaintSourceKind::Stdin;
        DKOut = TaintDataKind::Scalar;
        return true;
    }
    if (Name == "read" || Name == "__read_chk") {
        SrcOut = TaintSourceKind::Stdin;
        DKOut = TaintDataKind::Buffer;
        return true;
    }

    // File input sources
    if (Name == "fread" || Name == "__fread_chk") {
        SrcOut = TaintSourceKind::File;
        DKOut = TaintDataKind::Buffer;
        return true;
    }

    // Environment variables
    if (Name == "getenv") {
        SrcOut = TaintSourceKind::Environment;
        DKOut = TaintDataKind::Buffer;
        return true;
    }

    return false;
}

bool isTaintConversion(const llvm::Instruction *I) {
    const auto *CB = llvm::dyn_cast<llvm::CallBase>(I);
    if (!CB) return false;

    llvm::StringRef Name = getCalledFunctionName(CB);
    if (Name.empty()) return false;

    if (Name == "atoi" || Name == "atol" || Name == "atoll" ||
        Name == "strtol" || Name == "strtoul" || Name == "strtoll" ||
        Name == "strtoull") {
        return true;
    }
    return false;
}

bool isSinkInstruction(const llvm::Instruction *I, SinkKind &SinkOut,
                        const llvm::Value *&SensitiveOpOut) {
    SinkOut = SinkKind::None;
    SensitiveOpOut = nullptr;

    // 1. Division / Modulo instructions (CWE-369)
    if (const auto *BO = llvm::dyn_cast<llvm::BinaryOperator>(I)) {
        llvm::Instruction::BinaryOps Op = BO->getOpcode();
        if (Op == llvm::Instruction::SDiv || Op == llvm::Instruction::UDiv ||
            Op == llvm::Instruction::SRem || Op == llvm::Instruction::URem) {
            SinkOut = SinkKind::Divisor;
            SensitiveOpOut = BO->getOperand(1); // Divisor operand
            return true;
        }
    }

    // 2. Call-based sinks (CWE-134, CWE-78)
    if (const auto *CB = llvm::dyn_cast<llvm::CallBase>(I)) {
        llvm::StringRef Name = getCalledFunctionName(CB);
        if (!Name.empty()) {
            if (Name == "printf" || Name == "vprintf") {
                if (CB->arg_size() >= 1) {
                    SinkOut = SinkKind::FormatString;
                    SensitiveOpOut = CB->getArgOperand(0);
                    return true;
                }
            } else if (Name == "fprintf" || Name == "vfprintf" || Name == "dprintf") {
                if (CB->arg_size() >= 2) {
                    SinkOut = SinkKind::FormatString;
                    SensitiveOpOut = CB->getArgOperand(1);
                    return true;
                }
            } else if (Name == "snprintf" || Name == "vsnprintf") {
                if (CB->arg_size() >= 3) {
                    SinkOut = SinkKind::FormatString;
                    SensitiveOpOut = CB->getArgOperand(2);
                    return true;
                }
            } else if (Name == "system" || Name == "popen") {
                if (CB->arg_size() >= 1) {
                    SinkOut = SinkKind::CommandInjection;
                    SensitiveOpOut = CB->getArgOperand(0);
                    return true;
                }
            }
        }
    }

    // 3. Store instructions (CWE-121 Stack Buffer Overflow)
    if (const auto *SI = llvm::dyn_cast<llvm::StoreInst>(I)) {
        SinkOut = SinkKind::StackStore;
        SensitiveOpOut = SI->getPointerOperand();
        return true;
    }

    return false;
}

} // namespace wasm_analysis
