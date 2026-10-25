#include "ICFG.h"

#include <llvm/IR/CFG.h>
#include <llvm/ADT/SmallPtrSet.h>

namespace wasm_analysis {

ICFG::ICFG(const llvm::Module &M, const CallGraph &CG)
    : M(M), CG(CG) {
    buildCache();
}

void ICFG::buildCache() {
    EntryNodes.clear();
    ExitNodes.clear();
    ReturnSiteMap.clear();
    RetSiteToCallMap.clear();

    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty()) {
            continue;
        }

        // 1. Entry node is the first instruction of the entry basic block
        const llvm::BasicBlock &EntryBB = F.getEntryBlock();
        if (!EntryBB.empty()) {
            EntryNodes[&F] = &EntryBB.front();
        }

        // 2. Scan all instructions in F for exits and calls
        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                // Exit nodes
                if (llvm::isa<llvm::ReturnInst>(&I)) {
                    ExitNodes[&F].push_back(&I);
                }

                // Call nodes and return sites
                if (llvm::isa<llvm::CallBase>(&I)) {
                    const llvm::Instruction *RS = nullptr;
                    if (const auto *II = llvm::dyn_cast<llvm::InvokeInst>(&I)) {
                        const llvm::BasicBlock *NormBB = II->getNormalDest();
                        if (NormBB && !NormBB->empty()) {
                            RS = &NormBB->front();
                        }
                    } else {
                        RS = I.getNextNode();
                    }

                    if (RS) {
                        ReturnSiteMap[&I] = RS;
                        RetSiteToCallMap[RS] = &I;
                    }
                }
            }
        }
    }
}

bool ICFG::isCall(const llvm::Instruction *I) const {
    return I && llvm::isa<llvm::CallBase>(I);
}

bool ICFG::isReturn(const llvm::Instruction *I) const {
    return I && llvm::isa<llvm::ReturnInst>(I);
}

bool ICFG::isEntry(const llvm::Instruction *I) const {
    if (!I) return false;
    const llvm::Function *F = I->getFunction();
    if (!F) return false;
    auto it = EntryNodes.find(F);
    return it != EntryNodes.end() && it->second == I;
}

bool ICFG::isExit(const llvm::Instruction *I) const {
    return isReturn(I);
}

const llvm::CallBase *ICFG::getCallBase(const llvm::Instruction *I) const {
    return llvm::dyn_cast_or_null<llvm::CallBase>(I);
}

const llvm::ReturnInst *ICFG::getReturnInst(const llvm::Instruction *I) const {
    return llvm::dyn_cast_or_null<llvm::ReturnInst>(I);
}

const llvm::Instruction *ICFG::getEntryNode(const llvm::Function *F) const {
    if (!F) return nullptr;
    auto it = EntryNodes.find(F);
    return it != EntryNodes.end() ? it->second : nullptr;
}

const std::vector<const llvm::Instruction*> &ICFG::getExitNodes(const llvm::Function *F) const {
    static const std::vector<const llvm::Instruction*> Empty;
    if (!F) return Empty;
    auto it = ExitNodes.find(F);
    return it != ExitNodes.end() ? it->second : Empty;
}

std::vector<const llvm::Function*> ICFG::getDefinedFunctions() const {
    std::vector<const llvm::Function*> Funcs;
    for (const llvm::Function &F : M) {
        if (!F.isDeclaration() && !F.empty()) {
            Funcs.push_back(&F);
        }
    }
    return Funcs;
}

bool ICFG::isDefined(const llvm::Function *F) const {
    return F && !F->isDeclaration() && !F->empty();
}

std::vector<const llvm::Instruction*> ICFG::getIntraSuccs(const llvm::Instruction *I) const {
    std::vector<const llvm::Instruction*> Succs;
    if (!I) return Succs;

    if (I->isTerminator()) {
        if (llvm::isa<llvm::ReturnInst>(I) || llvm::isa<llvm::UnreachableInst>(I)) {
            return Succs;
        }

        llvm::SmallPtrSet<const llvm::Instruction*, 4> Visited;
        for (const llvm::BasicBlock *SuccBB : llvm::successors(I->getParent())) {
            if (!SuccBB->empty()) {
                const llvm::Instruction *Target = &SuccBB->front();
                if (Visited.insert(Target).second) {
                    Succs.push_back(Target);
                }
            }
        }
        return Succs;
    }

    if (const llvm::Instruction *Next = I->getNextNode()) {
        Succs.push_back(Next);
    }
    return Succs;
}

