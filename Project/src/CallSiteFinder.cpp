#include "CallSiteFinder.h"

#include <llvm/IR/Constants.h>
#include <llvm/IR/DebugInfoMetadata.h>
#include <llvm/IR/Instructions.h>
#include <sstream>

namespace wasm_analysis {

const char *toString(CallKind Kind) {
    switch (Kind) {
    case CallKind::Direct:
        return "Direct";
    case CallKind::TableIndirect:
        return "TableIndirect";
    case CallKind::Unresolved:
        return "Unresolved";
    }
    return "Unknown";
}

std::string CallSiteInfo::getLocationString() const {
    if (!callInst)
        return "<null>";

    std::ostringstream OSS;
    if (llvm::Function *F = callInst->getFunction()) {
        OSS << F->getName().str();
    } else {
        OSS << "<unknown_func>";
    }

    if (const llvm::DILocation *Loc = callInst->getDebugLoc()) {
        OSS << " (" << Loc->getFilename().str() << ":" << Loc->getLine() << ":"
            << Loc->getColumn() << ")";
    }

    return OSS.str();
}

CallSiteInfo CallSiteFinder::classify(llvm::CallBase &CB, const TableInfo &TI) {
    CallSiteInfo Info;
    Info.callInst = &CB;

    const llvm::Module *M = CB.getModule();
    const llvm::DataLayout &DL = M ? M->getDataLayout() : llvm::DataLayout("");
    Info.expectedSig = WasmSig::fromFunctionType(CB.getFunctionType(), DL);

    llvm::Value *CalledVal = CB.getCalledOperand();
    if (!CalledVal) {
        Info.kind = CallKind::Unresolved;
        return Info;
    }

    // 1. Check for Direct Call (including lookthrough bitcast of function)
    llvm::Value *Stripped = CalledVal->stripPointerCasts();
    if (llvm::Function *DirectF = llvm::dyn_cast<llvm::Function>(Stripped)) {
        Info.kind = CallKind::Direct;
        Info.directCallee = DirectF;
        return Info;
    }

    // 2. Check for Table-Indirect Call
    // Look for: load <FuncType>*, <FuncType>** %gep
    if (llvm::LoadInst *LI = llvm::dyn_cast<llvm::LoadInst>(CalledVal)) {
        Info.loadInst = LI;
        llvm::Value *Ptr = LI->getPointerOperand();

        // Unwrap any bitcasts between load and GEP
        while (Ptr) {
            if (llvm::BitCastInst *BC = llvm::dyn_cast<llvm::BitCastInst>(Ptr)) {
                Ptr = BC->getOperand(0);
            } else if (llvm::ConstantExpr *CE = llvm::dyn_cast<llvm::ConstantExpr>(Ptr)) {
                if (CE->isCast()) {
                    Ptr = CE->getOperand(0);
                } else {
                    break;
                }
            } else {
                break;
            }
        }

        // Check Pattern A: GetElementPtrInst instruction
        if (llvm::GetElementPtrInst *GEP = llvm::dyn_cast<llvm::GetElementPtrInst>(Ptr)) {
            llvm::Value *BasePtr = GEP->getPointerOperand()->stripPointerCasts();
            if (TI.isValid() && BasePtr == TI.getGlobal()) {
                Info.kind = CallKind::TableIndirect;
                Info.tableGlobal = TI.getGlobal();
                Info.gepInst = GEP;

                // For [N x void ()*]* @table_0, indices are [0, %idx]
                if (GEP->getNumIndices() >= 2) {
                    llvm::Value *IdxVal = GEP->getOperand(GEP->getNumIndices());
                    Info.indexValue = IdxVal;
                    if (llvm::ConstantInt *CI = llvm::dyn_cast<llvm::ConstantInt>(IdxVal)) {
                        Info.hasConstantIndex = true;
                        Info.constantIndex = CI->getZExtValue();
                    }
                }
                return Info;
            }
        }

        // Check Pattern B: GEP folded inside ConstantExpr
        if (llvm::ConstantExpr *CE = llvm::dyn_cast<llvm::ConstantExpr>(Ptr)) {
            if (CE->getOpcode() == llvm::Instruction::GetElementPtr) {
                llvm::Value *BasePtr = CE->getOperand(0)->stripPointerCasts();
                if (TI.isValid() && BasePtr == TI.getGlobal()) {
                    Info.kind = CallKind::TableIndirect;
                    Info.tableGlobal = TI.getGlobal();
                    Info.gepInst = nullptr; // folded into ConstantExpr

                    if (CE->getNumOperands() >= 3) {
                        llvm::Value *IdxVal = CE->getOperand(CE->getNumOperands() - 1);
                        Info.indexValue = IdxVal;
                        if (llvm::ConstantInt *CI = llvm::dyn_cast<llvm::ConstantInt>(IdxVal)) {
                            Info.hasConstantIndex = true;
                            Info.constantIndex = CI->getZExtValue();
                        }
                    }
                    return Info;
                }
            }
        }
    }

    // 3. Fallback: Unresolved indirect call
    Info.kind = CallKind::Unresolved;
    return Info;
}

std::vector<CallSiteInfo> CallSiteFinder::findInFunction(llvm::Function &F,
                                                        const TableInfo &TI) {
    std::vector<CallSiteInfo> Sites;
    if (F.isDeclaration())
        return Sites;

    for (llvm::BasicBlock &BB : F) {
        for (llvm::Instruction &I : BB) {
            if (llvm::CallBase *CB = llvm::dyn_cast<llvm::CallBase>(&I)) {
                Sites.push_back(classify(*CB, TI));
            }
        }
    }

    return Sites;
}

std::vector<CallSiteInfo> CallSiteFinder::find(llvm::Module &M, const TableInfo &TI) {
    std::vector<CallSiteInfo> AllSites;
    for (llvm::Function &F : M) {
        if (!F.isDeclaration()) {
            std::vector<CallSiteInfo> FuncSites = findInFunction(F, TI);
            AllSites.insert(AllSites.end(), FuncSites.begin(), FuncSites.end());
        }
    }
    return AllSites;
}

} // namespace wasm_analysis
