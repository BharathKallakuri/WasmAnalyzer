#include "Devirtualize.h"
#include <llvm/IR/IRBuilder.h>
#include <llvm/Support/raw_ostream.h>

namespace wasm_analysis {

using namespace llvm;

void DevirtualizeStats::dump(llvm::raw_ostream &OS) const {
    OS << "=== Devirtualization Summary ===\n";
    OS << "Total Sites Devirtualized: " << sitesDevirtualized << "\n";
    OS << "  From Constant Index:     " << constIndexDevirtualized << "\n";
    OS << "  From Unique Signature:   " << singleSigDevirtualized << "\n";
    OS << "Total Casts Inserted:      " << castsInserted << "\n";
}

static Value *castValue(llvm::IRBuilder<> &Builder, llvm::Value *Val,
                        llvm::Type *ExpectedTy, const llvm::Twine &Name = "") {
    llvm::Type *ValTy = Val->getType();
    if (ValTy == ExpectedTy)
        return Val;

    if (ValTy->isVoidTy() || ExpectedTy->isVoidTy())
        return Val;

    // Pointer to Integer (e.g. i8* -> i32)
    if (ValTy->isPointerTy() && ExpectedTy->isIntegerTy())
        return Builder.CreatePtrToInt(Val, ExpectedTy, Name);

    // Integer to Pointer (e.g. i32 -> i8*)
    if (ValTy->isIntegerTy() && ExpectedTy->isPointerTy())
        return Builder.CreateIntToPtr(Val, ExpectedTy, Name);

    // Pointer to Pointer (e.g. i32* -> i8*)
    if (ValTy->isPointerTy() && ExpectedTy->isPointerTy())
        return Builder.CreatePointerCast(Val, ExpectedTy, Name);

    // Integer to Integer of different width (e.g. i8 -> i32, i32 -> i8)
    if (ValTy->isIntegerTy() && ExpectedTy->isIntegerTy())
        return Builder.CreateIntCast(Val, ExpectedTy, /*isSigned=*/false, Name);

    // Floating-point to Floating-point (e.g. float -> double)
    if (ValTy->isFloatingPointTy() && ExpectedTy->isFloatingPointTy())
        return Builder.CreateFPCast(Val, ExpectedTy, Name);

    // Fallback: Bitcast or Pointer cast
    return Builder.CreateBitOrPointerCast(Val, ExpectedTy, Name);
}

static void cleanupDeadCallOperand(llvm::Value *CalledOp) {
    if (!CalledOp)
        return;

    // Handle possible bitcast on function pointer before load
    if (auto *BC = llvm::dyn_cast<llvm::BitCastInst>(CalledOp)) {
        if (BC->use_empty()) {
            CalledOp = BC->getOperand(0);
            BC->eraseFromParent();
        }
    }

    auto *LI = llvm::dyn_cast<llvm::LoadInst>(CalledOp);
    if (!LI || !LI->use_empty())
        return;

    llvm::Value *PtrOp = LI->getPointerOperand();
    LI->eraseFromParent();

    // If pointer operand was a bitcast instruction and now has no uses
    if (auto *BCInst = llvm::dyn_cast<llvm::Instruction>(PtrOp)) {
        if (BCInst->use_empty()) {
            llvm::Value *NextOp = BCInst->getNumOperands() > 0 ? BCInst->getOperand(0) : nullptr;
            BCInst->eraseFromParent();
            if (auto *GEPInst = llvm::dyn_cast_or_null<llvm::Instruction>(NextOp)) {
                if (GEPInst->use_empty()) {
                    GEPInst->eraseFromParent();
                }
            }
        }
    }
}

llvm::CallBase *Devirtualizer::devirtualizeCallSite(llvm::CallBase *CB,
                                                    llvm::Function *Target,
                                                    unsigned &CastsInserted,
                                                    bool CleanupDeadCode) {
    if (!CB || !Target)
        return nullptr;

    llvm::IRBuilder<> Builder(CB);
    llvm::FunctionType *TargetFT = Target->getFunctionType();
    llvm::Value *CalledOp = CB->getCalledOperand();

    // Prepare arguments with type casting if necessary
    std::vector<llvm::Value*> Args;
    unsigned NumParams = TargetFT->getNumParams();
    for (unsigned i = 0; i < CB->arg_size(); ++i) {
        llvm::Value *Arg = CB->getArgOperand(i);
        llvm::Type *ExpectedTy = (i < NumParams) ? TargetFT->getParamType(i) : Arg->getType();
        if (Arg->getType() != ExpectedTy) {
            Arg = castValue(Builder, Arg, ExpectedTy,
                            (Arg->hasName() ? Arg->getName() + ".cast" : "arg.cast"));
            CastsInserted++;
        }
        Args.push_back(Arg);
    }

    // Create the new direct CallBase
    llvm::CallBase *NewCB = nullptr;
    if (auto *II = llvm::dyn_cast<llvm::InvokeInst>(CB)) {
        NewCB = Builder.CreateInvoke(TargetFT, Target, II->getNormalDest(), II->getUnwindDest(), Args);
    } else {
        NewCB = Builder.CreateCall(TargetFT, Target, Args);
    }

    NewCB->setCallingConv(Target->getCallingConv());
    NewCB->setDebugLoc(CB->getDebugLoc());

    // Handle return value and uses
    if (!CB->use_empty()) {
        llvm::Value *ReplVal = NewCB;
        if (NewCB->getType() != CB->getType()) {
            ReplVal = castValue(Builder, NewCB, CB->getType(),
                                (CB->hasName() ? CB->getName() + ".retcast" : "ret.cast"));
            CastsInserted++;
        } else {
            if (CB->hasName()) {
                NewCB->takeName(CB);
            }
        }
        CB->replaceAllUsesWith(ReplVal);
    } else {
        if (CB->hasName() && NewCB->getType() == CB->getType()) {
            NewCB->takeName(CB);
        }
    }

    // Erase the old indirect call instruction
    CB->eraseFromParent();

    // Optionally clean up dead table load / bitcast / GEP
    if (CleanupDeadCode && CalledOp) {
        cleanupDeadCallOperand(CalledOp);
    }

    return NewCB;
}

DevirtualizeStats Devirtualizer::run(llvm::Module &/*M*/,
                                     const SigAnalysisResult &SigResult,
                                     CallGraph &CG,
                                     bool CleanupDeadCode) {
    DevirtualizeStats Stats;

    for (const auto &Res : SigResult.resolutions) {
        if (!Res.isDevirtualizable() || !Res.singleTarget || !Res.siteInfo)
            continue;

        llvm::CallBase *OldCB = Res.siteInfo->callInst;
        if (!OldCB)
            continue;

        llvm::Function *Target = Res.singleTarget;
        unsigned Casts = 0;
        llvm::CallBase *NewCB = devirtualizeCallSite(OldCB, Target, Casts, CleanupDeadCode);
        if (!NewCB)
            continue;

        Stats.sitesDevirtualized++;
        if (Res.category == ResolutionCategory::ResolvedConstIndex) {
            Stats.constIndexDevirtualized++;
        } else if (Res.category == ResolutionCategory::ResolvedSingle) {
            Stats.singleSigDevirtualized++;
        }
        Stats.castsInserted += Casts;

        // Update CallGraph edge
        CG.markDevirtualized(OldCB, Target, NewCB);
    }

    return Stats;
}

} // namespace wasm_analysis
