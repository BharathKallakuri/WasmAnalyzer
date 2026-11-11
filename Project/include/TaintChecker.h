#ifndef WASM_ANALYSIS_TAINTCHECKER_H
#define WASM_ANALYSIS_TAINTCHECKER_H

#include "CallGraph.h"
#include "TaintDomain.h"
#include "TaintSolver.h"

#include <llvm/IR/Function.h>
#include <llvm/IR/Instruction.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>

#include <string>
#include <vector>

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

    bool isDivisorGuarded(const llvm::Instruction *DivInst, const llvm::Value *Divisor) const;
    bool isIndexGuarded(const llvm::Instruction *StoreInst, const llvm::Value *Index) const;
    void extractSourceLocation(const llvm::Instruction *I, std::string &File, int &Line) const;
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_TAINTCHECKER_H
