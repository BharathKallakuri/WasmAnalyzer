#ifndef WASM_ANALYSIS_TAINTCHECKER_H
#define WASM_ANALYSIS_TAINTCHECKER_H

#include "CallGraph.h"
#include "TaintDomain.h"
#include "TaintSolver.h"

#include <llvm/ADT/DenseMap.h>
#include <llvm/IR/Dominators.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/Instruction.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>

#include <memory>
#include <string>
#include <vector>

namespace llvm {
class Loop;
}

namespace wasm_analysis {

/// Diagnostic finding representing a detected security flaw.
struct VulnerabilityFinding {
    std::string cweId;                            // e.g. "CWE-134", "CWE-369", "CWE-121"
    std::string description;                      // Human-readable summary
    const llvm::Function *function = nullptr;     // Enclosing function
    const llvm::Instruction *sinkInst = nullptr;  // Instruction where flaw occurs
    const llvm::Value *sensitiveOperand = nullptr;// Tainted operand triggering flaw
    TaintSourceKind sourceKind = TaintSourceKind::None;
    const llvm::Instruction *sourceInst = nullptr;
    std::vector<const llvm::Instruction*> trace;  // Chronological instruction trace
    int lineNumber = -1;                          // Debug line number (-1 if unavailable)
    std::string filename;                         // Debug source filename

    std::string toString() const;
};

/// Vulnerability detection engine using IFDS reaching taint facts and sanitizer analysis.
class TaintChecker {
public:
    TaintChecker(const llvm::Module &M, const TaintSolver &Solver, const CallGraph &CG);

    /// Runs all vulnerability checks across the module.
    std::vector<VulnerabilityFinding> checkAll();

    /// Individual CWE checkers
    std::vector<VulnerabilityFinding> checkCWE134(); // Uncontrolled Format String
    std::vector<VulnerabilityFinding> checkCWE369(); // Divide by Zero
    std::vector<VulnerabilityFinding> checkCWE121(); // Stack-based Buffer Overflow
    std::vector<VulnerabilityFinding> checkCWE78();  // OS Command Injection
    std::vector<VulnerabilityFinding> checkCWE23();  // Path Traversal (CWE-23 / CWE-36)
    std::vector<VulnerabilityFinding> checkCWE124(); // Buffer Underwrite
    std::vector<VulnerabilityFinding> checkCWE126(); // Buffer Over-read
    std::vector<VulnerabilityFinding> checkCWE127(); // Buffer Under-read
    std::vector<VulnerabilityFinding> checkCWE190(); // Integer Overflow
    std::vector<VulnerabilityFinding> checkCWE191(); // Integer Underflow
    std::vector<VulnerabilityFinding> checkCWE194(); // Unexpected Sign Extension
    std::vector<VulnerabilityFinding> checkCWE195(); // Signed to Unsigned Conversion Error
    std::vector<VulnerabilityFinding> checkCWE197(); // Numeric Truncation Error
    std::vector<VulnerabilityFinding> checkCWE606(); // Unchecked Input for Loop Condition

    /// Diagnostic output
    const std::vector<VulnerabilityFinding> &getFindings() const { return Findings; }
    size_t getNumFindings() const { return Findings.size(); }
    const CallGraph &getCallGraph() const { return CG; }

    void dumpFindings(llvm::raw_ostream &OS) const;
    void dumpJSON(llvm::raw_ostream &OS) const;
    bool writeJSON(const std::string &Path) const;

private:
    const llvm::Module &M;
    const TaintSolver &Solver;
    const CallGraph &CG;

    std::vector<VulnerabilityFinding> Findings;
    mutable llvm::DenseMap<const llvm::Function*, std::unique_ptr<llvm::DominatorTree>> DTCache;

    llvm::DominatorTree &getDomTree(const llvm::Function *F) const;

    enum class BoundCheckKind {
        NonZero,
        UpperBound,
        LowerBound,
        NonNegative
    };

    static bool isLibcStubFunction(const llvm::Function &F);
    static bool isPointerArithmetic(const llvm::BinaryOperator *BO);

    VulnerabilityFinding makeFinding(const std::string &CweId,
                                     const std::string &Description,
                                     const llvm::Function *F,
                                     const llvm::Instruction *SinkInst,
                                     const llvm::Value *SensitiveOp) const;

    const llvm::Value *extractTaintedIndex(const llvm::Instruction *I,
                                           const llvm::Value *Ptr,
                                           bool *IsSubOffsetOut = nullptr) const;

    bool hasDominatingBoundCheck(const llvm::Instruction *SinkInst,
                                 const llvm::Value *Val,
                                 BoundCheckKind Kind,
                                 const llvm::Loop *ExcludeLoop = nullptr) const;

    bool isDivisorGuarded(const llvm::Instruction *DivInst, const llvm::Value *Divisor) const;
    bool isIndexGuarded(const llvm::Instruction *StoreInst, const llvm::Value *Index) const;
    bool isNonNegativeGuarded(const llvm::Instruction *Inst, const llvm::Value *Val) const;
    bool isPathSanitized(const llvm::Instruction *SinkInst, const llvm::Value *PathVal) const;
    std::vector<VulnerabilityFinding> checkSignConversion(bool ExpectSExt,
                                                          const char *CweId,
                                                          const char *Description) const;
    void extractSourceLocation(const llvm::Instruction *I, std::string &File, int &Line) const;
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_TAINTCHECKER_H
