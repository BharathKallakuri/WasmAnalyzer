#include "TaintChecker.h"
#include "TaintFlowFunctions.h"

#include <llvm/ADT/SmallPtrSet.h>
#include <llvm/ADT/SmallVector.h>
#include <llvm/Analysis/LoopInfo.h>
#include <llvm/IR/CFG.h>
#include <llvm/IR/Constants.h>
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

static llvm::StringRef stripDollarPrefix(llvm::StringRef Name) {
    if (Name.startswith("$")) Name = Name.drop_front(1);
    return Name;
}

bool TaintChecker::isLibcStubFunction(const llvm::Function &F) {
    llvm::StringRef Name = stripDollarPrefix(F.getName());
    return Name == "atoi" || Name == "atol" || Name == "atoll" ||
           Name == "strtol" || Name == "strtoul" || Name == "strtoll" ||
           Name == "strtoull" || Name == "fgets" || Name == "gets" ||
           Name == "fread" || Name == "read" || Name == "__read_chk" ||
           Name == "recv" || Name == "recvfrom" || Name == "scanf" ||
           Name == "__isoc99_scanf" || Name == "fscanf" ||
           Name == "__isoc99_fscanf" || Name == "sscanf" ||
           Name == "__isoc99_sscanf" || Name == "getchar" || Name == "getc" ||
           Name == "fgetc" || Name == "getenv" || Name == "printf" ||
           Name == "vprintf" || Name == "fprintf" || Name == "vfprintf" ||
           Name == "dprintf" || Name == "snprintf" || Name == "vsnprintf" ||
           Name == "strlen" || Name == "strcpy" || Name == "strncpy" ||
           Name == "strcat" || Name == "strncat" || Name == "memcpy" ||
           Name == "memmove" || Name == "memset" || Name == "strstr" ||
           Name == "strchr" || Name == "system" || Name == "popen" ||
           Name == "fopen" || Name == "open" || Name == "freopen" ||
           Name == "fclose" || Name == "exit" ||
           Name == "malloc" || Name == "calloc" || Name == "realloc" ||
           Name == "free" || Name == "rand" || Name == "srand" ||
           Name == "time" || Name == "printLine" || Name == "printIntLine" ||
           Name == "printHexCharLine" || Name == "printFloatLine" ||
           Name == "printShortLine" ||
           Name == "globalReturnsTrue" || Name == "globalReturnsFalse" ||
           Name == "globalReturnsTrueOrFalse" || Name == "__wasm_call_ctors";
}

static bool tracesToPointerBase(const llvm::Value *V, unsigned Depth = 0) {
    if (!V || Depth > 3) return false;
    V = V->stripPointerCasts();
    if (llvm::isa<llvm::PtrToIntInst>(V) || llvm::isa<llvm::AllocaInst>(V) ||
        llvm::isa<llvm::GlobalVariable>(V)) {
        return true;
    }
    if (const auto *BO = llvm::dyn_cast<llvm::BinaryOperator>(V)) {
        if (BO->getOpcode() == llvm::Instruction::Add ||
            BO->getOpcode() == llvm::Instruction::Sub) {
            return tracesToPointerBase(BO->getOperand(0), Depth + 1) ||
                   tracesToPointerBase(BO->getOperand(1), Depth + 1);
        }
    }
    return false;
}

bool TaintChecker::isPointerArithmetic(const llvm::BinaryOperator *BO) {
    if (!BO) return false;
    for (const llvm::User *U : BO->users()) {
        if (llvm::isa<llvm::IntToPtrInst>(U) || llvm::isa<llvm::PtrToIntInst>(U) ||
            llvm::isa<llvm::GetElementPtrInst>(U)) {
            return true;
        }
    }
    return tracesToPointerBase(BO->getOperand(0)) ||
           tracesToPointerBase(BO->getOperand(1));
}

VulnerabilityFinding TaintChecker::makeFinding(const std::string &CweId,
                                               const std::string &Description,
                                               const llvm::Function *F,
                                               const llvm::Instruction *SinkInst,
                                               const llvm::Value *SensitiveOp) const {
    VulnerabilityFinding Finding;
    Finding.cweId = CweId;
    Finding.description = Description;
    Finding.function = F;
    Finding.sinkInst = SinkInst;
    Finding.sensitiveOperand = SensitiveOp;

    const TaintFact *Fact = Solver.getTaintFactAt(SinkInst, SensitiveOp);
    if (Fact) {
        Finding.sourceKind = Fact->getSource();
        Finding.sourceInst = Fact->getSourceInst();
    }
    Finding.trace = Solver.getTaintTrace(SinkInst, SensitiveOp);
    extractSourceLocation(SinkInst, Finding.filename, Finding.lineNumber);
    return Finding;
}

