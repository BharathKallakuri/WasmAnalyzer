#pragma once

#include "WasmSig.h"

#include <llvm/IR/Function.h>
#include <llvm/IR/GlobalVariable.h>
#include <llvm/IR/Module.h>

#include <set>
#include <string>
#include <vector>

namespace wasm_analysis {

/// Represents a single slot in the WebAssembly function table.
struct TableSlot {
    unsigned index = 0;
    llvm::Function *func = nullptr; // nullptr for null/uninitialized slots
    WasmSig sig;

    bool isNull() const { return func == nullptr; }
};

/// Tracks the parsed representation and mutability of a WebAssembly table (e.g. @table_0).
class TableInfo {
public:
    TableInfo() = default;

    /// Parse a table global variable from an LLVM Module.
    /// By default looks for "@table_0" or the first table global found.
    static TableInfo parse(llvm::Module &M, const std::string &tableName = "table_0");

    /// Checks if a valid table was found and parsed.
    bool isValid() const { return TableGlobal != nullptr; }

    /// Returns the underlying LLVM GlobalVariable pointer.
    llvm::GlobalVariable *getGlobal() const { return TableGlobal; }

    /// Table name, e.g. "table_0".
    const std::string &getName() const { return TableName; }

    /// Total number of slots defined in the table initializer.
    size_t size() const { return Slots.size(); }

    /// Returns the slot entry for the given index, or nullptr if out of bounds.
    const TableSlot *getSlot(unsigned index) const {
        if (index >= Slots.size())
            return nullptr;
        return &Slots[index];
    }

    /// Returns the target function in the slot, or nullptr if slot is null or out of bounds.
    llvm::Function *getFunction(unsigned index) const {
        const TableSlot *S = getSlot(index);
        return S ? S->func : nullptr;
    }

    /// Returns true if the slot is null or out of bounds.
    bool isSlotNull(unsigned index) const {
        const TableSlot *S = getSlot(index);
        return !S || S->isNull();
    }

    /// Whether the table is mutable (modified by stores, imported/exported, or external).
    bool isMutable() const { return Mutable; }

    /// Reason why the table is deemed mutable.
    const std::string &getMutabilityReason() const { return MutabilityReason; }

    /// Returns all slot indices whose function has a matching WasmSig.
    std::vector<unsigned> getMatchingSlots(const WasmSig &WantedSig) const;

    /// Returns all candidate functions matching WantedSig, DEDUPLICATED by Function*.
    /// (If a function resides in multiple slots, it appears only once in the set).
    std::set<llvm::Function *> getMatchingFunctions(const WasmSig &WantedSig) const;

    /// Returns all non-null functions present in the table (deduplicated).
    std::set<llvm::Function *> getAllFunctions() const;

private:
    llvm::GlobalVariable *TableGlobal = nullptr;
    std::string TableName;
    std::vector<TableSlot> Slots;
    bool Mutable = false;
    std::string MutabilityReason;

    /// Checks module instructions for any stores or escaping uses that could mutate the table.
    void analyzeMutability(llvm::Module &M);
};

} // namespace wasm_analysis
