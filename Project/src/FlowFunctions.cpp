#include "FlowFunctions.h"
#include "TaintFlowFunctions.h"

#include <llvm/IR/CFG.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/Instructions.h>
#include <algorithm>

namespace wasm_analysis {

// ============================================================================
// MemoryModel Implementation
// ============================================================================

MemoryModel::MemoryModel(const llvm::Module &M) {
    parseGlobals(M);
}

void MemoryModel::parseGlobals(const llvm::Module &M) {
    Segments.clear();
    MaxTableSize = 64;

    for (const llvm::GlobalVariable &GV : M.globals()) {
        if (GV.getName().startswith("table_") || GV.getName() == "table_0") {
            if (const auto *AT = llvm::dyn_cast<llvm::ArrayType>(GV.getValueType())) {
                MaxTableSize = std::max<size_t>(MaxTableSize, AT->getNumElements());
            }
        }

        if (!GV.hasInitializer()) continue;

        uint64_t BaseAddr = 0;
        bool IsMemSegment = false;

        llvm::StringRef Name = GV.getName();
        llvm::StringRef Section = GV.getSection();

        size_t HexPos = Name.find("_0x");
        if (HexPos != llvm::StringRef::npos) {
            llvm::StringRef HexStr = Name.substr(HexPos + 3);
            unsigned long long Addr = 0;
            if (!HexStr.getAsInteger(16, Addr)) {
                BaseAddr = Addr;
                IsMemSegment = true;
            }
        } else if (Section.startswith(".addr_0x")) {
            llvm::StringRef HexStr = Section.substr(8);
            unsigned long long Addr = 0;
            if (!HexStr.getAsInteger(16, Addr)) {
                BaseAddr = Addr;
                IsMemSegment = true;
            }
        } else if (Name == "__notdec_mem0" && !GV.getInitializer()->isZeroValue()) {
            BaseAddr = 0;
            IsMemSegment = true;
        }

        if (!IsMemSegment) continue;

        const llvm::Constant *Init = GV.getInitializer();
        Segment Seg;
        Seg.BaseAddr = BaseAddr;

        if (const auto *CDS = llvm::dyn_cast<llvm::ConstantDataSequential>(Init)) {
            llvm::StringRef Raw = CDS->getRawDataValues();
            Seg.Bytes.assign(Raw.bytes_begin(), Raw.bytes_end());
        } else if (const auto *CA = llvm::dyn_cast<llvm::ConstantArray>(Init)) {
            unsigned Num = CA->getNumOperands();
            Seg.Bytes.reserve(Num);
            for (unsigned i = 0; i < Num; ++i) {
                if (const auto *CI = llvm::dyn_cast<llvm::ConstantInt>(CA->getOperand(i))) {
                    Seg.Bytes.push_back(CI->getZExtValue() & 0xFF);
                } else {
                    Seg.Bytes.push_back(0);
                }
            }
        } else if (const auto *CAZ = llvm::dyn_cast<llvm::ConstantAggregateZero>(Init)) {
            const llvm::DataLayout &DL = M.getDataLayout();
            uint64_t Size = DL.getTypeAllocSize(CAZ->getType());
            if (Size > 0 && Size <= 1048576) {
                Seg.Bytes.resize(Size, 0);
            }
        }

        if (!Seg.Bytes.empty()) {
            Segments.push_back(std::move(Seg));
        }
    }

    // Prioritize specific overlay segments (BaseAddr > 0) over general base 0 segments
    std::sort(Segments.begin(), Segments.end(), [](const Segment &A, const Segment &B) {
        if ((A.BaseAddr != 0) != (B.BaseAddr != 0)) {
            return A.BaseAddr > 0;
        }
        return A.Bytes.size() < B.Bytes.size();
    });
}

llvm::Optional<int64_t> MemoryModel::readInt(uint64_t Addr, unsigned NumBytes) const {
    if (NumBytes == 0 || NumBytes > 8) {
        return llvm::None;
    }

    for (const Segment &Seg : Segments) {
        if (Addr >= Seg.BaseAddr && Addr + NumBytes <= Seg.BaseAddr + Seg.Bytes.size()) {
            size_t Offset = Addr - Seg.BaseAddr;
            uint64_t Val = 0;
            for (unsigned i = 0; i < NumBytes; ++i) {
                Val |= (static_cast<uint64_t>(Seg.Bytes[Offset + i]) << (i * 8));
            }
            if (NumBytes == 1) return static_cast<int64_t>(static_cast<int8_t>(Val));
            if (NumBytes == 2) return static_cast<int64_t>(static_cast<int16_t>(Val));
            if (NumBytes == 4) return static_cast<int64_t>(static_cast<int32_t>(Val));
            return static_cast<int64_t>(Val);
        }
    }

    return llvm::None;
}

bool MemoryModel::hasMemoryAt(uint64_t Addr, unsigned NumBytes) const {
    return readInt(Addr, NumBytes).hasValue();
}

bool MemoryModel::isDomainInt(int64_t Val) const {
    // 1. Table slot indices and small case selectors: [0, MaxTableSize]
    if (Val >= 0 && Val <= static_cast<int64_t>(MaxTableSize)) {
        return true;
    }

    // 2. Constant memory data segment addresses
    for (const Segment &Seg : Segments) {
        if (Val >= static_cast<int64_t>(Seg.BaseAddr) &&
            Val <= static_cast<int64_t>(Seg.BaseAddr + Seg.Bytes.size())) {
            return true;
        }
    }

    return false;
}

// ============================================================================
// FlowFunctions Implementation
// ============================================================================

FlowFunctions::FlowFunctions(const llvm::Module &M, const ICFG &G)
    : M(M), G(G), Mem(M) {}

void FlowFunctions::handleBinaryOp(const llvm::BinaryOperator *BO,
                                   const Fact &InFact,
                                   std::vector<Fact> &Out) const {
    if (InFact.isZero()) {
        if (const auto *CI0 = llvm::dyn_cast<llvm::ConstantInt>(BO->getOperand(0))) {
            if (const auto *CI1 = llvm::dyn_cast<llvm::ConstantInt>(BO->getOperand(1))) {
                int64_t v0 = CI0->getSExtValue();
                int64_t v1 = CI1->getSExtValue();
                int64_t res = 0;
                switch (BO->getOpcode()) {
                case llvm::Instruction::Add: res = v0 + v1; break;
                case llvm::Instruction::Sub: res = v0 - v1; break;
                case llvm::Instruction::Mul: res = v0 * v1; break;
                case llvm::Instruction::Shl: res = v0 << v1; break;
                case llvm::Instruction::And: res = v0 & v1; break;
                case llvm::Instruction::Or:  res = v0 | v1; break;
                case llvm::Instruction::Xor: res = v0 ^ v1; break;
                default: return;
                }
                if (Mem.isDomainInt(res)) {
                    Out.push_back(Fact::createIndex(BO, res));
                }
            }
        }
        return;
    }

    if (!InFact.isIndex()) return;

    const llvm::Value *V = InFact.getValue();
    int64_t k = InFact.getIndex();

    const llvm::Value *Op0 = BO->getOperand(0);
    const llvm::Value *Op1 = BO->getOperand(1);

    if (Op0 == V && Op1 == V) {
        int64_t res = 0;
        switch (BO->getOpcode()) {
        case llvm::Instruction::Add: res = k + k; break;
        case llvm::Instruction::Sub: res = 0; break;
        case llvm::Instruction::Mul: res = k * k; break;
        case llvm::Instruction::And: res = k; break;
        case llvm::Instruction::Or:  res = k; break;
        case llvm::Instruction::Xor: res = 0; break;
        default: return;
        }
        if (Mem.isDomainInt(res)) {
            Out.push_back(Fact::createIndex(BO, res));
        }
        return;
    }

    if (Op0 == V) {
        if (const auto *CI1 = llvm::dyn_cast<llvm::ConstantInt>(Op1)) {
            int64_t c = CI1->getSExtValue();
            int64_t res = 0;
            switch (BO->getOpcode()) {
            case llvm::Instruction::Add: res = k + c; break;
            case llvm::Instruction::Sub: res = k - c; break;
            case llvm::Instruction::Mul: res = k * c; break;
            case llvm::Instruction::Shl: res = k << c; break;
            case llvm::Instruction::And: res = k & c; break;
            case llvm::Instruction::Or:  res = k | c; break;
            case llvm::Instruction::Xor: res = k ^ c; break;
            default: return;
            }
            if (Mem.isDomainInt(res)) {
                Out.push_back(Fact::createIndex(BO, res));
            }
        }
    } else if (Op1 == V) {
        if (const auto *CI0 = llvm::dyn_cast<llvm::ConstantInt>(Op0)) {
            int64_t c = CI0->getSExtValue();
            int64_t res = 0;
            switch (BO->getOpcode()) {
            case llvm::Instruction::Add: res = c + k; break;
            case llvm::Instruction::Sub: res = c - k; break;
            case llvm::Instruction::Mul: res = c * k; break;
            case llvm::Instruction::Shl: res = c << k; break;
            case llvm::Instruction::And: res = c & k; break;
            case llvm::Instruction::Or:  res = c | k; break;
            case llvm::Instruction::Xor: res = c ^ k; break;
            default: return;
            }
            if (Mem.isDomainInt(res)) {
                Out.push_back(Fact::createIndex(BO, res));
            }
        }
    }
}

void FlowFunctions::handleCast(const llvm::CastInst *CI,
                              const Fact &InFact,
                              std::vector<Fact> &Out) const {
    if (InFact.isZero()) {
        if (const auto *ConstOp = llvm::dyn_cast<llvm::Constant>(CI->getOperand(0))) {
            if (const auto *CInt = llvm::dyn_cast<llvm::ConstantInt>(ConstOp)) {
                Out.push_back(Fact::createIndex(CI, CInt->getSExtValue()));
            }
        }
        return;
    }

    if (CI->getOperand(0) != InFact.getValue()) return;

    if (InFact.isIndex()) {
        Out.push_back(Fact::createIndex(CI, InFact.getIndex()));
    } else if (InFact.isTypeKind()) {
        Out.push_back(Fact::createType(CI, InFact.getTypeKind()));
    }
}

void FlowFunctions::handleGEP(const llvm::GetElementPtrInst *GEP,
                             const Fact &InFact,
                             std::vector<Fact> &Out) const {
    if (InFact.isZero()) {
        const llvm::Value *Base = GEP->getPointerOperand();
        if (const auto *GV = llvm::dyn_cast<llvm::GlobalVariable>(Base)) {
            if (GV->getName() == "__notdec_mem0") {
                const llvm::DataLayout &DL = M.getDataLayout();
                llvm::APInt Offset(64, 0);
                if (GEP->accumulateConstantOffset(DL, Offset)) {
                    Out.push_back(Fact::createIndex(GEP, Offset.getSExtValue()));
                }
            }
        }
        return;
    }

    const llvm::Value *Base = GEP->getPointerOperand();

    if (InFact.isTypeKind() && Base == InFact.getValue()) {
        Out.push_back(Fact::createType(GEP, InFact.getTypeKind()));
        return;
    }

    if (InFact.isIndex()) {
        if (GEP->getNumIndices() >= 2) {
            const llvm::Value *IdxVal = GEP->getOperand(GEP->getNumIndices());
            if (IdxVal == InFact.getValue()) {
                const auto *GV = llvm::dyn_cast<llvm::GlobalVariable>(Base->stripPointerCasts());
                if (GV && GV->getName() == "__notdec_mem0") {
                    Out.push_back(Fact::createIndex(GEP, InFact.getIndex()));
                }
            }
        }
    }
}

void FlowFunctions::handleLoad(const llvm::LoadInst *LI,
                              const Fact &InFact,
                              std::vector<Fact> &Out) const {
    const llvm::Value *Ptr = LI->getPointerOperand();
    unsigned NumBytes = M.getDataLayout().getTypeStoreSize(LI->getType());

    const llvm::Value *StackBase = nullptr;
    int64_t StackOffset = 0;
    if (TaintFlowFunctions::resolveStackOffset(Ptr, StackBase, StackOffset)) {
        if (InFact.isStackSlotIndex()) {
            if (InFact.getValue() == StackBase && InFact.getStackOffset() == StackOffset) {
                Out.push_back(Fact::createIndex(LI, InFact.getIndex()));
            }
        }
        return;
    }

    if (InFact.isZero()) {
        if (const auto *CE = llvm::dyn_cast<llvm::ConstantExpr>(Ptr)) {
            if (CE->getOpcode() == llvm::Instruction::IntToPtr) {
                if (const auto *CI = llvm::dyn_cast<llvm::ConstantInt>(CE->getOperand(0))) {
                    uint64_t Addr = CI->getZExtValue();
                    if (auto Val = Mem.readInt(Addr, NumBytes)) {
                        Out.push_back(Fact::createIndex(LI, *Val));
                    }
                }
            }
        }
        return;
    }

    if (InFact.isIndex()) {
        const llvm::Value *StrippedPtr = Ptr->stripPointerCasts();
        if (Ptr == InFact.getValue() || StrippedPtr == InFact.getValue()) {
            uint64_t Addr = static_cast<uint64_t>(InFact.getIndex());
            if (auto Val = Mem.readInt(Addr, NumBytes)) {
                Out.push_back(Fact::createIndex(LI, *Val));
            }
        }
    }
}

void FlowFunctions::handleStore(const llvm::StoreInst *SI,
                                const Fact &InFact,
                                std::vector<Fact> &Out) const {
    const llvm::Value *StackBase = nullptr;
    int64_t StackOffset = 0;
    if (!TaintFlowFunctions::resolveStackOffset(SI->getPointerOperand(), StackBase, StackOffset)) {
        return;
    }

    if (InFact.isZero()) {
        if (const auto *CI = llvm::dyn_cast<llvm::ConstantInt>(SI->getValueOperand())) {
            int64_t Slot = CI->getSExtValue();
            if (Mem.isDomainInt(Slot)) {
                Out.push_back(Fact::createStackSlotIndex(StackBase, StackOffset, Slot));
            }
        }
        return;
    }

    if (InFact.isIndex() && InFact.getValue() == SI->getValueOperand()) {
        Out.push_back(Fact::createStackSlotIndex(StackBase, StackOffset, InFact.getIndex()));
    }
}

void FlowFunctions::handlePhi(const llvm::Instruction *Curr,
                              const llvm::Instruction *Succ,
                              const Fact &InFact,
                              std::vector<Fact> &Out) const {
    if (!Curr || !Succ) return;

    const llvm::BasicBlock *PredBB = Curr->getParent();
    const llvm::BasicBlock *SuccBB = Succ->getParent();
    if (!PredBB || !SuccBB || PredBB == SuccBB) return;

    for (const llvm::PHINode &PN : SuccBB->phis()) {
        int Idx = PN.getBasicBlockIndex(PredBB);
        if (Idx < 0) continue;

        const llvm::Value *IncVal = PN.getIncomingValue(Idx);

        if (InFact.isZero()) {
            if (const auto *CI = llvm::dyn_cast<llvm::ConstantInt>(IncVal)) {
                Out.push_back(Fact::createIndex(&PN, CI->getSExtValue()));
            } else {
                TypeKind TK = classifyTypeKind(IncVal);
                if (TK != TypeKind::Unknown) {
                    Out.push_back(Fact::createType(&PN, TK));
                }
            }
        } else {
            if (IncVal == InFact.getValue()) {
                if (InFact.isIndex()) {
                    Out.push_back(Fact::createIndex(&PN, InFact.getIndex()));
                } else if (InFact.isTypeKind()) {
                    Out.push_back(Fact::createType(&PN, InFact.getTypeKind()));
                }
            }
        }
    }
}

std::vector<Fact> FlowFunctions::getIntraFlow(const llvm::Instruction *Curr,
                                              const llvm::Instruction *Succ,
                                              const Fact &InFact) const {
    std::vector<Fact> Out;

    if (InFact.isZero()) {
        Out.push_back(Fact::getZero()); // 0 -> 0

        if (llvm::isa<llvm::AllocaInst>(Curr)) {
            Out.push_back(Fact::createType(Curr, TypeKind::PtrStack));
        }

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
        }

        handlePhi(Curr, Succ, InFact, Out);
        return Out;
    }

