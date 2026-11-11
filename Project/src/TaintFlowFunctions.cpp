#include "TaintFlowFunctions.h"

#include <llvm/IR/Constants.h>
#include <llvm/IR/DataLayout.h>
#include <llvm/IR/Instructions.h>
#include <llvm/Support/Casting.h>

#include <algorithm>

namespace wasm_analysis {

TaintFlowFunctions::TaintFlowFunctions(const llvm::Module &M, const ICFG &G)
    : M(M), G(G) {}

bool TaintFlowFunctions::resolveStackOffset(const llvm::Value *Ptr,
                                            const llvm::Value *&StackBaseOut,
                                            int64_t &OffsetOut) {
    if (!Ptr) return false;
    Ptr = Ptr->stripPointerCasts();

    // 1. Direct alloca: offset 0
    if (const auto *AI = llvm::dyn_cast<llvm::AllocaInst>(Ptr)) {
        StackBaseOut = AI;
        OffsetOut = 0;
        return true;
    }

    // 2. GEP on alloca
    if (const auto *GEP = llvm::dyn_cast<llvm::GetElementPtrInst>(Ptr)) {
        const llvm::Value *Base = GEP->getPointerOperand()->stripPointerCasts();
        if (llvm::isa<llvm::AllocaInst>(Base)) {
            llvm::APInt AccumulatedOffset(64, 0);
            const llvm::DataLayout &DL = GEP->getModule()->getDataLayout();
            if (GEP->accumulateConstantOffset(DL, AccumulatedOffset)) {
                StackBaseOut = Base;
                OffsetOut = AccumulatedOffset.getSExtValue();
                return true;
            }
        }
    }

    // 3. IntToPtrInst from ptrtoint alloca + offset (or raw BinaryOperator / PtrToInt)
    const llvm::Value *IntVal = nullptr;
    if (const auto *ITP = llvm::dyn_cast<llvm::IntToPtrInst>(Ptr)) {
        IntVal = ITP->getOperand(0);
    } else if (llvm::isa<llvm::BinaryOperator>(Ptr) || llvm::isa<llvm::PtrToIntInst>(Ptr)) {
        IntVal = Ptr;
    }

    if (IntVal) {
        if (const auto *BO = llvm::dyn_cast<llvm::BinaryOperator>(IntVal)) {
            if (BO->getOpcode() == llvm::Instruction::Add ||
                BO->getOpcode() == llvm::Instruction::Sub) {
                const llvm::Value *LHS = BO->getOperand(0);
                const llvm::Value *RHS = BO->getOperand(1);
                const auto *CI = llvm::dyn_cast<llvm::ConstantInt>(RHS);
                const llvm::Value *PtrPart = LHS;
                if (!CI) {
                    CI = llvm::dyn_cast<llvm::ConstantInt>(LHS);
                    PtrPart = RHS;
                }
                if (CI) {
                    int64_t ConstVal = CI->getSExtValue();
                    if (BO->getOpcode() == llvm::Instruction::Sub && CI == RHS) {
                        ConstVal = -ConstVal;
                    }
                    if (const auto *PTI = llvm::dyn_cast<llvm::PtrToIntInst>(PtrPart)) {
                        const llvm::Value *OrigPtr = PTI->getPointerOperand()->stripPointerCasts();
                        if (llvm::isa<llvm::AllocaInst>(OrigPtr)) {
                            StackBaseOut = OrigPtr;
                            OffsetOut = ConstVal;
                            return true;
                        }
                    }
                }
            }
        }
        // Direct ptrtoint with no add/sub
        if (const auto *PTI = llvm::dyn_cast<llvm::PtrToIntInst>(IntVal)) {
            const llvm::Value *OrigPtr = PTI->getPointerOperand()->stripPointerCasts();
            if (llvm::isa<llvm::AllocaInst>(OrigPtr)) {
                StackBaseOut = OrigPtr;
                OffsetOut = 0;
                return true;
            }
        }
    }

    // 4. PHINode where incoming values point to the same stack base and offset
    if (const auto *PN = llvm::dyn_cast<llvm::PHINode>(Ptr)) {
        if (PN->getNumIncomingValues() > 0) {
            const llvm::Value *FirstBase = nullptr;
            int64_t FirstOffset = 0;
            if (resolveStackOffset(PN->getIncomingValue(0), FirstBase, FirstOffset)) {
                bool AllMatch = true;
                for (unsigned i = 1; i < PN->getNumIncomingValues(); ++i) {
                    const llvm::Value *OtherBase = nullptr;
                    int64_t OtherOffset = 0;
                    if (!resolveStackOffset(PN->getIncomingValue(i), OtherBase, OtherOffset) ||
                        OtherBase != FirstBase || OtherOffset != FirstOffset) {
                        AllMatch = false;
                        break;
                    }
                }
                if (AllMatch) {
                    StackBaseOut = FirstBase;
                    OffsetOut = FirstOffset;
                    return true;
                }
            }
        }
    }

    return false;
}

static bool isConstantZero(const llvm::Value *V) {
    if (const auto *CI = llvm::dyn_cast<llvm::ConstantInt>(V)) {
        return CI->isZero();
    }
    return false;
}

void TaintFlowFunctions::handleBinaryOp(const llvm::BinaryOperator *BO,
                                        const TaintFact &InFact,
                                        std::vector<TaintFact> &Out) const {
    if (!InFact.isRegister()) return;

    const llvm::Value *Op0 = BO->getOperand(0);
    const llvm::Value *Op1 = BO->getOperand(1);

    if (Op0 == InFact.getValue() || Op1 == InFact.getValue()) {
        llvm::Instruction::BinaryOps Op = BO->getOpcode();

        // Sanitizer: bitwise and with 0, or mul by 0 yields constant 0 (untainted)
        if (Op == llvm::Instruction::And && (isConstantZero(Op0) || isConstantZero(Op1))) {
            return;
        }
        if (Op == llvm::Instruction::Mul && (isConstantZero(Op0) || isConstantZero(Op1))) {
            return;
        }

        Out.push_back(TaintFact::createRegister(BO, InFact.getSource(),
                                                InFact.getSourceInst(),
                                                TaintDataKind::Scalar));
    }
}

void TaintFlowFunctions::handleCast(const llvm::CastInst *CI,
                                    const TaintFact &InFact,
                                    std::vector<TaintFact> &Out) const {
    if (!InFact.isRegister()) return;

    if (CI->getOperand(0) == InFact.getValue()) {
        Out.push_back(TaintFact::createRegister(CI, InFact.getSource(),
                                                InFact.getSourceInst(),
                                                InFact.getDataKind()));
    }
}

void TaintFlowFunctions::handleGEP(const llvm::GetElementPtrInst *GEP,
                                   const TaintFact &InFact,
                                   std::vector<TaintFact> &Out) const {
    if (!InFact.isRegister()) return;

    if (GEP->getPointerOperand() == InFact.getValue()) {
        Out.push_back(TaintFact::createRegister(GEP, InFact.getSource(),
                                                InFact.getSourceInst(),
                                                InFact.getDataKind()));
        return;
    }

    for (auto Idx = GEP->idx_begin(), E = GEP->idx_end(); Idx != E; ++Idx) {
        if (Idx->get() == InFact.getValue()) {
            Out.push_back(TaintFact::createRegister(GEP, InFact.getSource(),
                                                    InFact.getSourceInst(),
                                                    TaintDataKind::Pointer));
            return;
        }
    }
}

void TaintFlowFunctions::handleStore(const llvm::StoreInst *SI,
                                     const TaintFact &InFact,
                                     std::vector<TaintFact> &Out) const {
    const llvm::Value *ValOp = SI->getValueOperand();
    const llvm::Value *PtrOp = SI->getPointerOperand();

    if (InFact.isRegister() && ValOp == InFact.getValue()) {
        const llvm::Value *StackBase = nullptr;
        int64_t Offset = 0;
        if (resolveStackOffset(PtrOp, StackBase, Offset)) {
            Out.push_back(TaintFact::createStackSlot(StackBase, Offset,
                                                     InFact.getSource(),
                                                     InFact.getSourceInst(),
                                                     InFact.getDataKind()));
        }
    }
}

void TaintFlowFunctions::handleLoad(const llvm::LoadInst *LI,
                                    const TaintFact &InFact,
                                    std::vector<TaintFact> &Out) const {
    const llvm::Value *PtrOp = LI->getPointerOperand();
    const llvm::Value *StackBase = nullptr;
    int64_t Offset = 0;

    if (resolveStackOffset(PtrOp, StackBase, Offset)) {
        if (InFact.isStackSlot() && InFact.getStackOffset() == Offset) {
            Out.push_back(TaintFact::createRegister(LI, InFact.getSource(),
                                                    InFact.getSourceInst(),
                                                    InFact.getDataKind()));
        }
    } else if (InFact.isRegister() && PtrOp == InFact.getValue()) {
        // Tainted pointer dereference
        Out.push_back(TaintFact::createRegister(LI, InFact.getSource(),
                                                InFact.getSourceInst(),
                                                InFact.getDataKind()));
    }
}

void TaintFlowFunctions::handleCall(const llvm::CallBase *CB,
                                    const TaintFact &InFact,
                                    std::vector<TaintFact> &Out) const {
    TaintSourceKind SrcKind;
    TaintDataKind DataKind;

    // 1. Taint Source generation (fgets, read, etc.)
    if (isTaintSource(CB, SrcKind, DataKind)) {
        if (InFact.isZero()) {
            // Seed return value
            if (!CB->getType()->isVoidTy()) {
                Out.push_back(TaintFact::createRegister(CB, SrcKind, CB, DataKind));
            }
            // Seed destination buffer (for fgets, arg 0 is char *s)
            if (CB->arg_size() >= 1) {
                Out.push_back(TaintFact::createRegister(CB->getArgOperand(0), SrcKind, CB, DataKind));

                // If destination buffer is on stack, record stack slot too
                const llvm::Value *BufBase = nullptr;
                int64_t BufOffset = 0;
                if (resolveStackOffset(CB->getArgOperand(0), BufBase, BufOffset)) {
                    Out.push_back(TaintFact::createStackSlot(BufBase, BufOffset, SrcKind, CB, DataKind));
                }
            }
        }
        return;
    }

    // 2. Conversion functions (atoi, strtol)
    if (isTaintConversion(CB)) {
        bool InputTainted = false;
        if (CB->arg_size() >= 1) {
            if (InFact.isRegister() && CB->getArgOperand(0) == InFact.getValue()) {
                InputTainted = true;
            } else if (InFact.isStackSlot()) {
                const llvm::Value *BufBase = nullptr;
                int64_t BufOffset = 0;
                if (resolveStackOffset(CB->getArgOperand(0), BufBase, BufOffset)) {
                    if (InFact.getStackOffset() == BufOffset) {
                        InputTainted = true;
                    }
                }
            }
        }
        if (InputTainted) {
            Out.push_back(TaintFact::createRegister(CB, InFact.getSource(),
                                                    InFact.getSourceInst(),
                                                    TaintDataKind::Scalar));
        }
        return;
    }

    // 3. String copy functions (strcpy, memcpy)
    if (const llvm::Function *F = CB->getCalledFunction()) {
        llvm::StringRef Name = F->getName();
        if (Name.startswith("$")) Name = Name.drop_front(1);

        if (Name == "strcpy" || Name == "strncpy" || Name == "strcat" || Name == "strncat" ||
            Name == "memcpy" || Name == "memmove") {
            if (CB->arg_size() >= 2) {
                const llvm::Value *Dest = CB->getArgOperand(0);
                const llvm::Value *Src = CB->getArgOperand(1);

                if (InFact.isRegister() && Src == InFact.getValue()) {
                    Out.push_back(TaintFact::createRegister(Dest, InFact.getSource(),
                                                            InFact.getSourceInst(),
                                                            InFact.getDataKind()));

                    // If Dest is an offset within a buffer (%data + %len), also taint the base buffer
                    const llvm::Value *BaseBuf = Dest;
                    if (const auto *BO = llvm::dyn_cast<llvm::BinaryOperator>(Dest)) {
                        if (BO->getOpcode() == llvm::Instruction::Add) {
                            BaseBuf = BO->getOperand(0);
                        }
                    } else if (const auto *GEP = llvm::dyn_cast<llvm::GetElementPtrInst>(Dest)) {
                        BaseBuf = GEP->getPointerOperand();
                    }
                    if (BaseBuf != Dest) {
                        Out.push_back(TaintFact::createRegister(BaseBuf, InFact.getSource(),
                                                                InFact.getSourceInst(),
                                                                InFact.getDataKind()));
                    }

                    // If BaseBuf was loaded from a stack slot, mark that stack slot tainted too
                    if (const auto *LI = llvm::dyn_cast<llvm::LoadInst>(BaseBuf)) {
                        const llvm::Value *SlotBase = nullptr;
                        int64_t SlotOffset = 0;
                        if (resolveStackOffset(LI->getPointerOperand(), SlotBase, SlotOffset)) {
                            Out.push_back(TaintFact::createStackSlot(SlotBase, SlotOffset, InFact.getSource(),
                                                                     InFact.getSourceInst(),
                                                                     InFact.getDataKind()));
                        }
                    }

                    if (!CB->getType()->isVoidTy()) {
                        Out.push_back(TaintFact::createRegister(CB, InFact.getSource(),
                                                                InFact.getSourceInst(),
                                                                InFact.getDataKind()));
                    }
                }
            }
        }
    }
}

std::vector<TaintFact> TaintFlowFunctions::getIntraFlow(const llvm::Instruction *Curr,
                                                        const llvm::Instruction *Succ,
                                                        const TaintFact &InFact) const {
    std::vector<TaintFact> Out;

    // Special handlers based on instruction type
    if (const auto *BO = llvm::dyn_cast<llvm::BinaryOperator>(Curr)) {
        handleBinaryOp(BO, InFact, Out);
    } else if (const auto *CI = llvm::dyn_cast<llvm::CastInst>(Curr)) {
        handleCast(CI, InFact, Out);
    } else if (const auto *GEP = llvm::dyn_cast<llvm::GetElementPtrInst>(Curr)) {
        handleGEP(GEP, InFact, Out);
    } else if (const auto *LI = llvm::dyn_cast<llvm::LoadInst>(Curr)) {
        handleLoad(LI, InFact, Out);
    } else if (const auto *SI = llvm::dyn_cast<llvm::StoreInst>(Curr)) {
        handleStore(SI, InFact, Out);
    } else if (const auto *CB = llvm::dyn_cast<llvm::CallBase>(Curr)) {
        handleCall(CB, InFact, Out);
    }

    // PHI node routing at successor block entry
    if (Succ && Curr->getParent() != Succ->getParent()) {
        const llvm::BasicBlock *PredBB = Curr->getParent();
        for (const llvm::Instruction &I : *Succ->getParent()) {
            const auto *PHI = llvm::dyn_cast<llvm::PHINode>(&I);
            if (!PHI) break; // PHIs only at block beginning

            int Idx = PHI->getBasicBlockIndex(PredBB);
            if (Idx >= 0) {
                const llvm::Value *Incoming = PHI->getIncomingValue(Idx);
                if (InFact.isRegister() && Incoming == InFact.getValue()) {
                    Out.push_back(TaintFact::createRegister(PHI, InFact.getSource(),
                                                            InFact.getSourceInst(),
                                                            InFact.getDataKind()));
                }
            }
        }
    }

    // Pass-through / Identity logic:
    // Determine whether InFact passes through to Succ untouched
    bool PassesThrough = true;

    if (InFact.isZero()) {
        PassesThrough = true;
    } else if (InFact.isRegister()) {
        // Check if destination buffer was sanitized by strcpy of constant literal
        if (const auto *CB = llvm::dyn_cast<llvm::CallBase>(Curr)) {
            if (const llvm::Function *F = CB->getCalledFunction()) {
                llvm::StringRef Name = F->getName();
                if (Name.startswith("$")) Name = Name.drop_front(1);
                if ((Name == "strcpy" || Name == "strncpy") && CB->arg_size() >= 2) {
                    if (CB->getArgOperand(0) == InFact.getValue()) {
                        // Overwritten: passes through only if source was tainted
                        if (!llvm::isa<llvm::Constant>(CB->getArgOperand(1))) {
                            PassesThrough = true;
                        } else {
                            PassesThrough = false; // Sanitized by constant copy
                        }
                    }
                }
            }
        }
    } else if (InFact.isStackSlot()) {
        // If Curr is a store into the exact same stack slot, old fact is killed
        if (const auto *SI = llvm::dyn_cast<llvm::StoreInst>(Curr)) {
            const llvm::Value *Base = nullptr;
            int64_t Offset = 0;
            if (resolveStackOffset(SI->getPointerOperand(), Base, Offset)) {
                if (Offset == InFact.getStackOffset()) {
                    PassesThrough = false; // Overwritten by store
                }
            }
        }
    }

    if (PassesThrough) {
        Out.push_back(InFact);
    }

    // Deduplicate output facts
    std::sort(Out.begin(), Out.end());
    Out.erase(std::unique(Out.begin(), Out.end()), Out.end());
    return Out;
}

std::vector<TaintFact> TaintFlowFunctions::getCallToStartFlow(const llvm::CallBase *Call,
                                                             const llvm::Function *Callee,
                                                             const TaintFact &InFact) const {
    std::vector<TaintFact> Out;

    // Zero fact always passes into callee entry (0 -> 0)
    if (InFact.isZero()) {
        Out.push_back(TaintFact::getZero());
        return Out;
    }

    // Map tainted actual arguments to formal parameters of Callee
    if (InFact.isRegister()) {
        size_t NumArgs = std::min<size_t>(Call->arg_size(), Callee->arg_size());
        for (size_t i = 0; i < NumArgs; ++i) {
            if (Call->getArgOperand(i) == InFact.getValue()) {
                const llvm::Argument *FormalParam = Callee->getArg(i);
                Out.push_back(TaintFact::createRegister(FormalParam, InFact.getSource(),
                                                        InFact.getSourceInst(),
                                                        InFact.getDataKind()));
            }
        }
    }

    // Stack slots are caller-local, so they do NOT enter callee entry
    return Out;
}

std::vector<TaintFact> TaintFlowFunctions::getReturnFlow(const llvm::CallBase *Call,
                                                        const llvm::Function *Callee,
                                                        const llvm::Instruction *Exit,
                                                        const llvm::Instruction *RetSite,
                                                        const TaintFact &InFact) const {
    (void)Callee;
    (void)RetSite;
    std::vector<TaintFact> Out;

    if (!InFact.isRegister()) return Out;

    // Map callee return value back to the CallBase register in caller
    if (const auto *RI = llvm::dyn_cast<llvm::ReturnInst>(Exit)) {
        if (const llvm::Value *RetVal = RI->getReturnValue()) {
            if (RetVal == InFact.getValue()) {
                Out.push_back(TaintFact::createRegister(Call, InFact.getSource(),
                                                        InFact.getSourceInst(),
                                                        InFact.getDataKind()));
            }
        }
    }

    return Out;
}

std::vector<TaintFact> TaintFlowFunctions::getCallToReturnFlow(const llvm::CallBase *Call,
                                                              const llvm::Instruction *RetSite,
                                                              const TaintFact &InFact) const {
    (void)RetSite;
    std::vector<TaintFact> Out;

    // 1. Call-site local transfer effects (sources like fgets/read, conversions, string copies)
    handleCall(Call, InFact, Out);

    // 2. Identity / pass-through logic:
    bool PassesThrough = true;

    if (InFact.isZero()) {
        PassesThrough = true;
    } else if (InFact.isRegister()) {
        // Check if destination buffer was sanitized by strcpy of constant literal
        if (const llvm::Function *F = Call->getCalledFunction()) {
            llvm::StringRef Name = F->getName();
            if (Name.startswith("$")) Name = Name.drop_front(1);
            if ((Name == "strcpy" || Name == "strncpy") && Call->arg_size() >= 2) {
                if (Call->getArgOperand(0) == InFact.getValue()) {
                    if (llvm::isa<llvm::Constant>(Call->getArgOperand(1))) {
                        PassesThrough = false; // Sanitized by constant copy
                    }
                }
            }
        }
    } else if (InFact.isStackSlot()) {
        PassesThrough = true;
    }

    if (PassesThrough) {
        Out.push_back(InFact);
    }

    std::sort(Out.begin(), Out.end());
    Out.erase(std::unique(Out.begin(), Out.end()), Out.end());
    return Out;
}

} // namespace wasm_analysis
