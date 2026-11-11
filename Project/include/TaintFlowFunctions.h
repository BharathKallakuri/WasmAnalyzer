#ifndef WASM_ANALYSIS_TAINTFLOWFUNCTIONS_H
#define WASM_ANALYSIS_TAINTFLOWFUNCTIONS_H

#include "ICFG.h"
#include "TaintDomain.h"

#include <llvm/IR/Instruction.h>
#include <llvm/IR/Instructions.h>
#include <llvm/IR/Module.h>

#include <vector>

namespace wasm_analysis {

/// Transfer functions for IFDS Interprocedural Taint Analysis.
///
/// Implements distributive transfer functions f: D -> 2^D across all 4 ICFG transitions,
/// coupled with a stack frame relative-offset memory model.
class TaintFlowFunctions {
public:
    TaintFlowFunctions(const llvm::Module &M, const ICFG &G);

    const llvm::Module &getModule() const { return M; }
    const ICFG &getICFG() const { return G; }

    /// Intraprocedural transfer function: Curr -> Succ
    std::vector<TaintFact> getIntraFlow(const llvm::Instruction *Curr,
                                        const llvm::Instruction *Succ,
                                        const TaintFact &InFact) const;

    /// Call-to-start transfer function: maps caller actual arguments to callee formal parameters
    std::vector<TaintFact> getCallToStartFlow(const llvm::CallBase *Call,
                                             const llvm::Function *Callee,
                                             const TaintFact &InFact) const;

    /// Return-to-caller transfer function: maps callee return value to caller return site
    std::vector<TaintFact> getReturnFlow(const llvm::CallBase *Call,
                                        const llvm::Function *Callee,
                                        const llvm::Instruction *Exit,
                                        const llvm::Instruction *RetSite,
                                        const TaintFact &InFact) const;

    /// Call-to-return bypass transfer function: preserves caller-local facts
    std::vector<TaintFact> getCallToReturnFlow(const llvm::CallBase *Call,
                                              const llvm::Instruction *RetSite,
                                              const TaintFact &InFact) const;

    /// Resolves whether a pointer value points to a relative stack offset in an alloca.
    static bool resolveStackOffset(const llvm::Value *Ptr,
                                   const llvm::Value *&StackBaseOut,
                                   int64_t &OffsetOut);

private:
    const llvm::Module &M;
    const ICFG &G;

    void handleBinaryOp(const llvm::BinaryOperator *BO,
                        const TaintFact &InFact,
                        std::vector<TaintFact> &Out) const;
    void handleCast(const llvm::CastInst *CI,
                    const TaintFact &InFact,
                    std::vector<TaintFact> &Out) const;
    void handleGEP(const llvm::GetElementPtrInst *GEP,
                   const TaintFact &InFact,
                   std::vector<TaintFact> &Out) const;
    void handleLoad(const llvm::LoadInst *LI,
                    const TaintFact &InFact,
                    std::vector<TaintFact> &Out) const;
    void handleStore(const llvm::StoreInst *SI,
                     const TaintFact &InFact,
                     std::vector<TaintFact> &Out) const;
    void handleCall(const llvm::CallBase *CB,
                    const TaintFact &InFact,
                    std::vector<TaintFact> &Out) const;
};

} // namespace wasm_analysis

#endif // WASM_ANALYSIS_TAINTFLOWFUNCTIONS_H
