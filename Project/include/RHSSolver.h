#ifndef WASM_ANALYSIS_RHSSOLVER_H
#define WASM_ANALYSIS_RHSSOLVER_H

#include "FlowFunctions.h"
#include "ICFG.h"
#include "TypeDomain.h"

#include <llvm/IR/Function.h>
#include <llvm/IR/Instruction.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>

#include <deque>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace wasm_analysis {

/// Represents an exploded path edge <s_p, d1> -> <n, d2> in the RHS (IFDS) framework.
struct PathEdge {
    const llvm::Instruction *Entry = nullptr;   // Entry instruction of procedure s_p
    Fact EntryFact;                            // d1 holding at s_p
    const llvm::Instruction *Target = nullptr;  // Target instruction n in procedure p
    Fact TargetFact;                           // d2 holding at n

    PathEdge() = default;
    PathEdge(const llvm::Instruction *E, const Fact &EF,
             const llvm::Instruction *T, const Fact &TF)
        : Entry(E), EntryFact(EF), Target(T), TargetFact(TF) {}

    bool operator==(const PathEdge &O) const {
        return Entry == O.Entry && EntryFact == O.EntryFact &&
               Target == O.Target && TargetFact == O.TargetFact;
    }
    bool operator!=(const PathEdge &O) const { return !(*this == O); }
    bool operator<(const PathEdge &O) const {
        if (Entry != O.Entry) return Entry < O.Entry;
        if (EntryFact != O.EntryFact) return EntryFact < O.EntryFact;
        if (Target != O.Target) return Target < O.Target;
        return TargetFact < O.TargetFact;
    }
};

/// Reps-Horwitz-Sagiv (POPL 1995) IFDS tabulation solver.
///
/// Computes interprocedural reachability over realizable paths in polynomial time
/// using PathEdges, SummaryEdges, and a worklist queue.
class RHSSolver {
public:
    RHSSolver(const llvm::Module &M, const ICFG &G, const FlowFunctions &FF);

    /// Specify entry point function(s). If none specified before solve(),
    /// all root functions (functions with 0 callers) are automatically used.
    void addEntryPoint(const llvm::Function *F);

    /// Runs the tabulation worklist algorithm until a fixed point is reached.
    void solve();

    /// Whether solve() has been executed.
    bool hasRun() const { return Solved; }

    /// Reaching fact queries at any program point (instruction)
    FactSet getReachingFactsAt(const llvm::Instruction *I) const;

    /// Convenience query: returns all reaching table slot indices for IndexVal at I.
    std::set<int64_t> getReachingIndicesAt(const llvm::Instruction *I, const llvm::Value *IndexVal) const;

    /// Convenience query: returns all reaching structural types for Val at I.
    std::set<TypeKind> getReachingTypesAt(const llvm::Instruction *I, const llvm::Value *Val) const;

    /// Solver metrics
    size_t getNumPathEdges() const { return AllPathEdges.size(); }
    size_t getNumSummaryEdges() const { return SummaryEdgeCount; }
    void printStats(llvm::raw_ostream &OS) const;

private:
    const llvm::Module &M;
    const ICFG &G;
    const FlowFunctions &FF;
    bool Solved = false;

    std::vector<const llvm::Function*> EntryPoints;

    // All unique path edges
    std::set<PathEdge> AllPathEdges;
    std::deque<PathEdge> WorkList;

    // Active entry facts: set of <s_p, d_entry> known to be reachable from roots
    std::set<std::pair<const llvm::Instruction*, Fact>> ActiveEntryFacts;

    // Fast lookup for path edges ending at a specific (Call, Fact):
    // Maps (Call, TargetFact) -> list of (s_caller, EntryFact)
    std::map<std::pair<const llvm::Instruction*, Fact>,
             std::vector<std::pair<const llvm::Instruction*, Fact>>> CallToPathEdges;

    // Reaching facts accumulated per instruction
    std::unordered_map<const llvm::Instruction*, FactSet> ReachingFacts;

    // Summary edges: for a call site c, maps d_in -> set of d_out
    // SummaryEdges[c][d_in] = { d_out }
    std::unordered_map<const llvm::Instruction*,
                       std::map<Fact, FactSet>> SummaryEdges;
    size_t SummaryEdgeCount = 0;

    // EndSummary: for procedure entry s_p, maps d1 -> list of (e_p, d2)
    // EndSummary[s_p][d1] = { (e_p, d2) }
    std::unordered_map<const llvm::Instruction*,
                       std::map<Fact, std::vector<std::pair<const llvm::Instruction*, Fact>>>> EndSummary;

    // Incoming: for callee entry s_p and fact d1, stores callers that invoked it:
    // Incoming[s_p][d1] = { (c, d_caller) }
    std::unordered_map<const llvm::Instruction*,
                       std::map<Fact, std::vector<std::pair<const llvm::Instruction*, Fact>>>> Incoming;

    void propagate(const llvm::Instruction *Entry, const Fact &EntryFact,
                   const llvm::Instruction *Target, const Fact &TargetFact);

    void processWorkItem(const PathEdge &Edge);
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_RHSSOLVER_H
