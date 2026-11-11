#include "TaintChecker.h"

#include <llvm/IR/DebugInfoMetadata.h>
#include <llvm/IR/Dominators.h>
#include <llvm/IR/Instructions.h>
#include <llvm/Support/FileSystem.h>
#include <llvm/Support/raw_ostream.h>

#include <sstream>

namespace wasm_analysis {

std::string VulnerabilityFinding::toString() const {
    std::string Str;
    llvm::raw_string_ostream OS(Str);
    OS << "[" << cweId << "] In function @"
       << (function ? function->getName() : "unknown");
    if (lineNumber > 0) {
        OS << " (" << filename << ":" << lineNumber << ")";
    }
    OS << ": " << description;
    return OS.str();
}

TaintChecker::TaintChecker(const llvm::Module &M, const TaintSolver &Solver, const CallGraph &CG)
    : M(M), Solver(Solver), CG(CG) {}

void TaintChecker::extractSourceLocation(const llvm::Instruction *I, std::string &File, int &Line) const {
    File = "unknown";
    Line = -1;
    if (!I) return;
    if (const llvm::DILocation *DIL = I->getDebugLoc().get()) {
        Line = DIL->getLine();
        File = DIL->getFilename().str();
    }
}

static void collectCmpInsts(const llvm::Value *Cond,
                            std::vector<const llvm::ICmpInst*> &Cmps,
                            bool &IsOr) {
    if (!Cond) return;
    if (const auto *Cmp = llvm::dyn_cast<llvm::ICmpInst>(Cond)) {
        Cmps.push_back(Cmp);
    } else if (const auto *BO = llvm::dyn_cast<llvm::BinaryOperator>(Cond)) {
        if (BO->getOpcode() == llvm::Instruction::Or) {
            IsOr = true;
            collectCmpInsts(BO->getOperand(0), Cmps, IsOr);
            collectCmpInsts(BO->getOperand(1), Cmps, IsOr);
        } else if (BO->getOpcode() == llvm::Instruction::And) {
            IsOr = false;
            collectCmpInsts(BO->getOperand(0), Cmps, IsOr);
            collectCmpInsts(BO->getOperand(1), Cmps, IsOr);
        }
    }
}

bool TaintChecker::isDivisorGuarded(const llvm::Instruction *DivInst, const llvm::Value *Divisor) const {
    if (!DivInst || !Divisor) return false;
    const llvm::Function *F = DivInst->getFunction();
    if (!F) return false;

    llvm::DominatorTree DT(const_cast<llvm::Function&>(*F));
    const llvm::BasicBlock *DivBB = DivInst->getParent();

    for (const llvm::BasicBlock &BB : *F) {
        const auto *BI = llvm::dyn_cast<llvm::BranchInst>(BB.getTerminator());
        if (!BI || !BI->isConditional()) continue;

        std::vector<const llvm::ICmpInst*> Cmps;
        bool IsOr = false;
        collectCmpInsts(BI->getCondition(), Cmps, IsOr);

        for (const auto *Cmp : Cmps) {
            const llvm::Value *Op0 = Cmp->getOperand(0)->stripPointerCasts();
            const llvm::Value *Op1 = Cmp->getOperand(1)->stripPointerCasts();

            const auto *ConstOp = llvm::dyn_cast<llvm::ConstantInt>(Op1);
            const llvm::Value *VarOp = Op0;
            if (!ConstOp) {
                ConstOp = llvm::dyn_cast<llvm::ConstantInt>(Op0);
                VarOp = Op1;
            }

            if (ConstOp && ConstOp->isZero()) {
                if (VarOp == Divisor || VarOp == Divisor->stripPointerCasts()) {
                    llvm::BasicBlock *NonZeroDest = nullptr;
                    if (Cmp->getPredicate() == llvm::ICmpInst::ICMP_NE ||
                        Cmp->getPredicate() == llvm::ICmpInst::ICMP_SGT ||
                        Cmp->getPredicate() == llvm::ICmpInst::ICMP_UGT) {
                        NonZeroDest = BI->getSuccessor(0);
                    } else if (Cmp->getPredicate() == llvm::ICmpInst::ICMP_EQ) {
                        NonZeroDest = BI->getSuccessor(1);
                    }

                    if (NonZeroDest && DT.dominates(NonZeroDest, DivBB)) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

bool TaintChecker::isIndexGuarded(const llvm::Instruction *StoreInst, const llvm::Value *Index) const {
    if (!StoreInst || !Index) return false;
    const llvm::Function *F = StoreInst->getFunction();
    if (!F) return false;

    llvm::DominatorTree DT(const_cast<llvm::Function&>(*F));
    const llvm::BasicBlock *StoreBB = StoreInst->getParent();

    for (const llvm::BasicBlock &BB : *F) {
        const auto *BI = llvm::dyn_cast<llvm::BranchInst>(BB.getTerminator());
        if (!BI || !BI->isConditional()) continue;

        std::vector<const llvm::ICmpInst*> Cmps;
        bool IsOr = false;
        collectCmpInsts(BI->getCondition(), Cmps, IsOr);

        for (const auto *Cmp : Cmps) {
            const llvm::Value *Op0 = Cmp->getOperand(0)->stripPointerCasts();
            const llvm::Value *Op1 = Cmp->getOperand(1)->stripPointerCasts();

            const auto *ConstOp = llvm::dyn_cast<llvm::ConstantInt>(Op1);
            const llvm::Value *VarOp = Op0;
            if (!ConstOp) {
                ConstOp = llvm::dyn_cast<llvm::ConstantInt>(Op0);
                VarOp = Op1;
            }

            if (ConstOp && (VarOp == Index || VarOp == Index->stripPointerCasts())) {
                llvm::BasicBlock *BoundedDest = nullptr;

                if (IsOr) {
                    // Out-of-bounds OR condition: True branch exits, False branch (successor 1) is safe
                    if (Cmp->getPredicate() == llvm::ICmpInst::ICMP_SGT ||
                        Cmp->getPredicate() == llvm::ICmpInst::ICMP_UGT ||
                        Cmp->getPredicate() == llvm::ICmpInst::ICMP_SGE ||
                        Cmp->getPredicate() == llvm::ICmpInst::ICMP_UGE) {
                        BoundedDest = BI->getSuccessor(1);
                    }
                } else {
                    // Single condition or AND: True branch (successor 0) is bounded
                    if (Cmp->getPredicate() == llvm::ICmpInst::ICMP_SLT ||
                        Cmp->getPredicate() == llvm::ICmpInst::ICMP_ULT ||
                        Cmp->getPredicate() == llvm::ICmpInst::ICMP_SLE ||
                        Cmp->getPredicate() == llvm::ICmpInst::ICMP_ULE) {
                        BoundedDest = BI->getSuccessor(0);
                    } else if (Cmp->getPredicate() == llvm::ICmpInst::ICMP_SGT ||
                               Cmp->getPredicate() == llvm::ICmpInst::ICMP_UGT ||
                               Cmp->getPredicate() == llvm::ICmpInst::ICMP_SGE ||
                               Cmp->getPredicate() == llvm::ICmpInst::ICMP_UGE) {
                        BoundedDest = BI->getSuccessor(1);
                    }
                }

                if (BoundedDest && DT.dominates(BoundedDest, StoreBB)) {
                    return true;
                }
            }
        }
    }
    return false;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE134() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty()) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::FormatString) {
                    if (SensitiveOp && Solver.isTaintedAt(&I, SensitiveOp)) {
                        VulnerabilityFinding Finding;
                        Finding.cweId = "CWE-134";
                        Finding.description = "Uncontrolled Format String: attacker-controlled data used as format specifier in printf/snprintf";
                        Finding.function = &F;
                        Finding.sinkInst = &I;
                        Finding.sensitiveOperand = SensitiveOp;

                        const TaintFact *Fact = Solver.getTaintFactAt(&I, SensitiveOp);
                        if (Fact) {
                            Finding.sourceKind = Fact->getSource();
                            Finding.sourceInst = Fact->getSourceInst();
                        }
                        Finding.trace = Solver.getTaintTrace(&I, SensitiveOp);
                        extractSourceLocation(&I, Finding.filename, Finding.lineNumber);

                        Results.push_back(Finding);
                    }
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE369() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty()) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::Divisor) {
                    if (SensitiveOp && Solver.isTaintedAt(&I, SensitiveOp)) {
                        // Check dominating non-zero branch check
                        if (!isDivisorGuarded(&I, SensitiveOp)) {
                            VulnerabilityFinding Finding;
                            Finding.cweId = "CWE-369";
                            Finding.description = "Divide By Zero: tainted denominator without dominating non-zero sanitizer guard";
                            Finding.function = &F;
                            Finding.sinkInst = &I;
                            Finding.sensitiveOperand = SensitiveOp;

                            const TaintFact *Fact = Solver.getTaintFactAt(&I, SensitiveOp);
                            if (Fact) {
                                Finding.sourceKind = Fact->getSource();
                                Finding.sourceInst = Fact->getSourceInst();
                            }
                            Finding.trace = Solver.getTaintTrace(&I, SensitiveOp);
                            extractSourceLocation(&I, Finding.filename, Finding.lineNumber);

                            Results.push_back(Finding);
                        }
                    }
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE121() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty()) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::StackStore) {
                    const auto *SI = llvm::cast<llvm::StoreInst>(&I);
                    const llvm::Value *Ptr = SI->getPointerOperand();

                    // Check if pointer or any offset operand is tainted
                    const llvm::Value *TaintedIdx = nullptr;
                    if (const auto *ITP = llvm::dyn_cast<llvm::IntToPtrInst>(Ptr)) {
                        const llvm::Value *IntVal = ITP->getOperand(0);
                        if (const auto *BO = llvm::dyn_cast<llvm::BinaryOperator>(IntVal)) {
                            const llvm::Value *Candidate = nullptr;
                            if (Solver.isTaintedAt(&I, BO->getOperand(1))) {
                                Candidate = BO->getOperand(1);
                            } else if (Solver.isTaintedAt(&I, BO->getOperand(0))) {
                                Candidate = BO->getOperand(0);
                            }

                            if (Candidate) {
                                if (const auto *ScaledBO = llvm::dyn_cast<llvm::BinaryOperator>(Candidate)) {
                                    if (ScaledBO->getOpcode() == llvm::Instruction::Shl ||
                                        ScaledBO->getOpcode() == llvm::Instruction::Mul) {
                                        if (Solver.isTaintedAt(&I, ScaledBO->getOperand(0))) {
                                            Candidate = ScaledBO->getOperand(0);
                                        }
                                    }
                                }
                                TaintedIdx = Candidate->stripPointerCasts();
                            }
                        } else if (Solver.isTaintedAt(&I, IntVal)) {
                            TaintedIdx = IntVal->stripPointerCasts();
                        }
                    } else if (const auto *GEP = llvm::dyn_cast<llvm::GetElementPtrInst>(Ptr)) {
                        for (unsigned idx = 1; idx < GEP->getNumOperands(); ++idx) {
                            if (Solver.isTaintedAt(&I, GEP->getOperand(idx))) {
                                TaintedIdx = GEP->getOperand(idx)->stripPointerCasts();
                                break;
                            }
                        }
                    } else if (Solver.isTaintedAt(&I, Ptr)) {
                        TaintedIdx = Ptr;
                    }

                    if (TaintedIdx && !isIndexGuarded(&I, TaintedIdx)) {
                        VulnerabilityFinding Finding;
                        Finding.cweId = "CWE-121";
                        Finding.description = "Stack Buffer Overflow: tainted array index offset used in store without dominating upper-bound guard";
                        Finding.function = &F;
                        Finding.sinkInst = &I;
                        Finding.sensitiveOperand = TaintedIdx;

                        const TaintFact *Fact = Solver.getTaintFactAt(&I, TaintedIdx);
                        if (Fact) {
                            Finding.sourceKind = Fact->getSource();
                            Finding.sourceInst = Fact->getSourceInst();
                        }
                        Finding.trace = Solver.getTaintTrace(&I, TaintedIdx);
                        extractSourceLocation(&I, Finding.filename, Finding.lineNumber);

                        Results.push_back(Finding);
                    }
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkAll() {
    Findings.clear();

    auto V134 = checkCWE134();
    Findings.insert(Findings.end(), V134.begin(), V134.end());

    auto V369 = checkCWE369();
    Findings.insert(Findings.end(), V369.begin(), V369.end());

    auto V121 = checkCWE121();
    Findings.insert(Findings.end(), V121.begin(), V121.end());

    return Findings;
}

void TaintChecker::dumpFindings(llvm::raw_ostream &OS) const {
    OS << "=== Security Vulnerability Findings ===\n";
    OS << "  Total Findings: " << Findings.size() << "\n\n";

    for (size_t i = 0; i < Findings.size(); ++i) {
        const auto &F = Findings[i];
        OS << "Finding #" << (i + 1) << ": " << F.toString() << "\n";
        OS << "  Source Type: " << toString(F.sourceKind) << "\n";
        OS << "  Trace Steps: " << F.trace.size() << "\n";
        for (size_t t = 0; t < F.trace.size(); ++t) {
            OS << "    [" << t << "] " << *F.trace[t] << "\n";
        }
        OS << "\n";
    }
}

void TaintChecker::dumpJSON(llvm::raw_ostream &OS) const {
    OS << "{\n";
    OS << "  \"total_findings\": " << Findings.size() << ",\n";
    OS << "  \"findings\": [\n";
    for (size_t i = 0; i < Findings.size(); ++i) {
        const auto &F = Findings[i];
        OS << "    {\n";
        OS << "      \"cwe\": \"" << F.cweId << "\",\n";
        OS << "      \"description\": \"" << F.description << "\",\n";
        OS << "      \"function\": \"" << (F.function ? F.function->getName().str() : "") << "\",\n";
        OS << "      \"source\": \"" << toString(F.sourceKind) << "\",\n";
        OS << "      \"file\": \"" << F.filename << "\",\n";
        OS << "      \"line\": " << F.lineNumber << ",\n";
        OS << "      \"trace_length\": " << F.trace.size() << "\n";
        OS << "    }" << (i + 1 < Findings.size() ? "," : "") << "\n";
    }
    OS << "  ]\n";
    OS << "}\n";
}

bool TaintChecker::writeJSON(const std::string &Path) const {
    std::error_code EC;
    llvm::raw_fd_ostream OS(Path, EC, llvm::sys::fs::OF_Text);
    if (EC) return false;
    dumpJSON(OS);
    return true;
}

} // namespace wasm_analysis