const llvm::Value *TaintChecker::extractTaintedIndex(const llvm::Instruction *I,
                                                     const llvm::Value *Ptr,
                                                     bool *IsSubOffsetOut) const {
    if (IsSubOffsetOut) *IsSubOffsetOut = false;
    if (!I || !Ptr) return nullptr;

    auto isNonBufferTaint = [&](const llvm::Value *V) -> bool {
        const TaintFact *F = Solver.getTaintFactAt(I, V);
        return F && F->getDataKind() != TaintDataKind::Buffer;
    };

    if (const auto *ITP = llvm::dyn_cast<llvm::IntToPtrInst>(Ptr)) {
        const llvm::Value *IntVal = ITP->getOperand(0);
        if (const auto *BO = llvm::dyn_cast<llvm::BinaryOperator>(IntVal)) {
            const llvm::Value *Candidate = nullptr;
            if (Solver.isTaintedAt(I, BO->getOperand(1))) {
                Candidate = BO->getOperand(1);
                if (IsSubOffsetOut && BO->getOpcode() == llvm::Instruction::Sub) {
                    *IsSubOffsetOut = true;
                }
            } else if (Solver.isTaintedAt(I, BO->getOperand(0)) &&
                       isNonBufferTaint(BO->getOperand(0))) {
                Candidate = BO->getOperand(0);
            }

            if (Candidate) {
                if (const auto *ScaledBO = llvm::dyn_cast<llvm::BinaryOperator>(Candidate)) {
                    if (ScaledBO->getOpcode() == llvm::Instruction::Shl ||
                        ScaledBO->getOpcode() == llvm::Instruction::Mul) {
                        if (Solver.isTaintedAt(I, ScaledBO->getOperand(0))) {
                            Candidate = ScaledBO->getOperand(0);
                        }
                    }
                }
                return Candidate->stripPointerCasts();
            }
        } else if (Solver.isTaintedAt(I, IntVal) && isNonBufferTaint(IntVal)) {
            return IntVal->stripPointerCasts();
        }
    } else if (const auto *GEP = llvm::dyn_cast<llvm::GetElementPtrInst>(Ptr)) {
        for (unsigned idx = 1; idx < GEP->getNumOperands(); ++idx) {
            if (Solver.isTaintedAt(I, GEP->getOperand(idx))) {
                return GEP->getOperand(idx)->stripPointerCasts();
            }
        }
    } else if (Solver.isTaintedAt(I, Ptr) && isNonBufferTaint(Ptr)) {
        return Ptr;
    }

    return nullptr;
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

static void collectFCmpInsts(const llvm::Value *Cond,
                             std::vector<const llvm::FCmpInst*> &FCmps) {
    if (!Cond) return;
    if (const auto *FCmp = llvm::dyn_cast<llvm::FCmpInst>(Cond)) {
        FCmps.push_back(FCmp);
    } else if (const auto *BO = llvm::dyn_cast<llvm::BinaryOperator>(Cond)) {
        if (BO->getOpcode() == llvm::Instruction::Or ||
            BO->getOpcode() == llvm::Instruction::And) {
            collectFCmpInsts(BO->getOperand(0), FCmps);
            collectFCmpInsts(BO->getOperand(1), FCmps);
        }
    }
}

llvm::DominatorTree &TaintChecker::getDomTree(const llvm::Function *F) const {
    auto &DT = DTCache[F];
    if (!DT) {
        DT = std::make_unique<llvm::DominatorTree>(const_cast<llvm::Function&>(*F));
    }
    return *DT;
}

static bool hasInterveningSlotWrite(const llvm::LoadInst *CmpLoad,
                                      const llvm::Instruction *SinkInst,
                                      const llvm::DominatorTree &DT) {
    if (!CmpLoad || !SinkInst || !DT.dominates(CmpLoad, SinkInst)) {
        return true;
    }

    const llvm::Value *CmpPtr = CmpLoad->getPointerOperand();
    const llvm::Value *SlotBase = nullptr;
    int64_t SlotOff = 0;
    bool HasSlot = TaintFlowFunctions::resolveStackOffset(CmpPtr, SlotBase, SlotOff);

    auto writesTargetSlot = [&](const llvm::Instruction &I) -> bool {
        if (const auto *SI = llvm::dyn_cast<llvm::StoreInst>(&I)) {
            const llvm::Value *SPtr = SI->getPointerOperand();
            if (SPtr == CmpPtr) return true;
            if (HasSlot) {
                const llvm::Value *SBase = nullptr;
                int64_t SOff = 0;
                if (TaintFlowFunctions::resolveStackOffset(SPtr, SBase, SOff) &&
                    SBase == SlotBase && SOff == SlotOff) {
                    return true;
                }
            }
        } else if (const auto *CB = llvm::dyn_cast<llvm::CallBase>(&I)) {
            for (unsigned i = 0; i < CB->arg_size(); ++i) {
                const llvm::Value *Arg = CB->getArgOperand(i);
                if (Arg == CmpPtr) return true;
                if (HasSlot) {
                    const llvm::Value *ABase = nullptr;
                    int64_t AOff = 0;
                    if (TaintFlowFunctions::resolveStackOffset(Arg, ABase, AOff) &&
                        ABase == SlotBase && AOff == SlotOff) {
                        return true;
                    }
                }
            }
        }
        return false;
    };

    const llvm::BasicBlock *CmpBB = CmpLoad->getParent();
    const llvm::BasicBlock *SinkBB = SinkInst->getParent();

    if (CmpBB == SinkBB) {
        for (auto It = SinkInst->getIterator(); It != CmpLoad->getIterator();) {
            --It;
            if (&*It == CmpLoad) break;
            if (writesTargetSlot(*It)) return true;
        }
        return false;
    }

    // Check SinkBB backwards up to its start
    for (auto It = SinkInst->getIterator(); It != SinkBB->begin();) {
        --It;
        if (writesTargetSlot(*It)) return true;
    }

    llvm::SmallVector<const llvm::BasicBlock*, 8> Worklist;
    llvm::SmallPtrSet<const llvm::BasicBlock*, 16> Visited;
    Visited.insert(SinkBB);
    for (const llvm::BasicBlock *Pred : llvm::predecessors(SinkBB)) {
        if (DT.dominates(CmpBB, Pred)) {
            Worklist.push_back(Pred);
        }
    }

    while (!Worklist.empty()) {
        const llvm::BasicBlock *BB = Worklist.pop_back_val();
        if (!Visited.insert(BB).second) continue;

        if (BB == CmpBB) {
            for (auto It = BB->end(); It != BB->begin();) {
                --It;
                if (&*It == CmpLoad) break;
                if (writesTargetSlot(*It)) return true;
            }
            continue;
        }

        for (const llvm::Instruction &I : *BB) {
            if (writesTargetSlot(I)) return true;
        }

        for (const llvm::BasicBlock *Pred : llvm::predecessors(BB)) {
            if (DT.dominates(CmpBB, Pred) && !Visited.count(Pred)) {
                Worklist.push_back(Pred);
            }
        }
    }

    return false;
}

static bool isSameValueOrStackLoad(const llvm::Value *A,
                                   const llvm::Value *B,
                                   const llvm::Instruction *SinkInst,
                                   const llvm::DominatorTree &DT) {
    if (!A || !B) return false;
    const llvm::Value *SA = A->stripPointerCasts();
    const llvm::Value *SB = B->stripPointerCasts();
    if (A == B || SA == SB || SA == B || A == SB) return true;

    const auto *LA = llvm::dyn_cast<llvm::LoadInst>(SA);
    const auto *LB = llvm::dyn_cast<llvm::LoadInst>(SB);
    if (LA && LB) {
        bool SameSlot = (LA->getPointerOperand() == LB->getPointerOperand());
        if (!SameSlot) {
            const llvm::Value *BaseA = nullptr, *BaseB = nullptr;
            int64_t OffA = 0, OffB = 0;
            if (TaintFlowFunctions::resolveStackOffset(LA->getPointerOperand(), BaseA, OffA) &&
                TaintFlowFunctions::resolveStackOffset(LB->getPointerOperand(), BaseB, OffB)) {
                SameSlot = (BaseA == BaseB && OffA == OffB);
            }
        }
        if (SameSlot) {
            return !hasInterveningSlotWrite(LA, SinkInst, DT);
        }
    }
    return false;
}

bool TaintChecker::hasDominatingBoundCheck(const llvm::Instruction *SinkInst,
                                           const llvm::Value *Val,
                                           BoundCheckKind Kind,
                                           const llvm::Loop *ExcludeLoop) const {
    if (!SinkInst || !Val) return false;
    const llvm::Function *F = SinkInst->getFunction();
    if (!F) return false;

    llvm::DominatorTree &DT = getDomTree(F);
    const llvm::BasicBlock *SinkBB = SinkInst->getParent();

    for (const llvm::BasicBlock &BB : *F) {
        if (ExcludeLoop && ExcludeLoop->contains(&BB)) continue;

        const auto *BI = llvm::dyn_cast<llvm::BranchInst>(BB.getTerminator());
        if (!BI || !BI->isConditional()) continue;

        // Also handle floating-point non-zero checks for fdiv
        if (Kind == BoundCheckKind::NonZero) {
            std::vector<const llvm::FCmpInst*> FCmps;
            collectFCmpInsts(BI->getCondition(), FCmps);
            for (const auto *FCmp : FCmps) {
                const llvm::Value *Op0 = FCmp->getOperand(0)->stripPointerCasts();
                const llvm::Value *Op1 = FCmp->getOperand(1)->stripPointerCasts();
                const auto *ConstFP = llvm::dyn_cast<llvm::ConstantFP>(Op1);
                const llvm::Value *VarOp = Op0;
                if (!ConstFP) {
                    ConstFP = llvm::dyn_cast<llvm::ConstantFP>(Op0);
                    VarOp = Op1;
                }
                if (ConstFP && ConstFP->isZero() &&
                    isSameValueOrStackLoad(VarOp, Val, SinkInst, DT)) {
                    llvm::BasicBlock *NonZeroDest = nullptr;
                    auto Pred = FCmp->getPredicate();
                    if (Pred == llvm::FCmpInst::FCMP_ONE || Pred == llvm::FCmpInst::FCMP_UNE ||
                        Pred == llvm::FCmpInst::FCMP_OGT || Pred == llvm::FCmpInst::FCMP_OLT) {
                        NonZeroDest = BI->getSuccessor(0);
                    } else if (Pred == llvm::FCmpInst::FCMP_OEQ || Pred == llvm::FCmpInst::FCMP_UEQ) {
                        NonZeroDest = BI->getSuccessor(1);
                    }
                    if (NonZeroDest && DT.dominates(NonZeroDest, SinkBB)) {
                        return true;
                    }
                }
            }
        }

        std::vector<const llvm::ICmpInst*> Cmps;
        bool IsOr = false;
        collectCmpInsts(BI->getCondition(), Cmps, IsOr);

        for (const auto *Cmp : Cmps) {
            const llvm::Value *Op0 = Cmp->getOperand(0)->stripPointerCasts();
            const llvm::Value *Op1 = Cmp->getOperand(1)->stripPointerCasts();

            const auto *ConstOp = llvm::dyn_cast<llvm::ConstantInt>(Op1);
            const llvm::Value *VarOp = Op0;
            llvm::ICmpInst::Predicate Pred = Cmp->getPredicate();
            if (!ConstOp) {
                ConstOp = llvm::dyn_cast<llvm::ConstantInt>(Op0);
                VarOp = Op1;
                Pred = Cmp->getSwappedPredicate();
            }

            if (!ConstOp || !isSameValueOrStackLoad(VarOp, Val, SinkInst, DT)) {
                continue;
            }

            llvm::BasicBlock *SafeDest = nullptr;
            switch (Kind) {
            case BoundCheckKind::NonZero:
                if (ConstOp->isZero()) {
                    if (Pred == llvm::ICmpInst::ICMP_NE ||
                        Pred == llvm::ICmpInst::ICMP_SGT ||
                        Pred == llvm::ICmpInst::ICMP_UGT) {
                        SafeDest = BI->getSuccessor(0);
                    } else if (Pred == llvm::ICmpInst::ICMP_EQ) {
                        SafeDest = BI->getSuccessor(1);
                    }
                }
                break;

            case BoundCheckKind::UpperBound:
                if (IsOr) {
                    if (Pred == llvm::ICmpInst::ICMP_SGT ||
                        Pred == llvm::ICmpInst::ICMP_UGT ||
                        Pred == llvm::ICmpInst::ICMP_SGE ||
                        Pred == llvm::ICmpInst::ICMP_UGE) {
                        SafeDest = BI->getSuccessor(1);
                    } else if (Pred == llvm::ICmpInst::ICMP_EQ &&
                               ConstOp->getValue().isMaxSignedValue()) {
                        SafeDest = BI->getSuccessor(1);
                    }
                } else {
                    if (Pred == llvm::ICmpInst::ICMP_SLT ||
                        Pred == llvm::ICmpInst::ICMP_ULT ||
                        Pred == llvm::ICmpInst::ICMP_SLE ||
                        Pred == llvm::ICmpInst::ICMP_ULE) {
                        SafeDest = BI->getSuccessor(0);
                    } else if (Pred == llvm::ICmpInst::ICMP_SGT ||
                               Pred == llvm::ICmpInst::ICMP_UGT ||
                               Pred == llvm::ICmpInst::ICMP_SGE ||
                               Pred == llvm::ICmpInst::ICMP_UGE) {
                        SafeDest = BI->getSuccessor(1);
                    } else if (Pred == llvm::ICmpInst::ICMP_NE &&
                               ConstOp->getValue().isMaxSignedValue()) {
                        SafeDest = BI->getSuccessor(0);
                    } else if (Pred == llvm::ICmpInst::ICMP_EQ &&
                               ConstOp->getValue().isMaxSignedValue()) {
                        SafeDest = BI->getSuccessor(1);
                    }
                }
                break;

            case BoundCheckKind::LowerBound:
                if (IsOr) {
                    if (Pred == llvm::ICmpInst::ICMP_SLT ||
                        Pred == llvm::ICmpInst::ICMP_ULT ||
                        Pred == llvm::ICmpInst::ICMP_SLE ||
                        Pred == llvm::ICmpInst::ICMP_ULE) {
                        SafeDest = BI->getSuccessor(1);
                    } else if (Pred == llvm::ICmpInst::ICMP_EQ &&
                               ConstOp->getValue().isMinSignedValue()) {
                        SafeDest = BI->getSuccessor(1);
                    }
                } else {
                    if (Pred == llvm::ICmpInst::ICMP_SGT ||
                        Pred == llvm::ICmpInst::ICMP_UGT ||
                        Pred == llvm::ICmpInst::ICMP_SGE ||
                        Pred == llvm::ICmpInst::ICMP_UGE) {
                        SafeDest = BI->getSuccessor(0);
                    } else if (Pred == llvm::ICmpInst::ICMP_SLT ||
                               Pred == llvm::ICmpInst::ICMP_ULT ||
                               Pred == llvm::ICmpInst::ICMP_SLE ||
                               Pred == llvm::ICmpInst::ICMP_ULE) {
                        SafeDest = BI->getSuccessor(1);
                    } else if (Pred == llvm::ICmpInst::ICMP_NE &&
                               ConstOp->getValue().isMinSignedValue()) {
                        SafeDest = BI->getSuccessor(0);
                    } else if (Pred == llvm::ICmpInst::ICMP_EQ &&
                               ConstOp->getValue().isMinSignedValue()) {
                        SafeDest = BI->getSuccessor(1);
                    }
                }
                break;

            case BoundCheckKind::NonNegative: {
                int64_t CVal = ConstOp->getSExtValue();
                if ((Pred == llvm::ICmpInst::ICMP_SGE && CVal >= 0) ||
                    (Pred == llvm::ICmpInst::ICMP_SGT && CVal >= -1)) {
                    SafeDest = BI->getSuccessor(0);
                } else if ((Pred == llvm::ICmpInst::ICMP_SLT && CVal >= 0) ||
                           (Pred == llvm::ICmpInst::ICMP_SLE && CVal >= -1)) {
                    SafeDest = BI->getSuccessor(1);
                }
                break;
            }
            }

            if (SafeDest && DT.dominates(SafeDest, SinkBB)) {
                return true;
            }
        }
    }
    return false;
}

bool TaintChecker::isDivisorGuarded(const llvm::Instruction *DivInst, const llvm::Value *Divisor) const {
    return hasDominatingBoundCheck(DivInst, Divisor, BoundCheckKind::NonZero);
}

bool TaintChecker::isIndexGuarded(const llvm::Instruction *StoreInst, const llvm::Value *Index) const {
    return hasDominatingBoundCheck(StoreInst, Index, BoundCheckKind::UpperBound);
}

bool TaintChecker::isNonNegativeGuarded(const llvm::Instruction *Inst, const llvm::Value *Val) const {
    if (hasDominatingBoundCheck(Inst, Val, BoundCheckKind::NonNegative)) {
        return true;
    }
    if (const auto *CI = llvm::dyn_cast<llvm::CastInst>(Val)) {
        return hasDominatingBoundCheck(Inst, CI->getOperand(0), BoundCheckKind::NonNegative);
    }
    return false;
}

bool TaintChecker::isPathSanitized(const llvm::Instruction *SinkInst, const llvm::Value *PathVal) const {
    if (!SinkInst || !PathVal) return false;
    const llvm::Function *F = SinkInst->getFunction();
    if (!F) return false;

    llvm::DominatorTree &DT = getDomTree(F);
    const llvm::BasicBlock *SinkBB = SinkInst->getParent();

    for (const llvm::BasicBlock &BB : *F) {
        for (const llvm::Instruction &I : BB) {
            if (const auto *CB = llvm::dyn_cast<llvm::CallBase>(&I)) {
                if (const llvm::Function *Callee = CB->getCalledFunction()) {
                    llvm::StringRef Name = stripDollarPrefix(Callee->getName());
                    if ((Name == "strstr" || Name == "strchr") && CB->arg_size() >= 1 &&
                        CB->getArgOperand(0) == PathVal) {
                        if (DT.dominates(&BB, SinkBB) && &BB != SinkBB) {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE134() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::FormatString) {
                    if (SensitiveOp && Solver.isTaintedAt(&I, SensitiveOp)) {
                        Results.push_back(makeFinding(
                            "CWE-134",
                            "Uncontrolled Format String: attacker-controlled data used as format specifier in printf/snprintf",
                            &F, &I, SensitiveOp));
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
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::Divisor) {
                    if (SensitiveOp && Solver.isTaintedAt(&I, SensitiveOp) &&
                        !isDivisorGuarded(&I, SensitiveOp)) {
                        Results.push_back(makeFinding(
                            "CWE-369",
                            "Divide By Zero: tainted denominator without dominating non-zero sanitizer guard",
                            &F, &I, SensitiveOp));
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
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (!isSinkInstruction(&I, SK, SensitiveOp)) continue;

                if (SK == SinkKind::StackStore) {
                    const auto *SI = llvm::cast<llvm::StoreInst>(&I);
                    const llvm::Value *TaintedIdx = extractTaintedIndex(&I, SI->getPointerOperand());
                    if (TaintedIdx && !isIndexGuarded(&I, TaintedIdx)) {
                        Results.push_back(makeFinding(
                            "CWE-121",
                            "Stack Buffer Overflow: tainted array index offset used in store without dominating upper-bound guard",
                            &F, &I, TaintedIdx));
                    }
                } else if (SK == SinkKind::BufferCopy) {
                    const auto *CB = llvm::cast<llvm::CallBase>(&I);
                    const llvm::Function *Callee = CB->getCalledFunction();
                    if (!Callee) continue;
                    llvm::StringRef Name = stripDollarPrefix(Callee->getName());

                    if ((Name == "strcpy" || Name == "strcat") && CB->arg_size() >= 2) {
                        const llvm::Value *Src = CB->getArgOperand(1);
                        if (Solver.isTaintedAt(&I, Src)) {
                            Results.push_back(makeFinding(
                                "CWE-121",
                                "Stack Buffer Overflow: unbounded string copy from tainted source buffer",
                                &F, &I, Src));
                        }
                    } else if ((Name == "memcpy" || Name == "memmove" ||
                                Name == "strncpy" || Name == "strncat" ||
                                Name.startswith("llvm.memcpy.") ||
                                Name.startswith("llvm.memmove.")) &&
                               CB->arg_size() >= 3) {
                        const llvm::Value *LenOp = CB->getArgOperand(2);
                        if (Solver.isTaintedAt(&I, LenOp) && !isIndexGuarded(&I, LenOp)) {
                            Results.push_back(makeFinding(
                                "CWE-121",
                                "Stack Buffer Overflow: buffer copy using tainted length without dominating upper-bound guard",
                                &F, &I, LenOp));
                        }
                    }
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE78() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::CommandInjection) {
                    if (SensitiveOp && Solver.isTaintedAt(&I, SensitiveOp)) {
                        Results.push_back(makeFinding(
                            "CWE-78",
                            "OS Command Injection: attacker-controlled command string passed to system/popen/exec",
                            &F, &I, SensitiveOp));
                    }
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE23() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::PathTraversal) {
                    if (SensitiveOp && Solver.isTaintedAt(&I, SensitiveOp) &&
                        !isPathSanitized(&I, SensitiveOp)) {
                        Results.push_back(makeFinding(
                            "CWE-23",
                            "Path Traversal (CWE-23/CWE-36): attacker-controlled path passed to file open/access sink",
                            &F, &I, SensitiveOp));
                    }
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE124() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::StackStore) {
                    const auto *SI = llvm::cast<llvm::StoreInst>(&I);
                    bool IsSubOffset = false;
                    const llvm::Value *TaintedIdx =
                        extractTaintedIndex(&I, SI->getPointerOperand(), &IsSubOffset);
                    if (TaintedIdx && !isNonNegativeGuarded(&I, TaintedIdx) &&
                        (IsSubOffset || isIndexGuarded(&I, TaintedIdx))) {
                        Results.push_back(makeFinding(
                            "CWE-124",
                            "Buffer Underwrite: tainted negative or lower-unguarded index offset used in store",
                            &F, &I, TaintedIdx));
                    }
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE126() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::BufferRead) {
                    const auto *LI = llvm::cast<llvm::LoadInst>(&I);
                    const llvm::Value *TaintedIdx = extractTaintedIndex(&I, LI->getPointerOperand());
                    if (TaintedIdx && !isIndexGuarded(&I, TaintedIdx)) {
                        Results.push_back(makeFinding(
                            "CWE-126",
                            "Buffer Over-read: tainted index offset used in load without dominating upper-bound guard",
                            &F, &I, TaintedIdx));
                    }
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE127() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::BufferRead) {
                    const auto *LI = llvm::cast<llvm::LoadInst>(&I);
                    bool IsSubOffset = false;
                    const llvm::Value *TaintedIdx =
                        extractTaintedIndex(&I, LI->getPointerOperand(), &IsSubOffset);
                    if (TaintedIdx && !isNonNegativeGuarded(&I, TaintedIdx) &&
                        (IsSubOffset || isIndexGuarded(&I, TaintedIdx))) {
                        Results.push_back(makeFinding(
                            "CWE-127",
                            "Buffer Under-read: tainted negative or lower-unguarded index offset used in load",
                            &F, &I, TaintedIdx));
                    }
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE190() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::IntegerOverflow) {
                    const auto *BO = llvm::cast<llvm::BinaryOperator>(&I);
                    if (isPointerArithmetic(BO)) continue;

                    const llvm::Value *TaintedOp = nullptr;
                    if (Solver.isTaintedAt(&I, BO->getOperand(0))) {
                        TaintedOp = BO->getOperand(0);
                    } else if (Solver.isTaintedAt(&I, BO->getOperand(1))) {
                        TaintedOp = BO->getOperand(1);
                    }

                    if (TaintedOp &&
                        !hasDominatingBoundCheck(&I, TaintedOp, BoundCheckKind::UpperBound)) {
                        Results.push_back(makeFinding(
                            "CWE-190",
                            "Integer Overflow: tainted scalar used in add/mul without dominating upper-bound guard",
                            &F, &I, TaintedOp));
                    }
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE191() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                SinkKind SK;
                const llvm::Value *SensitiveOp = nullptr;
                if (isSinkInstruction(&I, SK, SensitiveOp) && SK == SinkKind::IntegerUnderflow) {
                    const auto *BO = llvm::cast<llvm::BinaryOperator>(&I);
                    if (isPointerArithmetic(BO)) continue;

                    const llvm::Value *TaintedOp = nullptr;
                    if (Solver.isTaintedAt(&I, BO->getOperand(0))) {
                        TaintedOp = BO->getOperand(0);
                    } else if (Solver.isTaintedAt(&I, BO->getOperand(1))) {
                        TaintedOp = BO->getOperand(1);
                    }

                    if (TaintedOp &&
                        !hasDominatingBoundCheck(&I, TaintedOp, BoundCheckKind::LowerBound)) {
                        Results.push_back(makeFinding(
                            "CWE-191",
                            "Integer Underflow: tainted scalar used in subtraction without dominating lower-bound guard",
                            &F, &I, TaintedOp));
                    }
                }
            }
        }
    }
    return Results;
}

static const llvm::Value *getSizeArgForConversionSink(const llvm::CallBase *CB) {
    if (!CB) return nullptr;
    const llvm::Function *Callee = CB->getCalledFunction();
    if (!Callee) return nullptr;
    llvm::StringRef Name = stripDollarPrefix(Callee->getName());

    if ((Name == "malloc" || Name == "calloc") && CB->arg_size() >= 1) {
        return CB->getArgOperand(0);
    }
    if ((Name == "realloc" || Name == "fgets") && CB->arg_size() >= 2) {
        return CB->getArgOperand(1);
    }
    if ((Name == "memcpy" || Name == "memmove" || Name == "strncpy" ||
         Name == "strncat" || Name == "memset" || Name == "read" ||
         Name == "recv" || Name.startswith("llvm.memcpy.") ||
         Name.startswith("llvm.memmove.") || Name.startswith("llvm.memset.")) &&
        CB->arg_size() >= 3) {
        return CB->getArgOperand(2);
    }
    return nullptr;
}

std::vector<VulnerabilityFinding> TaintChecker::checkSignConversion(bool ExpectSExt,
                                                                    const char *CweId,
                                                                    const char *Description) const {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                const auto *CB = llvm::dyn_cast<llvm::CallBase>(&I);
                if (!CB) continue;
                const llvm::Value *SizeOp = getSizeArgForConversionSink(CB);
                if (!SizeOp || llvm::isa<llvm::SExtInst>(SizeOp) != ExpectSExt) continue;

                if (Solver.isTaintedAt(&I, SizeOp) && !isNonNegativeGuarded(&I, SizeOp)) {
                    Results.push_back(makeFinding(CweId, Description, &F, &I, SizeOp));
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE194() {
    return checkSignConversion(
        /*ExpectSExt=*/true,
        "CWE-194",
        "Unexpected Sign Extension: sign-extended tainted value used as size argument without non-negative guard");
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE195() {
    return checkSignConversion(
        /*ExpectSExt=*/false,
        "CWE-195",
        "Signed to Unsigned Conversion Error: tainted signed value used as size argument without non-negative guard");
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE197() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                if (const auto *TI = llvm::dyn_cast<llvm::TruncInst>(&I)) {
                    const llvm::Value *Src = TI->getOperand(0);
                    if (Solver.isTaintedAt(&I, Src)) {
                        bool Guarded = hasDominatingBoundCheck(&I, Src, BoundCheckKind::UpperBound);
                        if (!Guarded) {
                            if (const auto *CI = llvm::dyn_cast<llvm::CastInst>(Src)) {
                                Guarded = hasDominatingBoundCheck(&I, CI->getOperand(0),
                                                                  BoundCheckKind::UpperBound);
                            }
                        }
                        if (!Guarded) {
                            Results.push_back(makeFinding(
                                "CWE-197",
                                "Numeric Truncation Error: tainted integer truncated to narrower width without dominating upper-bound guard",
                                &F, &I, Src));
                        }
                    }
                }
            }
        }
    }
    return Results;
}

static bool isInvariantLoopBound(const llvm::Loop *L, const llvm::Value *Op) {
    if (!L || !Op) return false;
    if (L->isLoopInvariant(Op)) return true;

    // At -O0, Clang reloads loop-bound variables from their stack slot inside the loop header
    const auto *LI = llvm::dyn_cast<llvm::LoadInst>(Op);
    if (!LI) return false;

    const llvm::Value *LoadBase = nullptr;
    int64_t LoadOff = 0;
    bool HasSlot = TaintFlowFunctions::resolveStackOffset(LI->getPointerOperand(), LoadBase, LoadOff);

    for (const llvm::BasicBlock *BB : L->blocks()) {
        for (const llvm::Instruction &I : *BB) {
            if (const auto *SI = llvm::dyn_cast<llvm::StoreInst>(&I)) {
                if (SI->getPointerOperand() == LI->getPointerOperand()) {
                    return false;
                }
                if (HasSlot) {
                    const llvm::Value *StoreBase = nullptr;
                    int64_t StoreOff = 0;
                    if (TaintFlowFunctions::resolveStackOffset(SI->getPointerOperand(), StoreBase, StoreOff) &&
                        StoreBase == LoadBase && StoreOff == LoadOff) {
                        return false;
                    }
                }
            }
        }
    }
    return true;
}

std::vector<VulnerabilityFinding> TaintChecker::checkCWE606() {
    std::vector<VulnerabilityFinding> Results;

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty() || isLibcStubFunction(F)) continue;

        llvm::DominatorTree &DT = getDomTree(&F);
        llvm::LoopInfo LI(DT);

        for (llvm::Loop *L : LI.getLoopsInPreorder()) {
            llvm::SmallVector<llvm::BasicBlock*, 4> ExitingBlocks;
            L->getExitingBlocks(ExitingBlocks);

            bool FlaggedLoop = false;
            for (llvm::BasicBlock *EB : ExitingBlocks) {
                if (FlaggedLoop) break;
                const auto *BI = llvm::dyn_cast<llvm::BranchInst>(EB->getTerminator());
                if (!BI || !BI->isConditional()) continue;

                std::vector<const llvm::ICmpInst*> Cmps;
                bool IsOr = false;
                collectCmpInsts(BI->getCondition(), Cmps, IsOr);

                for (const auto *Cmp : Cmps) {
                    const llvm::Value *TaintedBound = nullptr;
                    for (unsigned idx = 0; idx < 2; ++idx) {
                        const llvm::Value *Op = Cmp->getOperand(idx);
                        if (isInvariantLoopBound(L, Op) &&
                            (Solver.isTaintedAt(BI, Op) || Solver.isTaintedAt(Cmp, Op))) {
                            TaintedBound = Op;
                            break;
                        }
                    }

                    if (TaintedBound &&
                        !hasDominatingBoundCheck(BI, TaintedBound, BoundCheckKind::UpperBound, L)) {
                        Results.push_back(makeFinding(
                            "CWE-606",
                            "Unchecked Input for Loop Condition: tainted scalar controls loop bound without dominating upper-bound guard",
                            &F, BI, TaintedBound));
                        FlaggedLoop = true;
                        break;
                    }
                }
            }
        }
    }
    return Results;
}

std::vector<VulnerabilityFinding> TaintChecker::checkAll() {
    Findings.clear();

    auto append = [&](std::vector<VulnerabilityFinding> &&Part) {
        Findings.insert(Findings.end(), Part.begin(), Part.end());
    };

    append(checkCWE134());
    append(checkCWE369());
    append(checkCWE121());
    append(checkCWE78());
    append(checkCWE23());
    append(checkCWE124());
    append(checkCWE126());
    append(checkCWE127());
    append(checkCWE190());
    append(checkCWE191());
    append(checkCWE194());
    append(checkCWE195());
    append(checkCWE197());
    append(checkCWE606());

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
