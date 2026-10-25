#ifndef WASM_ANALYSIS_ICFG_H
#define WASM_ANALYSIS_ICFG_H

#include "CallGraph.h"

#include <llvm/IR/Function.h>
#include <llvm/IR/Instruction.h>
#include <llvm/IR/Instructions.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>

#include <vector>
#include <unordered_map>
#include <unordered_set>

namespace wasm_analysis {

/// Interprocedural Control Flow Graph (ICFG) for WebAssembly static analysis.
///
/// Represents fine-grained control flow at instruction granularity:
/// - Intraprocedural flow:
///     - Sequential instructions inside basic blocks (I -> I->getNextNode())
///     - Terminator branches/switches connecting to successor block entries
///     - Call-to-return edges bypassing callee (Call -> Call->getNextNode())
///     - Return instructions have no intraprocedural successors
/// - Interprocedural flow:
///     - Call-to-start edges (Call -> CalleeEntry) for all candidate callees
///       resolved by the CallGraph (direct, devirtualized, and table-indirect)
///     - CalleeExit-to-ReturnSite edges (CalleeExit -> ReturnSite) connecting
///       callee return instructions back to caller continuation points
///     - Compiler intrinsics and external declarations are excluded from callee
///       expansion and modeled purely via call-to-return flow.
class ICFG {
public:
    ICFG(const llvm::Module &M, const CallGraph &CG);

    const llvm::Module &getModule() const { return M; }
    const CallGraph &getCallGraph() const { return CG; }

    /// Instruction classification
    bool isCall(const llvm::Instruction *I) const;
    bool isReturn(const llvm::Instruction *I) const;
    bool isEntry(const llvm::Instruction *I) const;
    bool isExit(const llvm::Instruction *I) const;

    const llvm::CallBase *getCallBase(const llvm::Instruction *I) const;
    const llvm::ReturnInst *getReturnInst(const llvm::Instruction *I) const;

    /// Function-level structure
    const llvm::Instruction *getEntryNode(const llvm::Function *F) const;
    const std::vector<const llvm::Instruction*> &getExitNodes(const llvm::Function *F) const;
    std::vector<const llvm::Function*> getDefinedFunctions() const;
    bool isDefined(const llvm::Function *F) const;

    /// Intraprocedural CFG edges
    std::vector<const llvm::Instruction*> getIntraSuccs(const llvm::Instruction *I) const;
    std::vector<const llvm::Instruction*> getIntraPreds(const llvm::Instruction *I) const;

    /// Interprocedural call-site transitions
    /// Returns candidate target functions called at Call (direct, indirect, devirtualized).
    /// If DefinedOnly is true, external declarations and intrinsics are omitted.
    std::vector<const llvm::Function*> getCallees(const llvm::Instruction *Call, bool DefinedOnly = true) const;

    /// Returns entry instructions (&F->getEntryBlock().front()) for all defined callees.
    std::vector<const llvm::Instruction*> getCalleeEntries(const llvm::Instruction *Call) const;

    /// Returns the intraprocedural return-site instruction(s) immediately following Call.
    std::vector<const llvm::Instruction*> getReturnSites(const llvm::Instruction *Call) const;
    const llvm::Instruction *getReturnSite(const llvm::Instruction *Call) const;

    /// Alias for getReturnSites (call-to-return flow)
    std::vector<const llvm::Instruction*> getCallToReturnSuccs(const llvm::Instruction *Call) const {
        return getReturnSites(Call);
    }

    /// Interprocedural callee-to-caller transitions
    /// Returns all call instructions in the module that target F.
    std::vector<const llvm::Instruction*> getCallersOf(const llvm::Function *F) const;

    /// For a callee return/exit instruction, returns all return sites in callers.
    std::vector<const llvm::Instruction*> getReturnSuccsForExit(const llvm::Instruction *Exit) const;

    /// For a return site, returns all callee exit instructions that return to it.
    std::vector<const llvm::Instruction*> getExitPredsForReturnSite(const llvm::Instruction *RetSite) const;

    /// Metrics and debug output
    size_t getNumNodes() const;
    size_t getNumIntraEdges() const;
    size_t getNumInterEdges() const;
    void print(llvm::raw_ostream &OS) const;

private:
    const llvm::Module &M;
    const CallGraph &CG;

    // Cached function entries and exits
    std::unordered_map<const llvm::Function*, const llvm::Instruction*> EntryNodes;
    std::unordered_map<const llvm::Function*, std::vector<const llvm::Instruction*>> ExitNodes;

    // Cache of call instruction -> return site instruction
    std::unordered_map<const llvm::Instruction*, const llvm::Instruction*> ReturnSiteMap;
    std::unordered_map<const llvm::Instruction*, const llvm::Instruction*> RetSiteToCallMap;

    void buildCache();
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_ICFG_H
