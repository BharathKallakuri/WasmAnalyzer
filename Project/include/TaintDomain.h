#ifndef WASM_ANALYSIS_TAINTDOMAIN_H
#define WASM_ANALYSIS_TAINTDOMAIN_H

#include <llvm/ADT/DenseMapInfo.h>
#include <llvm/ADT/Hashing.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/Instruction.h>
#include <llvm/IR/Instructions.h>
#include <llvm/IR/Value.h>
#include <llvm/Support/raw_ostream.h>

#include <cstdint>
#include <ostream>
#include <set>
#include <string>
#include <vector>

namespace wasm_analysis {

/// Identifies the kind of taint fact in the IFDS domain D_Taint.
enum class TaintFactKind : uint8_t {
    Zero,       /// Special tautological zero fact (Λ / 0) seeding path reachability.
    Register,   /// An SSA register (llvm::Value*) holds tainted data.
    StackSlot,  /// A byte offset relative to the stack frame base holds tainted data.
    Sentinel    /// Internal marker for DenseMap empty/tombstone keys.
};

const char *toString(TaintFactKind Kind);

/// Origin source where tainted data entered the program.
enum class TaintSourceKind : uint8_t {
    None,        /// No source (e.g. for Zero fact).
    Stdin,       /// Standard input (fgets, fscanf, scanf, gets, getchar, read).
    Argv,        /// Command-line argument inputs.
    File,        /// File read (fread, fgetc).
    Environment, /// Environment variable (getenv).
    Socket,      /// Network/socket input (recv, recvfrom).
    Random,      /// Unconstrained PRNG input (rand, RAND32).
    GenericInput /// Generic external / unconstrained input.
};

const char *toString(TaintSourceKind Src);

/// Classification of the tainted data type.
enum class TaintDataKind : uint8_t {
    Unknown,
    Buffer,      /// Byte array / string (e.g. raw buffer from fgets).
    Scalar,      /// Integer / numeric scalar (e.g. parsed integer from atoi).
    Pointer      /// Address / pointer value.
};

const char *toString(TaintDataKind DK);

/// Security sink categories tracked for vulnerability classification.
enum class SinkKind : uint8_t {
    None,
    FormatString,       /// Format argument of printf, vprintf, snprintf (CWE-134).
    Divisor,            /// Divisor operand of sdiv, udiv, srem, urem, fdiv (CWE-369).
    StackStore,         /// Store to stack frame buffer with tainted offset (CWE-121 / CWE-124).
    HeapStore,          /// Store to heap-allocated buffer with tainted offset (CWE-122).
    IndirectCallIndex,  /// Table slot index of call_indirect (CFI / table tampering).
    CommandInjection,   /// Command argument of system, popen, exec* (CWE-78).
    IntegerOverflow,    /// Arithmetic add/mul with tainted scalar (CWE-190).
    IntegerUnderflow,   /// Arithmetic sub (or add negative) with tainted scalar (CWE-191).
    NumericConversion,  /// Sign/truncation cast or size argument (CWE-194 / CWE-195 / CWE-197).
    BufferCopy,         /// String/memory copy calls strcpy, strcat, memcpy, etc. (CWE-121).
    BufferRead,         /// Load from pointer/index offset (CWE-126 / CWE-127).
    PathTraversal       /// File path argument of fopen, open, etc. (CWE-23 / CWE-36).
};

const char *toString(SinkKind SK);

/// Kinds of sanitizers that neutralize or validate taint.
enum class SanitizerKind : uint8_t {
    None,
    FormatLiteral,      /// Format argument points to a constant string literal.
    NonZeroGuard,       /// Tested against zero via icmp eq/ne 0.
    BoundsGuard         /// Tested against upper/lower bounds via icmp slt/sle/ugt/uge/sgt.
};

const char *toString(SanitizerKind SK);

/// Represents an individual dataflow fact d ∈ D_Taint ∪ {0} in the IFDS taint solver.
class TaintFact {
public:
    TaintFact()
        : Kind(TaintFactKind::Zero), Val(nullptr), Source(TaintSourceKind::None),
          DataKind(TaintDataKind::Unknown), SourceInst(nullptr), StackOffset(0) {}

