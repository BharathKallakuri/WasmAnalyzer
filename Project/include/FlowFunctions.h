#ifndef WASM_ANALYSIS_FLOWFUNCTIONS_H
#define WASM_ANALYSIS_FLOWFUNCTIONS_H

#include "ICFG.h"
#include "TypeDomain.h"

#include <llvm/ADT/Optional.h>
#include <llvm/IR/Instruction.h>
#include <llvm/IR/Instructions.h>
#include <llvm/IR/Module.h>

#include <cstdint>
#include <string>
#include <vector>

namespace wasm_analysis {

/// Models constant global memory sections in lifted WebAssembly binaries
/// (e.g. @__notdec_mem0_0x400 and @__notdec_mem0).
class MemoryModel {
public:
    explicit MemoryModel(const llvm::Module &M);

    /// Reads a little-endian integer of NumBytes (e.g. 1, 2, 4, 8) at address Addr.
    /// Returns llvm::None if Addr is not in known constant memory.
    llvm::Optional<int64_t> readInt(uint64_t Addr, unsigned NumBytes) const;

    /// Checks if an address range is within constant memory.
    bool hasMemoryAt(uint64_t Addr, unsigned NumBytes) const;

    /// Checks if an integer is within the finite domain (table slots or data addresses).
    bool isDomainInt(int64_t Val) const;

    /// Total memory segments parsed.
    size_t getNumSegments() const { return Segments.size(); }

    /// Maximum table size detected (or default 64).
    size_t getMaxTableSize() const { return MaxTableSize; }

private:
    struct Segment {
        uint64_t BaseAddr = 0;
        std::vector<uint8_t> Bytes;
    };
    std::vector<Segment> Segments;
    size_t MaxTableSize = 64;

    void parseGlobals(const llvm::Module &M);
};

/// Reps-Horwitz-Sagiv (IFDS) Distributive Flow Functions for WebAssembly analysis.
class FlowFunctions {
public:
    FlowFunctions(const llvm::Module &M, const ICFG &G);

    const llvm::Module &getModule() const { return M; }
    const ICFG &getICFG() const { return G; }
    const MemoryModel &getMemoryModel() const { return Mem; }

    /// Intraprocedural flow function:
    /// Computes outgoing facts at Succ given InFact holding at Curr.
    std::vector<Fact> getIntraFlow(const llvm::Instruction *Curr,
                                  const llvm::Instruction *Succ,
                                  const Fact &InFact) const;

    /// Call-to-start flow function:
    /// Maps caller actual arguments to callee formal parameters.
    std::vector<Fact> getCallToStartFlow(const llvm::Instruction *Call,
                                        const llvm::Function *Callee,
                                        const Fact &InFact) const;

    /// Return flow function:
    /// Maps callee return value to caller return site.
    std::vector<Fact> getReturnFlow(const llvm::Instruction *Call,
                                   const llvm::Function *Callee,
                                   const llvm::Instruction *Exit,
                                   const llvm::Instruction *RetSite,
                                   const Fact &InFact) const;

    /// Call-to-return flow function:
    /// Propagates caller local variables across call site to return site.
    std::vector<Fact> getCallToReturnFlow(const llvm::Instruction *Call,
                                         const llvm::Instruction *RetSite,
                                         const Fact &InFact) const;

private:
    const llvm::Module &M;
    const ICFG &G;
    MemoryModel Mem;

    void handleBinaryOp(const llvm::BinaryOperator *BO,
                        const Fact &InFact,
                        std::vector<Fact> &Out) const;
    void handleCast(const llvm::CastInst *CI,
                    const Fact &InFact,
                    std::vector<Fact> &Out) const;
    void handleGEP(const llvm::GetElementPtrInst *GEP,
                   const Fact &InFact,
                   std::vector<Fact> &Out) const;
    void handleLoad(const llvm::LoadInst *LI,
                    const Fact &InFact,
                    std::vector<Fact> &Out) const;
    void handleStore(const llvm::StoreInst *SI,
                     const Fact &InFact,
                     std::vector<Fact> &Out) const;
    void handlePhi(const llvm::Instruction *Curr,
                   const llvm::Instruction *Succ,
                   const Fact &InFact,
                   std::vector<Fact> &Out) const;
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_FLOWFUNCTIONS_H
