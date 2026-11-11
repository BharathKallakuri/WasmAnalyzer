#ifndef WASM_ANALYSIS_TAINTSOLVER_H
#define WASM_ANALYSIS_TAINTSOLVER_H

#include "ICFG.h"
#include "TaintDomain.h"
#include "TaintFlowFunctions.h"

#include <llvm/IR/Function.h>
#include <llvm/IR/Instruction.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>

#include <deque>
#include <map>
#include <set>
#include <unordered_map>
#include <vector>

namespace wasm_analysis {

/// Represents an exploded path edge <s_p, d1> -> <n, d2> in the IFDS Taint Analysis framework.
struct TaintPathEdge {
    const llvm::Instruction *Entry = nullptr;   // Entry instruction of procedure s_p
    TaintFact EntryFact;                        // d1 holding at s_p
    const llvm::Instruction *Target = nullptr;  // Target instruction n in procedure p
    TaintFact TargetFact;                       // d2 holding at n

    TaintPathEdge() = default;
    TaintPathEdge(const llvm::Instruction *E, const TaintFact &EF,
                  const llvm::Instruction *T, const TaintFact &TF)
        : Entry(E), EntryFact(EF), Target(T), TargetFact(TF) {}

    bool operator==(const TaintPathEdge &O) const {
        return Entry == O.Entry && EntryFact == O.EntryFact &&
               Target == O.Target && TargetFact == O.TargetFact;
    }
    bool operator!=(const TaintPathEdge &O) const { return !(*this == O); }
    bool operator<(const TaintPathEdge &O) const {
        if (Entry != O.Entry) return Entry < O.Entry;
        if (EntryFact != O.EntryFact) return EntryFact < O.EntryFact;
        if (Target != O.Target) return Target < O.Target;
        return TargetFact < O.TargetFact;
    }
};

/// Reps-Horwitz-Sagiv IFDS Tabulation Solver for Interprocedural Taint Analysis.
///
/// Propagates taint facts across ICFG transitions in polynomial time O(E * |D|^3),
/// recording reachability and reconstructing source-to-sink vulnerability traces.
class TaintSolver {
public:
    TaintSolver(const llvm::Module &M, const ICFG &G, const TaintFlowFunctions &TFF);

    /// Specify entry point function(s). If none specified before solve(),
    /// all root functions (and main/__original_main) are used.
    void addEntryPoint(const llvm::Function *F);

    /// Runs the IFDS worklist algorithm until fixed-point.
    void solve();

    /// Whether solve() has executed.
    bool hasRun() const { return Solved; }

    /// Reaching taint facts at instruction I.
    TaintFactSet getReachingTaintsAt(const llvm::Instruction *I) const;

    /// Checks if value V is tainted at instruction I.
    bool isTaintedAt(const llvm::Instruction *I, const llvm::Value *V) const;

    /// Checks if stack slot at Offset is tainted at instruction I.
    bool isOffsetTaintedAt(const llvm::Instruction *I, int64_t Offset) const;

    /// Returns the specific TaintFact for V at I, or nullptr if not tainted.
    const TaintFact *getTaintFactAt(const llvm::Instruction *I, const llvm::Value *V) const;

    /// Reconstructs an ordered instruction trace explaining how Val became tainted at SinkInst.
    std::vector<const llvm::Instruction*> getTaintTrace(const llvm::Instruction *SinkInst,
                                                        const llvm::Value *SinkVal) const;

    /// Reconstructs an ordered instruction trace for a specific TaintFact at SinkInst.
    std::vector<const llvm::Instruction*> getTaintTrace(const llvm::Instruction *SinkInst,
                                                        const TaintFact &TargetFact) const;

    /// Solver metrics
    size_t getNumPathEdges() const { return AllPathEdges.size(); }
    size_t getNumSummaryEdges() const { return SummaryEdgeCount; }
    void printStats(llvm::raw_ostream &OS) const;

private:
    const llvm::Module &M;
    const ICFG &G;
    const TaintFlowFunctions &TFF;
    bool Solved = false;

    std::vector<const llvm::Function*> EntryPoints;

    std::set<TaintPathEdge> AllPathEdges;
    std::deque<TaintPathEdge> WorkList;

    std::set<std::pair<const llvm::Instruction*, TaintFact>> ActiveEntryFacts;

    std::map<std::pair<const llvm::Instruction*, TaintFact>,
             std::vector<std::pair<const llvm::Instruction*, TaintFact>>> CallToPathEdges;

    std::unordered_map<const llvm::Instruction*, TaintFactSet> ReachingFacts;

    std::unordered_map<const llvm::Instruction*,
                       std::map<TaintFact, TaintFactSet>> SummaryEdges;
    size_t SummaryEdgeCount = 0;

    std::unordered_map<const llvm::Instruction*,
                       std::map<TaintFact, std::vector<std::pair<const llvm::Instruction*, TaintFact>>>> EndSummary;

    std::unordered_map<const llvm::Instruction*,
                       std::map<TaintFact, std::vector<std::pair<const llvm::Instruction*, TaintFact>>>> Incoming;

    // Predecessor map for path reconstruction:
    // (TargetInst, TargetFact) -> (PredecessorInst, PredecessorFact)
    std::map<std::pair<const llvm::Instruction*, TaintFact>,
             std::pair<const llvm::Instruction*, TaintFact>> Predecessors;

    void propagate(const llvm::Instruction *Entry, const TaintFact &EntryFact,
                   const llvm::Instruction *Target, const TaintFact &TargetFact,
                   const llvm::Instruction *PredInst = nullptr,
                   const TaintFact &PredFact = TaintFact::getZero());

    void processWorkItem(const TaintPathEdge &Edge);
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_TAINTSOLVER_H