std::vector<const llvm::Instruction*> ICFG::getIntraPreds(const llvm::Instruction *I) const {
    std::vector<const llvm::Instruction*> Preds;
    if (!I) return Preds;

    if (const llvm::Instruction *Prev = I->getPrevNode()) {
        Preds.push_back(Prev);
        return Preds;
    }

    const llvm::BasicBlock *BB = I->getParent();
    if (!BB) return Preds;

    llvm::SmallPtrSet<const llvm::Instruction*, 4> Visited;
    for (const llvm::BasicBlock *PredBB : llvm::predecessors(BB)) {
        if (const llvm::Instruction *Term = PredBB->getTerminator()) {
            if (Visited.insert(Term).second) {
                Preds.push_back(Term);
            }
        }
    }
    return Preds;
}

std::vector<const llvm::Function*> ICFG::getCallees(const llvm::Instruction *Call, bool DefinedOnly) const {
    std::vector<const llvm::Function*> Callees;
    const auto *CB = getCallBase(Call);
    if (!CB) return Callees;

    llvm::SmallPtrSet<const llvm::Function*, 4> Visited;

    if (const CallGraphEdge *Edge = CG.getEdge(CB)) {
        if (Edge->isDevirtualized && Edge->devirtualizedTarget) {
            if (!DefinedOnly || isDefined(Edge->devirtualizedTarget)) {
                Callees.push_back(Edge->devirtualizedTarget);
                return Callees;
            }
        } else if (!Edge->candidates.empty()) {
            for (llvm::Function *Cand : Edge->candidates) {
                if (Cand && (!DefinedOnly || isDefined(Cand))) {
                    if (Visited.insert(Cand).second) {
                        Callees.push_back(Cand);
                    }
                }
            }
            return Callees;
        } else if (Edge->site.isDirect() && Edge->site.directCallee) {
            if (!DefinedOnly || isDefined(Edge->site.directCallee)) {
                Callees.push_back(Edge->site.directCallee);
                return Callees;
            }
        }
    }

    // Fallback: direct called function on CallBase
    if (const llvm::Function *DirectF = CB->getCalledFunction()) {
        if (!DefinedOnly || isDefined(DirectF)) {
            Callees.push_back(DirectF);
        }
    }

    return Callees;
}

std::vector<const llvm::Instruction*> ICFG::getCalleeEntries(const llvm::Instruction *Call) const {
    std::vector<const llvm::Instruction*> Entries;
    for (const llvm::Function *Callee : getCallees(Call, /*DefinedOnly=*/true)) {
        if (const llvm::Instruction *Entry = getEntryNode(Callee)) {
            Entries.push_back(Entry);
        }
    }
    return Entries;
}

const llvm::Instruction *ICFG::getReturnSite(const llvm::Instruction *Call) const {
    if (!Call) return nullptr;
    auto it = ReturnSiteMap.find(Call);
    return it != ReturnSiteMap.end() ? it->second : nullptr;
}

std::vector<const llvm::Instruction*> ICFG::getReturnSites(const llvm::Instruction *Call) const {
    std::vector<const llvm::Instruction*> Sites;
    if (const llvm::Instruction *RS = getReturnSite(Call)) {
        Sites.push_back(RS);
    }
    return Sites;
}

std::vector<const llvm::Instruction*> ICFG::getCallersOf(const llvm::Function *F) const {
    std::vector<const llvm::Instruction*> Callers;
    if (!F) return Callers;

    llvm::SmallPtrSet<const llvm::Instruction*, 8> Visited;

    // Scan CallGraph edges
    for (const CallGraphEdge &Edge : CG.getEdges()) {
        if (!Edge.site.callInst) continue;

        bool Matches = false;
        if (Edge.isDevirtualized) {
            Matches = (Edge.devirtualizedTarget == F);
        } else if (Edge.site.isDirect()) {
            Matches = (Edge.site.directCallee == F);
        } else {
            for (const llvm::Function *Cand : Edge.candidates) {
                if (Cand == F) {
                    Matches = true;
                    break;
                }
            }
        }

        if (Matches) {
            if (Visited.insert(Edge.site.callInst).second) {
                Callers.push_back(Edge.site.callInst);
            }
        }
    }

    return Callers;
}