    TaintFactKind getKind() const { return Kind; }
    const llvm::Value *getValue() const { return Val; }
    TaintSourceKind getSource() const { return Source; }
    TaintDataKind getDataKind() const { return DataKind; }
    const llvm::Instruction *getSourceInst() const { return SourceInst; }
    int64_t getStackOffset() const { return StackOffset; }

    bool isZero() const { return Kind == TaintFactKind::Zero; }
    bool isRegister() const { return Kind == TaintFactKind::Register; }
    bool isStackSlot() const { return Kind == TaintFactKind::StackSlot; }

    /// Factory methods
    static TaintFact getZero();
    static TaintFact createRegister(const llvm::Value *V, TaintSourceKind Src,
                                    const llvm::Instruction *SrcInst = nullptr,
                                    TaintDataKind DK = TaintDataKind::Unknown);
    static TaintFact createStackSlot(const llvm::Value *StackBase, int64_t Offset,
                                     TaintSourceKind Src,
                                     const llvm::Instruction *SrcInst = nullptr,
                                     TaintDataKind DK = TaintDataKind::Unknown);

    /// Relational operators for set and map ordering
    bool operator==(const TaintFact &O) const;
    bool operator!=(const TaintFact &O) const { return !(*this == O); }
    bool operator<(const TaintFact &O) const;

    /// String representation & debugging
    std::string toString() const;
    void print(llvm::raw_ostream &OS) const;

    /// LLVM DenseMapInfo sentinels
    static TaintFact getEmptyKey() {
        TaintFact F;
        F.Kind = TaintFactKind::Sentinel;
        F.Val = reinterpret_cast<const llvm::Value *>(-1);
        F.StackOffset = -1;
        return F;
    }
    static TaintFact getTombstoneKey() {
        TaintFact F;
        F.Kind = TaintFactKind::Sentinel;
        F.Val = reinterpret_cast<const llvm::Value *>(-2);
        F.StackOffset = -2;
        return F;
    }

private:
    TaintFact(TaintFactKind K, const llvm::Value *V, TaintSourceKind Src,
              TaintDataKind DK, const llvm::Instruction *SrcInst, int64_t Offset)
        : Kind(K), Val(V), Source(Src), DataKind(DK), SourceInst(SrcInst),
          StackOffset(Offset) {}

    TaintFactKind Kind;
    const llvm::Value *Val;
    TaintSourceKind Source;
    TaintDataKind DataKind;
    const llvm::Instruction *SourceInst;
    int64_t StackOffset;
};

using TaintFactSet = std::set<TaintFact>;

/// Instruction classification helpers
bool isTaintSource(const llvm::Instruction *I, TaintSourceKind &SrcOut, TaintDataKind &DKOut);
void getTaintSourceOutputArgs(const llvm::CallBase *CB, std::vector<unsigned> &ArgIndicesOut);
bool isTaintConversion(const llvm::Instruction *I);
bool isSinkInstruction(const llvm::Instruction *I, SinkKind &SinkOut, const llvm::Value *&SensitiveOpOut);

inline std::ostream &operator<<(std::ostream &OS, const TaintFact &F) {
    OS << F.toString();
    return OS;
}

inline std::ostream &operator<<(std::ostream &OS, SinkKind SK) {
    OS << toString(SK);
    return OS;
}

} // namespace wasm_analysis

namespace llvm {
template <>
struct DenseMapInfo<wasm_analysis::TaintFact> {
    static inline wasm_analysis::TaintFact getEmptyKey() {
        return wasm_analysis::TaintFact::getEmptyKey();
    }
    static inline wasm_analysis::TaintFact getTombstoneKey() {
        return wasm_analysis::TaintFact::getTombstoneKey();
    }
    static unsigned getHashValue(const wasm_analysis::TaintFact &F) {
        return llvm::hash_combine(
            static_cast<uint8_t>(F.getKind()),
            F.getValue(),
            static_cast<uint8_t>(F.getSource()),
            static_cast<uint8_t>(F.getDataKind()),
            F.getStackOffset()
        );
    }
    static bool isEqual(const wasm_analysis::TaintFact &LHS, const wasm_analysis::TaintFact &RHS) {
        return LHS == RHS;
    }
};
} // namespace llvm

#endif // WASM_ANALYSIS_TAINTDOMAIN_H
