# Static Analysis of WebAssembly-Lifted LLVM IR with Phasar

## 1. The Challenge: WebAssembly vs. Standard LLVM IR
Analyzing LLVM IR decompiled (lifted) from WebAssembly (Wasm) fundamentally differs from analyzing native C/C++ LLVM IR. While tools like **NotDec** successfully recover types and promote variables to Static Single Assignment (SSA) form, they leave behind Wasm-specific architectural artifacts that break standard static analyzers like Phasar.

### Core Differences
*   **Linear Memory:** Wasm lacks distinct memory objects (like stack/heap allocations). Everything lives in a single byte array (Linear Memory). Pointers are merely `i32` offsets.
*   **Embedded Allocators:** Standard C/C++ uses OS-level `malloc`/`free`. Wasm embeds the entire allocator (e.g., `dlmalloc`) directly into the module. You must manually model these functions in Phasar to avoid analyzing the allocator's internal free-list logic.
*   **Shadow Stack:** Address-taken local variables are stored in a linear memory "shadow stack" managed by a global pointer (`@__stack_pointer`), complicating alias analysis.
*   **Function Tables:** Wasm strictly separates code and data. Function pointers do not exist. Indirect calls (`call_indirect`) use an integer index to look up a function signature in a global table (`@table_0`).

## 2. The Indirect Call Problem
Phasar relies on a complete **Inter-procedural Control Flow Graph (ICFG)** to track data flow across functions. It ships with native indirect call resolvers (like Class Hierarchy Analysis) designed for standard C++ vtables. 

When Phasar encounters Wasm-lifted IR:
1.  It sees a generic pointer loaded from a global array (`@table_0`) via an integer offset.
2.  It fails to statically reason about this integer arithmetic.
3.  The analysis halts at the `call_indirect` site, creating a "black hole" where data-flow tracking (taint, constants) abruptly stops, leading to incomplete security analysis.

## 3. The Solution: LLVM Devirtualization Pass
To use Phasar, you must write a custom LLVM transformation pass that runs *before* Phasar initializes. This pass translates Wasm's integer-based table lookups into explicit control flow that Phasar understands.

### Phase A: Target Resolution
When your pass encounters an indirect call, it must determine the valid targets by analyzing the NotDec instruction chain (`GEP -> Bitcast -> Load -> Call`).
1.  **Signature Matching (Fast Path):** Extract the expected function signature from the `BitCastInst`. Filter the global `@table_0` array, keeping only functions that perfectly match this signature. WebAssembly's strict runtime type-checking guarantees this is safe.
2.  **Value-Set Analysis (VSA):** If multiple functions share the same signature, use LLVM's `ScalarEvolution` (SCEV) to track the integer index variable backwards. Determine its minimum and maximum bounds to narrow down the exact indices accessed in the table.

### Phase B: IR Restructuring
Shatter the basic block containing the indirect call and replace it with explicit branching:
1.  **Switch Statement:** Insert a `switch` instruction using the dynamically calculated integer index as the condition.
2.  **Direct Calls:** Create a `case` block for every resolved target. Insert a *direct* `call` to the target function.
3.  **PHI Node:** Merge the execution paths back into a continuation block using a `PHINode` to collect the return values from the direct calls.
4.  **Cleanup:** Delete the original indirect `CallInst`.

## 4. Phasar's Role Post-Devirtualization
Once you hand this devirtualized LLVM IR to Phasar's `ProjectIRDB`, its ICFG builder natively parses the `switch` statements and draws perfect inter-procedural edges into the target functions. 

You can now successfully execute advanced static analysis via Phasar's IFDS/IDE solvers:
*   **Inter-Procedural Constant Propagation:** Track hardcoded indices and parameters across module boundaries to prove exactly which code paths execute.
*   **Taint Analysis:** Define sources (e.g., WASI imports like `@__wasi_fd_read`) and sinks. Phasar will track tainted data precisely across what used to be impenetrable Wasm indirect call boundaries.
*   **Typestate Analysis:** Statically verify state machines, such as ensuring file descriptors are initialized before they are read.
