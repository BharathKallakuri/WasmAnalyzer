#include "TableInfo.h"

#include <llvm/IR/Constants.h>
#include <llvm/IR/Instructions.h>
#include <llvm/IR/IntrinsicInst.h>
#include <llvm/Support/raw_ostream.h>

namespace wasm_analysis {

TableInfo TableInfo::parse(llvm::Module &M, const std::string &tableName) {
    TableInfo Info;

    // 1. Locate the table global variable
    llvm::GlobalVariable *GV = M.getGlobalVariable(tableName);
    if (!GV) {
        // Fallback: search for any global starting with "table_"
        for (llvm::GlobalVariable &G : M.globals()) {
            if (G.getName().startswith("table_")) {
                GV = &G;
                break;
            }
        }
    }

    if (!GV) {
        return Info; // No table in this module
    }

    Info.TableGlobal = GV;
    Info.TableName = GV->getName().str();

    // 2. Parse table entries from the initializer
    if (!GV->hasInitializer()) {
        Info.Mutable = true;
        Info.MutabilityReason = "Table has no initializer (uninitialized or imported table)";
        return Info;
    }

    llvm::Constant *Init = GV->getInitializer();
    if (llvm::ConstantArray *CA = llvm::dyn_cast<llvm::ConstantArray>(Init)) {
        unsigned NumElements = CA->getNumOperands();
        Info.Slots.reserve(NumElements);

        for (unsigned i = 0; i < NumElements; ++i) {
            llvm::Constant *Elem = CA->getOperand(i);
            TableSlot Slot;
            Slot.index = i;

            if (Elem->isNullValue()) {
                Slot.func = nullptr;
            } else {
                llvm::Value *Stripped = Elem->stripPointerCasts();
                Slot.func = llvm::dyn_cast<llvm::Function>(Stripped);
                if (Slot.func) {
                    Slot.sig = WasmSig::fromFunction(*Slot.func);
                }
            }
            Info.Slots.push_back(std::move(Slot));
        }
    } else if (llvm::isa<llvm::ConstantAggregateZero>(Init)) {
        // All slots are null
        if (llvm::ArrayType *AT = llvm::dyn_cast<llvm::ArrayType>(GV->getValueType())) {
            unsigned NumElements = AT->getNumElements();
            Info.Slots.reserve(NumElements);
            for (unsigned i = 0; i < NumElements; ++i) {
                TableSlot Slot;
                Slot.index = i;
                Slot.func = nullptr;
                Info.Slots.push_back(std::move(Slot));
            }
        }
    } else {
        Info.Mutable = true;
        Info.MutabilityReason = "Table initializer is of unexpected type: " +
                                std::to_string(Init->getValueID());
        return Info;
    }

    // 3. Analyze table mutability
    Info.analyzeMutability(M);

    return Info;
}

static bool checkEscapesOrStores(llvm::Value *V, std::set<llvm::Value *> &Visited,
                                 std::string &Reason) {
    if (!V || !Visited.insert(V).second)
        return false;

    for (llvm::User *U : V->users()) {
        if (llvm::StoreInst *SI = llvm::dyn_cast<llvm::StoreInst>(U)) {
            if (SI->getPointerOperand() == V) {
                Reason = "Store instruction writes to table slot";
                return true;
            }
        } else if (llvm::MemIntrinsic *MI = llvm::dyn_cast<llvm::MemIntrinsic>(U)) {
            if (MI->getRawDest() == V) {
                Reason = "Memory intrinsic writes to table slot";
                return true;
            }
        } else if (llvm::GetElementPtrInst *GEP = llvm::dyn_cast<llvm::GetElementPtrInst>(U)) {
            if (checkEscapesOrStores(GEP, Visited, Reason))
                return true;
        } else if (llvm::BitCastInst *BC = llvm::dyn_cast<llvm::BitCastInst>(U)) {
            if (checkEscapesOrStores(BC, Visited, Reason))
                return true;
        } else if (llvm::isa<llvm::PtrToIntInst>(U)) {
            Reason = "Table pointer cast to integer (escapes)";
            return true;
        } else if (llvm::CallBase *CB = llvm::dyn_cast<llvm::CallBase>(U)) {
            // If passed as an argument to any call, the pointer escapes
            if (CB->getCalledOperand() != V) {
                Reason = "Table pointer escapes as argument to function call";
                return true;
            }
        } else if (llvm::ConstantExpr *CE = llvm::dyn_cast<llvm::ConstantExpr>(U)) {
            if (CE->getOpcode() == llvm::Instruction::PtrToInt) {
                Reason = "Table pointer cast to integer constant expression";
                return true;
            }
            if (checkEscapesOrStores(CE, Visited, Reason))
                return true;
        } else if (llvm::isa<llvm::LoadInst>(U)) {
            // Load instruction is purely read-only; safe.
            continue;
        } else {
            // Conservative fallback: any unrecognized use of the table pointer
            Reason = "Unrecognized or potentially escaping use of table pointer: " +
                     std::string(U->getName());
            return true;
        }
    }

    return false;
}

void TableInfo::analyzeMutability(llvm::Module &M) {
    (void)M;
    if (Mutable)
        return; // Already marked mutable

    std::set<llvm::Value *> Visited;
    std::string Reason;
    if (checkEscapesOrStores(TableGlobal, Visited, Reason)) {
        Mutable = true;
        MutabilityReason = Reason;
    }
}

std::vector<unsigned> TableInfo::getMatchingSlots(const WasmSig &WantedSig) const {
    std::vector<unsigned> Matches;
    for (const TableSlot &S : Slots) {
        if (!S.isNull() && S.sig.matches(WantedSig)) {
            Matches.push_back(S.index);
        }
    }
    return Matches;
}

std::set<llvm::Function *> TableInfo::getMatchingFunctions(const WasmSig &WantedSig) const {
    std::set<llvm::Function *> Matches;
    for (const TableSlot &S : Slots) {
        if (!S.isNull() && S.sig.matches(WantedSig)) {
            Matches.insert(S.func);
        }
    }
    return Matches;
}

std::set<llvm::Function *> TableInfo::getAllFunctions() const {
    std::set<llvm::Function *> Funcs;
    for (const TableSlot &S : Slots) {
        if (!S.isNull()) {
            Funcs.insert(S.func);
        }
    }
    return Funcs;
}

} // namespace wasm_analysis