    // Frame rule: InFact passes through unless overwritten
    bool PassesThrough = true;
    if (InFact.isStackSlotIndex()) {
        if (const auto *SI = llvm::dyn_cast<llvm::StoreInst>(Curr)) {
            const llvm::Value *Base = nullptr;
            int64_t Offset = 0;
            if (TaintFlowFunctions::resolveStackOffset(SI->getPointerOperand(), Base, Offset)) {
                if (InFact.getValue() == Base && InFact.getStackOffset() == Offset) {
                    PassesThrough = false; // Overwritten
                }
            }
        }
    }

    if (PassesThrough) {
        Out.push_back(InFact);
    }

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
    }

    handlePhi(Curr, Succ, InFact, Out);

    return Out;
}

std::vector<Fact> FlowFunctions::getCallToStartFlow(const llvm::Instruction *Call,
                                                    const llvm::Function *Callee,
                                                    const Fact &InFact) const {
    std::vector<Fact> Out;
    const auto *CB = llvm::dyn_cast<llvm::CallBase>(Call);
    if (!CB || !Callee || Callee->isDeclaration()) return Out;

    if (InFact.isZero()) {
        Out.push_back(Fact::getZero()); // 0 -> 0

        size_t NumArgs = std::min<size_t>(CB->arg_size(), Callee->arg_size());
        for (unsigned i = 0; i < NumArgs; ++i) {
            const llvm::Value *Actual = CB->getArgOperand(i);
            const llvm::Argument *Formal = Callee->getArg(i);

            if (const auto *CI = llvm::dyn_cast<llvm::ConstantInt>(Actual)) {
                Out.push_back(Fact::createIndex(Formal, CI->getSExtValue()));
            } else {
                TypeKind TK = classifyTypeKind(Actual);
                if (TK != TypeKind::Unknown) {
                    Out.push_back(Fact::createType(Formal, TK));
                }
            }
        }
        return Out;
    }

    size_t NumArgs = std::min<size_t>(CB->arg_size(), Callee->arg_size());
    for (unsigned i = 0; i < NumArgs; ++i) {
        if (CB->getArgOperand(i) == InFact.getValue()) {
            const llvm::Argument *Formal = Callee->getArg(i);
            if (InFact.isIndex()) {
                Out.push_back(Fact::createIndex(Formal, InFact.getIndex()));
            } else if (InFact.isTypeKind()) {
                Out.push_back(Fact::createType(Formal, InFact.getTypeKind()));
            }
        }
    }

    return Out;
}

