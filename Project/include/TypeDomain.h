#ifndef WASM_ANALYSIS_TYPEDOMAIN_H
#define WASM_ANALYSIS_TYPEDOMAIN_H

#include <llvm/ADT/DenseMapInfo.h>
#include <llvm/ADT/Hashing.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/Instruction.h>
#include <llvm/IR/Type.h>
#include <llvm/IR/Value.h>
#include <llvm/Support/raw_ostream.h>

#include <cstdint>
#include <ostream>
#include <set>
#include <string>
#include <vector>

namespace wasm_analysis {

/// Identifies the kind of dataflow fact in the unified domain D = D_Index ∪ D_TypeKind.
enum class FactKind : uint8_t {
    Zero,            /// Special tautological zero fact (Λ / 0) in the RHS/IFDS framework.
    Index,           /// Layer 1: Reaching table-index domain (SSA Value evaluates to integer Slot).
    TypeKind,        /// Layer 2: Structural parameter type domain (SSA Value has TypeKind).
    StackSlotIndex,  /// Stack slot table-index domain (alloca base + offset holds Slot).
    Sentinel         /// Internal marker for DenseMap empty/tombstone keys.
};

const char *toString(FactKind Kind);

/// Structural type categories tracked in Layer 2 (D_TypeKind).
enum class TypeKind : uint8_t {
    Unknown,    /// Unconstrained / unknown type fact.
    ScalarInt,  /// Scalar integer (arithmetic counter, non-pointer value).
    PtrStack,   /// Pointer to stack memory (alloca buffer or ptrtoint thereof).
    PtrGlobal,  /// Pointer to global memory (e.g. @__notdec_mem0_0x400 data section).
    PtrHeap,    /// Pointer to dynamically allocated memory.
    NullPtr     /// Null pointer literal.
};

const char *toString(TypeKind TK);

/// Represents an individual dataflow fact d ∈ D ∪ {0} in the Reps-Horwitz-Sagiv (IFDS) solver.
class Fact {
public:
    Fact() : Kind(FactKind::Zero), Val(nullptr), RawData(0) {}

    FactKind getKind() const { return Kind; }
    const llvm::Value *getValue() const { return Val; }
    int64_t getIndex() const {
        if (Kind == FactKind::StackSlotIndex) return RawData & 0xFFFFFFFFLL;
        return RawData;
    }
    int64_t getStackOffset() const { return RawData >> 32; }
    TypeKind getTypeKind() const { return static_cast<TypeKind>(RawData); }
    int64_t getRawData() const { return RawData; }

    bool isZero() const { return Kind == FactKind::Zero; }
    bool isIndex() const { return Kind == FactKind::Index; }
    bool isTypeKind() const { return Kind == FactKind::TypeKind; }
    bool isStackSlotIndex() const { return Kind == FactKind::StackSlotIndex; }

    /// Factory methods
    static Fact getZero();
    static Fact createIndex(const llvm::Value *V, int64_t Slot);
    static Fact createType(const llvm::Value *V, TypeKind TK);
    static Fact createStackSlotIndex(const llvm::Value *Base, int64_t Offset, int64_t Slot) {
        int64_t Packed = (Offset << 32) | (Slot & 0xFFFFFFFFLL);
        return Fact(FactKind::StackSlotIndex, Base, Packed);
    }

    /// Relational operators
    bool operator==(const Fact &Other) const;
    bool operator!=(const Fact &Other) const { return !(*this == Other); }
    bool operator<(const Fact &Other) const;

    /// String representation & debugging
    std::string toString() const;
    void print(llvm::raw_ostream &OS) const;

    /// LLVM DenseMapInfo sentinels
    static Fact getEmptyKey() {
        Fact F;
        F.Kind = FactKind::Sentinel;
        F.Val = reinterpret_cast<const llvm::Value*>(-1);
        F.RawData = -1;
        return F;
    }
    static Fact getTombstoneKey() {
        Fact F;
        F.Kind = FactKind::Sentinel;
        F.Val = reinterpret_cast<const llvm::Value*>(-2);
        F.RawData = -2;
        return F;
    }

private:
    Fact(FactKind K, const llvm::Value *V, int64_t Data)
        : Kind(K), Val(V), RawData(Data) {}

    FactKind Kind;
    const llvm::Value *Val;
    int64_t RawData; // Table slot index or TypeKind integer
};

/// Type compatibility checking for Stage 2 candidate pruning.
/// Returns false if ArgKind is demonstrably incompatible with ParamTy.
bool isTypeCompatible(TypeKind ArgKind, const llvm::Type *ParamTy);

/// Statically classifies the initial TypeKind of an LLVM value (alloca, global, constant).
TypeKind classifyTypeKind(const llvm::Value *V);

/// Helper to extract all reaching table slot indices for a specific index value from a set of facts.
template <typename Container>
std::set<int64_t> getReachingIndices(const Container &Facts, const llvm::Value *IndexVal) {
    std::set<int64_t> Indices;
    for (const Fact &F : Facts) {
        if (F.isIndex() && F.getValue() == IndexVal) {
            Indices.insert(F.getIndex());
        }
    }
    return Indices;
}

/// Helper to extract all reaching TypeKinds for a specific argument value from a set of facts.
template <typename Container>
std::set<TypeKind> getReachingTypeKinds(const Container &Facts, const llvm::Value *ArgVal) {
    std::set<TypeKind> Types;
    for (const Fact &F : Facts) {
        if (F.isTypeKind() && F.getValue() == ArgVal) {
            Types.insert(F.getTypeKind());
        }
    }
    return Types;
}

using FactSet = std::set<Fact>;

inline std::ostream &operator<<(std::ostream &OS, const Fact &F) {
    OS << F.toString();
    return OS;
}

inline std::ostream &operator<<(std::ostream &OS, TypeKind TK) {
    OS << toString(TK);
    return OS;
}

} // namespace wasm_analysis

// std::hash specialization for wasm_analysis::Fact
namespace std {
template <>
struct hash<wasm_analysis::Fact> {
    size_t operator()(const wasm_analysis::Fact &F) const noexcept {
        if (F.isZero()) {
            return 0;
        }
        size_t h1 = std::hash<uint8_t>{}(static_cast<uint8_t>(F.getKind()));
        size_t h2 = std::hash<const void*>{}(static_cast<const void*>(F.getValue()));
        size_t h3 = std::hash<int64_t>{}(F.getRawData());
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2))
                  ^ (h3 + 0x9e3779b9 + (h2 << 6) + (h2 >> 2));
    }
};
} // namespace std

// llvm::DenseMapInfo specialization for wasm_analysis::Fact
namespace llvm {
template <>
struct DenseMapInfo<wasm_analysis::Fact> {
    static inline wasm_analysis::Fact getEmptyKey() {
        return wasm_analysis::Fact::getEmptyKey();
    }
    static inline wasm_analysis::Fact getTombstoneKey() {
        return wasm_analysis::Fact::getTombstoneKey();
    }
    static unsigned getHashValue(const wasm_analysis::Fact &F) {
        if (F.isZero()) return 0;
        return hash_combine(static_cast<unsigned>(F.getKind()), F.getValue(), F.getRawData());
    }
    static bool isEqual(const wasm_analysis::Fact &LHS, const wasm_analysis::Fact &RHS) {
        return LHS == RHS;
    }
};
} // namespace llvm

#endif // WASM_ANALYSIS_TYPEDOMAIN_H