std::vector<const llvm::Instruction*> ICFG::getReturnSuccsForExit(const llvm::Instruction *Exit) const {
    std::vector<const llvm::Instruction*> RetSuccs;
    if (!isReturn(Exit)) return RetSuccs;

    const llvm::Function *F = Exit->getFunction();
    if (!F) return RetSuccs;

    llvm::SmallPtrSet<const llvm::Instruction*, 8> Visited;
    for (const llvm::Instruction *Call : getCallersOf(F)) {
        for (const llvm::Instruction *RS : getReturnSites(Call)) {
            if (RS && Visited.insert(RS).second) {
                RetSuccs.push_back(RS);
            }
        }
    }
    return RetSuccs;
}

std::vector<const llvm::Instruction*> ICFG::getExitPredsForReturnSite(const llvm::Instruction *RetSite) const {
    std::vector<const llvm::Instruction*> Exits;
    if (!RetSite) return Exits;

    auto it = RetSiteToCallMap.find(RetSite);
    if (it == RetSiteToCallMap.end()) return Exits;

    const llvm::Instruction *Call = it->second;
    llvm::SmallPtrSet<const llvm::Instruction*, 8> Visited;

    for (const llvm::Function *Callee : getCallees(Call, /*DefinedOnly=*/true)) {
        for (const llvm::Instruction *Exit : getExitNodes(Callee)) {
            if (Visited.insert(Exit).second) {
                Exits.push_back(Exit);
            }
        }
    }

    return Exits;
}

size_t ICFG::getNumNodes() const {
    size_t Count = 0;
    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty()) continue;
        for (const llvm::BasicBlock &BB : F) {
            Count += BB.size();
        }
    }
    return Count;
}

size_t ICFG::getNumIntraEdges() const {
    size_t Count = 0;
    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty()) continue;
        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                Count += getIntraSuccs(&I).size();
            }
        }
    }
    return Count;
}

size_t ICFG::getNumInterEdges() const {
    size_t Count = 0;
    for (const llvm::Function &F : M) {
        if (F.isDeclaration() || F.empty()) continue;
        for (const llvm::BasicBlock &BB : F) {
            for (const llvm::Instruction &I : BB) {
                if (isCall(&I)) {
                    Count += getCalleeEntries(&I).size();
                }
                if (isReturn(&I)) {
                    Count += getReturnSuccsForExit(&I).size();
                }
            }
        }
    }
    return Count;
}

void ICFG::print(llvm::raw_ostream &OS) const {
    OS << "=== ICFG Summary for Module: " << M.getModuleIdentifier() << " ===\n";
    OS << "  Defined Functions : " << getDefinedFunctions().size() << "\n";
    OS << "  Instruction Nodes : " << getNumNodes() << "\n";
    OS << "  Intraprocedural Edges : " << getNumIntraEdges() << "\n";
    OS << "  Interprocedural Edges : " << getNumInterEdges() << "\n";

    for (const llvm::Function *F : getDefinedFunctions()) {
        OS << "  Function @" << F->getName() << ":\n";
        const llvm::Instruction *Entry = getEntryNode(F);
        OS << "    Entry: " << (Entry ? "yes" : "no") << "\n";
        OS << "    Exits: " << getExitNodes(F).size() << "\n";

        for (const llvm::BasicBlock &BB : *F) {
            for (const llvm::Instruction &I : BB) {
                if (isCall(&I)) {
                    auto Callees = getCallees(&I, /*DefinedOnly=*/false);
                    OS << "    Callsite -> { ";
                    for (const llvm::Function *C : Callees) {
                        OS << "@" << C->getName() << " ";
                    }
                    OS << "}\n";
                }
            }
        }
    }
}

} // namespace wasm_analysis