std::vector<Fact> FlowFunctions::getReturnFlow(const llvm::Instruction *Call,
                                               const llvm::Function *Callee,
                                               const llvm::Instruction *Exit,
                                               const llvm::Instruction *RetSite,
                                               const Fact &InFact) const {
    (void)Callee;
    (void)RetSite;
    std::vector<Fact> Out;
    const auto *CB = llvm::dyn_cast<llvm::CallBase>(Call);
    const auto *RI = llvm::dyn_cast<llvm::ReturnInst>(Exit);
    if (!CB || !RI) return Out;

    if (InFact.isZero()) {
        Out.push_back(Fact::getZero()); // 0 -> 0

        const llvm::Value *RetVal = RI->getReturnValue();
        if (RetVal && !CB->getType()->isVoidTy()) {
            if (const auto *CI = llvm::dyn_cast<llvm::ConstantInt>(RetVal)) {
                if (Mem.isDomainInt(CI->getSExtValue())) {
                    Out.push_back(Fact::createIndex(Call, CI->getSExtValue()));
                }
            } else {
                TypeKind TK = classifyTypeKind(RetVal);
                if (TK != TypeKind::Unknown) {
                    Out.push_back(Fact::createType(Call, TK));
                }
            }
        }
        return Out;
    }

    const llvm::Value *RetVal = RI->getReturnValue();
    if (RetVal && RetVal == InFact.getValue() && !CB->getType()->isVoidTy()) {
        if (InFact.isIndex()) {
            Out.push_back(Fact::createIndex(Call, InFact.getIndex()));
        } else if (InFact.isTypeKind()) {
            Out.push_back(Fact::createType(Call, InFact.getTypeKind()));
        }
    }

    return Out;
}

std::vector<Fact> FlowFunctions::getCallToReturnFlow(const llvm::Instruction *Call,
                                                     const llvm::Instruction *RetSite,
                                                     const Fact &InFact) const {
    (void)RetSite;
    std::vector<Fact> Out;

    if (InFact.isZero()) {
        Out.push_back(Fact::getZero()); // 0 -> 0
        return Out;
    }

    if (InFact.isStackSlotIndex()) {
        Out.push_back(InFact);
        return Out;
    }

    // InFact passes through if it does not belong to Call return value
    if (InFact.getValue() != Call) {
        Out.push_back(InFact);
    }

    return Out;
}

} // namespace wasm_analysis
