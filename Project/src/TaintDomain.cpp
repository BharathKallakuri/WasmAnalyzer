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
    case TaintSourceKind::Socket:       return "Socket";
    case TaintSourceKind::Random:       return "Random";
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
    case SinkKind::IntegerOverflow:    return "IntegerOverflow";
    case SinkKind::IntegerUnderflow:   return "IntegerUnderflow";
    case SinkKind::NumericConversion:  return "NumericConversion";
    case SinkKind::BufferCopy:         return "BufferCopy";
    case SinkKind::BufferRead:         return "BufferRead";
    case SinkKind::PathTraversal:      return "PathTraversal";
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
    if (Name == "fgets" || Name == "__fgets_chk" || Name.startswith("fgets") || Name == "gets") {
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

    // Socket / network input
    if (Name == "recv" || Name == "recvfrom") {
        SrcOut = TaintSourceKind::Socket;
        DKOut = TaintDataKind::Buffer;
        return true;
    }

    // PRNG input (used in Juliet rand variants)
    if (Name == "rand" || Name == "RAND32") {
        SrcOut = TaintSourceKind::Random;
        DKOut = TaintDataKind::Scalar;
        return true;
    }

    return false;
}

void getTaintSourceOutputArgs(const llvm::CallBase *CB, std::vector<unsigned> &ArgIndicesOut) {
    ArgIndicesOut.clear();
    if (!CB) return;

    llvm::StringRef Name = getCalledFunctionName(CB);
    if (Name.empty()) return;

    // arg 0 is destination buffer
    if (Name == "fgets" || Name == "__fgets_chk" || Name.startswith("fgets") ||
        Name == "gets" || Name == "fread" || Name == "__fread_chk") {
        if (CB->arg_size() >= 1) {
            ArgIndicesOut.push_back(0);
        }
        return;
    }

    // arg 1 is destination buffer (arg 0 is fd / socket)
    if (Name == "read" || Name == "__read_chk" || Name == "recv" || Name == "recvfrom") {
        if (CB->arg_size() >= 2) {
            ArgIndicesOut.push_back(1);
        }
        return;
    }

    // scanf(fmt, ptr1, ...) -> args >= 1
    if (Name == "scanf" || Name == "__isoc99_scanf") {
        for (unsigned i = 1; i < CB->arg_size(); ++i) {
            ArgIndicesOut.push_back(i);
        }
        return;
    }

    // fscanf(stream, fmt, ptr1, ...) -> args >= 2
    if (Name == "fscanf" || Name == "__isoc99_fscanf") {
        for (unsigned i = 2; i < CB->arg_size(); ++i) {
            ArgIndicesOut.push_back(i);
        }
        return;
    }

    // getenv, getchar, getc, fgetc, rand, RAND32 return tainted values via return register only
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

    // 1. Arithmetic & Division instructions (CWE-369, CWE-190, CWE-191)
    if (const auto *BO = llvm::dyn_cast<llvm::BinaryOperator>(I)) {
        llvm::Instruction::BinaryOps Op = BO->getOpcode();
        if (Op == llvm::Instruction::SDiv || Op == llvm::Instruction::UDiv ||
            Op == llvm::Instruction::SRem || Op == llvm::Instruction::URem ||
            Op == llvm::Instruction::FDiv) {
            SinkOut = SinkKind::Divisor;
            SensitiveOpOut = BO->getOperand(1); // Divisor operand
            return true;
        }
        if (Op == llvm::Instruction::Sub) {
            SinkOut = SinkKind::IntegerUnderflow;
            SensitiveOpOut = BO->getOperand(0);
            return true;
        }
        if (Op == llvm::Instruction::Add) {
            // Clang lowers `x - k` to `add x, -k`
            const auto *C0 = llvm::dyn_cast<llvm::ConstantInt>(BO->getOperand(0));
            const auto *C1 = llvm::dyn_cast<llvm::ConstantInt>(BO->getOperand(1));
            if ((C1 && C1->isNegative()) || (C0 && C0->isNegative())) {
                SinkOut = SinkKind::IntegerUnderflow;
                SensitiveOpOut = C1 ? BO->getOperand(0) : BO->getOperand(1);
                return true;
            }
            SinkOut = SinkKind::IntegerOverflow;
            SensitiveOpOut = BO->getOperand(0);
            return true;
        }
        if (Op == llvm::Instruction::Mul) {
            SinkOut = SinkKind::IntegerOverflow;
            SensitiveOpOut = BO->getOperand(0);
            return true;
        }
    }

    // 2. Numeric conversions / casts (CWE-194, CWE-195, CWE-197)
    if (const auto *CI = llvm::dyn_cast<llvm::CastInst>(I)) {
        if (llvm::isa<llvm::SExtInst>(CI) || llvm::isa<llvm::ZExtInst>(CI) ||
            llvm::isa<llvm::TruncInst>(CI)) {
            SinkOut = SinkKind::NumericConversion;
            SensitiveOpOut = CI->getOperand(0);
            return true;
        }
    }

    // 3. Call-based sinks (CWE-134, CWE-78, CWE-23/36, CWE-121, CWE-194/195)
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
            } else if (Name == "system" || Name == "popen" || Name == "execl" ||
                       Name == "execlp" || Name == "execv" || Name == "execvp") {
                if (CB->arg_size() >= 1) {
                    SinkOut = SinkKind::CommandInjection;
                    SensitiveOpOut = CB->getArgOperand(0);
                    return true;
                }
            } else if (Name == "fopen" || Name == "open" || Name == "freopen" ||
                       Name == "remove" || Name == "unlink" || Name == "rename") {
                if (CB->arg_size() >= 1) {
                    SinkOut = SinkKind::PathTraversal;
                    SensitiveOpOut = CB->getArgOperand(0);
                    return true;
                }
            } else if (Name == "strcpy" || Name == "strcat" || Name == "strncpy" ||
                       Name == "strncat" || Name == "memcpy" || Name == "memmove" ||
                       Name.startswith("llvm.memcpy.") || Name.startswith("llvm.memmove.")) {
                if (CB->arg_size() >= 2) {
                    SinkOut = SinkKind::BufferCopy;
                    SensitiveOpOut = CB->getArgOperand(1);
                    return true;
                }
            } else if (Name == "malloc" || Name == "calloc") {
                if (CB->arg_size() >= 1) {
                    SinkOut = SinkKind::NumericConversion;
                    SensitiveOpOut = CB->getArgOperand(0);
                    return true;
                }
            } else if (Name == "realloc") {
                if (CB->arg_size() >= 2) {
                    SinkOut = SinkKind::NumericConversion;
                    SensitiveOpOut = CB->getArgOperand(1);
                    return true;
                }
            }
        }
    }

    // 4. Store instructions (CWE-121 / CWE-124 Stack Buffer Overflow / Underwrite)
    if (const auto *SI = llvm::dyn_cast<llvm::StoreInst>(I)) {
        SinkOut = SinkKind::StackStore;
        SensitiveOpOut = SI->getPointerOperand();
        return true;
    }

    // 5. Load instructions (CWE-126 / CWE-127 Buffer Over-read / Under-read)
    if (const auto *LI = llvm::dyn_cast<llvm::LoadInst>(I)) {
        SinkOut = SinkKind::BufferRead;
        SensitiveOpOut = LI->getPointerOperand();
        return true;
    }

    return false;
}

} // namespace wasm_analysis
