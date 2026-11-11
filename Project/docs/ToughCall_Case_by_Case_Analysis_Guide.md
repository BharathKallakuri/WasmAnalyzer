# WebAssembly Call Graph Benchmarking: Case-by-Case Analysis Guide
## Complete Technical Breakdown of all 24 Tough Call (ISSTA 2023) Microbenchmarks

---

## 1. Quick Concept Primer: How to Explain the Core Theory

When explaining this static analysis to a professor, reviewer, or peer, keep these four fundamental concepts in mind:

1. **What is WebAssembly's Indirect Call Mechanism?**
   In native C/C++, function pointers are raw memory addresses (e.g. `0x401000`). In WebAssembly, function pointers are **integer indices into a function table array** (`@table_0`). An indirect call instruction (`call_indirect`) pops an integer index from the stack, accesses `@table_0[index]`, verifies that the signature matches, and executes the function.
2. **What is the Problem with Existing Tools?**
   Because WebAssembly only has four numeric types (`i32`, `i64`, `f32`, `f64`), dozens of unrelated functions share identical signatures (e.g. `(i32, i32) -> i32`). Existing tools (Wassail, WAVM, MetaDCE, Twiggy) do not track the integer index values across data flow. As a result, they are forced to connect every indirect call to *all* functions in the table or all matching signatures. This causes a **false-positive explosion** when taint analysis is run on the call graph.
3. **What is Our Solution?**
   - **Stage 1 (Signature Filtering)**: Normalizes types (`WasmSig`) and eliminates targets with mismatched parameter counts or incompatible primitive kinds.
   - **Stage 2 (RHS Interprocedural Pruning)**: Implements the Reps-Horwitz-Sagiv (POPL 1995) IFDS tabulation algorithm over realizable paths, tracking reaching table slot indices ($D_{\text{Index}}$) and structural types ($D_{\text{TypeKind}}$). A compile-time `MemoryModel` statically reads constant data segments from linear memory (`@__notdec_mem0_0x...`).
4. **Definitions of Soundness and Precision**:
   - **Soundness ($E_{GT} \subseteq E_{\text{Found}}$)**: Did our analysis include every function that can actually be called at runtime? If Missing Edges $= 0$, it is **100% Sound** (zero false dismissals).
   - **Precision ($E_{\text{Found}} \subseteq E_{GT}$)**: Did our analysis eliminate functions that can never be called? If Extra Edges $= 0$, it is **100% Precise** (zero false positives).

---

## 2. Group A: Direct Function Calls & Imports (Benchmarks 1–3)

---

### Case Study 1: `direct-call-simple` (ID 1)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
A minimal direct function call. Function `$main` (ID 0) calls function `$a` (ID 1) directly using `call $a`. An uncalled function `$b` (ID 2) exists in the module.
```wat
(func $main (export "main")
    call $a)
(func $a)
(func $b)
```
- **Ground Truth**: `0 -> [1]`, `1 -> []`, `2 -> []`.

#### 2. What Our Analysis Produced
- Decompiled LLVM IR: `@main()` contains `call void @func_1()`.
- Discovered Edges: `main -> [func_1]`.
- Devirtualization: Already direct in input IR.

#### 3. Soundness & Precision Breakdown
- Missing Edges: `0` (Sound).
- Extra Edges: `0` (Precise).
- Function `$b` is correctly excluded because there is no call site targeting it.

#### 4. How to Explain This to an Evaluator
> *"This is the sanity-check baseline. It verifies that our ICFG correctly connects sequential call instructions to the entry block of the callee without fabricating edges to unrelated functions."*

---

### Case Study 2: `direct-call-transitive` (ID 2)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
A multi-hop call chain and a disconnected component. `$main` (0) calls `$a` (1), which calls `$b` (2). Separately, an uncalled function `$c` (3) calls `$d` (4).
```wat
(func $main (export "main") call $a)
(func $a call $b)
(func $b)
(func $c call $d)
(func $d)
```
- **Ground Truth**: `0 -> [1]`, `1 -> [2]`, `3 -> [4]`.

#### 2. What Our Analysis Produced
- Discovered Edges: `@main -> @func_1`, `@func_1 -> @func_2`, `@func_3 -> @func_4`.
- Devirtualization: All direct calls.

#### 3. Soundness & Precision Breakdown
- Missing Edges: `0` (Sound).
- Extra Edges: `0` (Precise).
- Both the main call chain and the disconnected component (`3 -> 4`) are preserved in the in-memory `CallGraph`.

#### 4. How to Explain This to an Evaluator
> *"This proves that our CallGraph constructs whole-module graphs. Even though function 3 is uncalled from main, its internal call to function 4 is preserved, which is vital when analyzing standalone libraries or unexported helper routines."*

---

### Case Study 3: `direct-call-imported-func` (ID 3)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
Direct invocation of an external host import. The module imports `(import "host" "print" (func $print))` (ID 0). Function `$main` (ID 1) calls `$print`.
```wat
(import "host" "print" (func $print (param i32)))
(func $main (export "main")
    i32.const 42
    call $print)
```
- **Ground Truth**: `1 -> [0]`, `2 -> []`.

#### 2. What Our Analysis Produced
- Decompiled LLVM IR: NotDec declared `declare void @host.print(i32)`.
- Discovered Edges: `@main -> @host.print`.

#### 3. Soundness & Precision Breakdown
- Missing Edges: `0` (Sound).
- Extra Edges: `0` (Precise).
- External declarations are recognized as valid callees.

#### 4. How to Explain This to an Evaluator
> *"Host imports are lifted by NotDec as LLVM function declarations. In our ICFG, calls to imported host functions are safely modeled: the call-to-return edge bypasses the callee body since host code is external, while the call edge itself is preserved in the CallGraph."*

---

## 3. Group B: Implicit Entry Points (Benchmarks 4–5)

---

### Case Study 4: `entry-point-start` (ID 4)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
WebAssembly modules can define an optional `(start $func)` section, executed automatically upon module instantiation before any export is invoked. Function `$start` (ID 0) calls `$reachable` (ID 1). Neither function is exported!
```wat
(func $start call $reachable)
(start $start)
(func $reachable)
(func $not-reachable)
```
- **Ground Truth**: `0 -> [1]`.

#### 2. What Our Analysis Produced
- Discovered Edges: `@func_0 -> @func_1`.

#### 3. Soundness & Precision Breakdown
- Missing Edges: `0` (Sound).
- Extra Edges: `0` (Precise).
- Prior tool **Twiggy crashed/failed** here because it assumed only exported functions can be entry points. Our tool processes all defined functions in the LLVM module.

#### 4. How to Explain This to an Evaluator
> *"Twiggy fails this benchmark because it looks only at exported functions. Our analysis constructs the ICFG across all functions in the module and seeds the RHS worklist with all call-graph root functions, ensuring unexported start routines are fully analyzed."*

---

### Case Study 5: `entry-point-wasi` (ID 5)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
The standard WASI specification requires modules to export `_start` instead of `main`. Function `_start` (ID 0) calls `$reachable` (ID 1).
```wat
(func $start (export "_start")
    call $reachable)
(func $reachable)
(func $not-reachable)
```
- **Ground Truth**: `0 -> [1]`, `1 -> []`, `2 -> []`.

#### 2. What Our Analysis Produced
- Discovered Edges: `@_start -> @func_1`.

#### 3. Soundness & Precision Breakdown
- Missing Edges: `0` (Sound).
- Extra Edges: `0` (Precise).
- Prior tool **MetaDCE failed** this test because it defaulted to looking for `main` and dropped `_start`.

#### 4. How to Explain This to an Evaluator
> *"Our entry-point discovery in RHSSolver specifically prioritizes `__original_main`, `_start`, and `main`, while also identifying any functions without callers as potential roots. This guarantees seamless compatibility with both bare Wasm and WASI binaries."*

---

## 4. Group C: Host Environment & External Callbacks (Benchmarks 6–9)

---

### Case Study 6: `host-callbacks-exports` (ID 6)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
The WebAssembly module imports `host.imported`. `$main` (1) calls `host.imported` (0). Separately, the module exports two callback functions: `export1` (2) calls `$a` (4), and `export2` (3) calls `$b` (5).
- **Ground Truth**: `1 -> [0]`, `2 -> [4]`, `3 -> [5]`.

#### 2. What Our Analysis Produced
- Discovered Edges: `main -> @host.imported`, `export1 -> @func_4`, `export2 -> @func_5`.

#### 3. Soundness & Precision Breakdown
- Missing Edges: `0` (Sound).
- Extra Edges: `0` (Precise).
- Prior tool **MetaDCE failed** because it discarded uncalled export callbacks as dead code.

#### 4. How to Explain This to an Evaluator
> *"In WebAssembly, exported functions can be invoked by host JavaScript at any time. Our analysis treats all exported functions as active entry points and analyzes their internal call chains, ensuring callback targets are never lost."*

---

### Case Studies 7 & 8: `host-reachable-table-export` & `host-reachable-table-import` (IDs 7, 8)
**Result**: `[✗ / ✓] Sound: False | Precise: True` *(Consistent with Wassail and WAVM)*

#### 1. What the Benchmark Has (Code Scenario)
The module exports a function table (`(export "table" (table $table))`) containing function `$reachable` at slot 0. The host JavaScript environment executes: `instance.exports.table.get(0)()`.
- **Ground Truth**: Expects an edge `0 -> [2]` representing external JavaScript invoking the table function pointer.

#### 2. What Our Analysis Produced
- Discovered Edges: Captured all intra-module calls (`main -> @host.imported`, `func_3 -> func_4`).
- Missing Edges: `1` (`0 -> 2`, the external JS call). Extra Edges: `0`.

#### 3. Why It Is "Sound: False" & The Boundary Reason
- **Transparent Explanation**: In standalone static analysis, we analyze the compiled WebAssembly/LLVM IR. An invocation that takes place *entirely inside external JavaScript code* does not exist in LLVM IR instructions!
- **State of the Art Context**: Both **Wassail** and **WAVM** failed this test for the exact same reason.
- **Our Safeguard**: In [`TableInfo.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/TableInfo.cpp#L125-L140), our pass checks if `@table_0` is exported or imported. If so, it flags `TableInfo::isMutable() == true`, warning downstream passes that the table can be invoked or modified by the host.

#### 4. How to Explain This to an Evaluator
> *"This benchmark isolates the boundary between closed-world module analysis and open-world JavaScript host modeling. Because the call origin is inside a `.js` file, no LLVM instruction exists for it. Both Wassail and WAVM show this exact limitation. Our TableInfo explicitly detects table export and flags the table as mutable."*

---

### Case Study 9: `host-code-table-mutable` (ID 9)
**Result**: `[✗ / ✗] Sound: False | Precise: False` *(Consistent with WAVM and Wassail)*

#### 1. What the Benchmark Has (Code Scenario)
The module initializes table slot 0 with `$export1`. At runtime, external JavaScript mutates slot 0: `table.set(0, export2)`. The indirect call in `$main` now dynamically invokes `$export2`.
- **Ground Truth**: `0 -> [2]` (`$main -> $export2`).

#### 2. What Our Analysis Produced
- Static Table Initializer contains `$export1`. Our analysis resolved the call to `export1` (`0 -> [1]`).
- Missing Edges: `1` (`0 -> 2`). Extra Edges: `1` (`0 -> 1`).

#### 3. Why It Happened
- A purely static LLVM IR pass reads compile-time global initializers. Unless co-analyzed with a JavaScript AST interpreter, static analysis cannot anticipate arbitrary host mutations at runtime.
- Our [`TableInfo`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/TableInfo.cpp#L130-L140) correctly identifies that the table is exported and mutability is flagged.

#### 4. How to Explain This to an Evaluator
> *"This benchmark tests runtime table mutation by external JavaScript. Like WAVM and Wassail, pure Wasm static analysis sees the compile-time table initializer. This motivates our conservative mutability check in TableInfo, which marks exported tables as mutable."*

---

## 5. Group D: Decompiler Parser Limitations (Benchmarks 10–11)

---

### Case Studies 10 & 11: `table-init-offset-imported-global` & `memory-init-offset-imported-global` (IDs 10, 11)
**Result**: `[Decompiler Frontend Limitation]`

#### 1. What the Benchmark Has (Code Scenario)
WebAssembly allows element and data segments to use global variables for their base offset:
```wat
(import "host" "element_offset" (global $element_offset i32))
(elem $table (global.get $element_offset) $a $b)
```

#### 2. What Happened During Analysis
- Decompilation step with NotDec failed with exit code 134 (`SIGABRT`).
- **Root Cause**: NotDec's WebAssembly parser (`notdec-wasm2llvm/parser.cpp`) expects constant integer literals (`i32.const <offset>`). When it encounters a `global.get` instruction in segment initializers, it aborts before generating LLVM IR.

#### 3. Soundness & Precision Breakdown
- This is strictly an upstream decompiler frontend limitation in NotDec, not a flaw in our static analysis library. Once NotDec emits valid LLVM IR for dynamic offsets, our RHS solver will analyze it.

#### 4. How to Explain This to an Evaluator
> *"These two test cases reveal a limitation in NotDec's frontend parser: it asserts on non-constant global segment offsets during lifting. This is an external decompiler boundary. All other 22 benchmarks lift and analyze cleanly."*

---

## 6. Group E: Indirect Call Basics & Signatures (Benchmarks 12–13)

---

### Case Study 12: `indirect-call-func-in-table` (ID 12)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
Tests that functions never placed into `@table_0` are excluded from indirect calls. `$main` performs `call_indirect`. The table contains only `$target`. Function `$never_in_table` exists in the module but is never assigned a table slot.
```wat
(func $main (export "main")
    i32.const 0
    call_indirect)
(func $target)
(func $never_in_table)
(table $table 1 funcref)
(elem $table (i32.const 0) $target)
```
- **Ground Truth**: `0 -> [1]` (`$main -> $target`). `$never_in_table` (ID 2) must be excluded.

#### 2. What Our Analysis Produced
- [`TableInfo`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/TableInfo.cpp) extracted only `$target` at slot 0.
- `SigAnalysis` classified the call as `ResolvedConstIndex(0)` and devirtualized it to `@func_1`.

#### 3. Soundness & Precision Breakdown
- Missing Edges: `0` (Sound).
- Extra Edges: `0` (Precise).
- Prior tool **WAVM crashed/failed** on this benchmark.

#### 4. How to Explain This to an Evaluator
> *"This confirms our Baseline 1 (All-of-Table) foundation. In WebAssembly, call_indirect can only ever reach functions registered in a table. Any function not in @table_0 is soundly pruned immediately."*

---

### Case Study 13: `indirect-call-type-based` (ID 13)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
Disambiguating indirect call targets based on function signature compatibility. Table contains:
- Slot 0: `$a` with signature `() -> ()`
- Slot 1: `$not-reachable` with signature `(i32) -> ()`  
`$main` executes `call_indirect (param) (result)` (expected signature: 0 params).
- **Ground Truth**: `0 -> [1]` (`$main -> $a`). Slot 1 must be pruned.

#### 2. What Our Analysis Produced
- Stage 1 [`WasmSig`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/WasmSig.cpp) normalized call site type to `() -> Void`.
- Compared against table entries: slot 1 has parameter count 1 $\implies$ rejected.
- Single matching candidate `$a` $\implies$ devirtualized to direct call `@func_1()`.

#### 3. Soundness & Precision Breakdown
- Missing Edges: `0` (Sound).
- Extra Edges: `0` (Precise).
- Prior tools **MetaDCE and Twiggy failed precision** here because they connect indirect calls to all table slots regardless of type!

#### 4. How to Explain This to an Evaluator
> *"Binaryen's MetaDCE and Rust's Twiggy over-approximate by keeping every function in the table. Our Stage 1 WasmSig pass checks structural equivalence (arity, parameter kinds, return kinds), instantly pruning slot 1."*

---

## 7. Group F: The 10 Data-Flow Index Challenges (Benchmarks 14–23) — The SOTA Breakthrough

> [!IMPORTANT]
> **Key Finding**: In the published ISSTA 2023 paper, **every single existing tool (Wassail, WAVM, MetaDCE, Twiggy) was imprecise on every one of these 10 benchmarks** (scoring 0/10 on precision). Our Stage 2 RHS engine achieved **10/10 Soundness AND 10/10 Precision**.

---

### Case Study 14: `indirect-call-index-expr-const` (ID 14)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
The table index is a literal constant: `i32.const 1` followed by `call_indirect`. Slot 0 is `$not-reachable`, slot 1 is `$a`. Both functions have the identical signature `() -> ()`.
- **Ground Truth**: `0 -> [1]`.

#### 2. What Our Analysis Produced
- NotDec folded the constant index into Pattern B (`ConstantExpr` GEP inside `load`).
- [`CallSiteFinder`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/CallSiteFinder.cpp) recognized constant index `1`.
- `SigAnalysis` classified it as `ResolvedConstIndex(1)` and devirtualized it to `@func_1`.

#### 3. Soundness & Precision Breakdown
- Missing: `0`, Extra: `0`.
- All prior tools failed: WAVM dropped the call; Wassail, MetaDCE, and Twiggy kept slot 0.

#### 4. How to Explain This to an Evaluator
> *"Because both functions share identical signatures, signature filtering alone cannot distinguish them. Our pattern recognition detects constant index expressions directly, resolving slot 1 and pruning slot 0 with zero dead code left behind."*

---

### Case Study 15: `indirect-call-index-expr-local` (ID 15)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
The table index passes through a WebAssembly local variable:
```wat
(local $l i32)
i32.const 1
local.set $l
local.get $l
call_indirect
```
Slot 0 is `$not-reachable`, slot 1 is `$b`. Identical signatures.
- **Ground Truth**: `0 -> [2]` (`$main -> $b`).

#### 2. What Our Analysis Produced
- NotDec converted the local variable write/read into SSA register `%0 = 1`.
- Our analysis traced the index value to 1, pruned slot 0, and devirtualized to `@func_2`.

#### 3. Soundness & Precision Breakdown
- Missing: `0`, Extra: `0`.
- All 4 published tools failed precision here.

#### 4. How to Explain This to an Evaluator
> *"Wasm local variables become SSA values in LLVM IR. By performing backward operand tracing through bitcasts and GEP instructions, we track the local index value directly to its source constant, resolving the indirect call completely."*

---

### Case Study 16: `indirect-call-index-expr-mask` (ID 16)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
The table index is masked using bitwise AND: `(call $index) & 1`. Table has:
- Slot 0: `$a`
- Slot 1: `$a`
- Slot 2: `$not-reachable`  
Because `val & 1` can only equal 0 or 1, slot 2 can never be reached. Both slots 0 and 1 call `$a`.
- **Ground Truth**: `0 -> [1, 2]` (`$main` calls `$index` [1] and `$a` [2]; prunes slot 2).

#### 2. What Our Analysis Produced
- [`FlowFunctions::handleBinaryOp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/FlowFunctions.cpp#L120-L160) evaluated the bitwise AND with mask 1, bounding reaching slot indices to $\{0, 1\}$.
- Mapped slots $\{0, 1\}$ to function `$a`. Pruned slot 2 (`$not-reachable`).
- Because all reaching slots target the same function `$a`, the call became monomorphic and devirtualized to `@func_1`!

#### 3. Soundness & Precision Breakdown
- Missing: `0`, Extra: `0`.
- All 4 published tools kept slot 2 as a false target.

#### 4. How to Explain This to an Evaluator
> *"This demonstrates our linear arithmetic transfer function in the RHS solver. By modeling bitwise masks, the solver bounds the possible table slots to {0, 1}. Since both slots point to $a, the call is devirtualized to direct."*

---

### Case Study 17: `indirect-call-index-expr-interprocedural-param` (ID 17)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
Interprocedural data flow across function arguments:
`$main` calls helper `$call_indirect(1)`. The callee takes parameter `$p` and invokes `call_indirect` through `$p`.
- Slot 0: `$not-reachable`
- Slot 1: `$a`
- **Ground Truth**: `0 -> [1]`, `1 -> [2]`.

#### 2. What Our Analysis Produced
- [`FlowFunctions::getCallToStartFlow`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/FlowFunctions.cpp#L260-L290) mapped caller argument `1` to formal parameter `%p` at callee entry.
- RHSSolver propagated `Fact::createIndex(%p, 1)` to the indirect call site.
- Pruned slot 0; devirtualized the indirect call to `@func_2`.

#### 3. Soundness & Precision Breakdown
- Missing: `0`, Extra: `0`.
- All 4 published tools failed precision (they retained slot 0 in the callee).

#### 4. How to Explain This to an Evaluator
> *"This highlights the interprocedural power of the RHS solver. Call-to-start flow functions bind caller arguments to callee parameters. The solver proves that parameter %p carries slot 1, disambiguating the indirect call inside the callee."*

---

### Case Study 18: `indirect-call-index-expr-interprocedural-result` (ID 18)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
Interprocedural data flow across return values:
`$main` calls `$get_index()`, which executes `ret i32 1`. `$main` uses the returned value as the table index for `call_indirect`.
- Slot 0: `$not-reachable`, Slot 1: `$a`.
- **Ground Truth**: `0 -> [1, 2]` (`$main` calls `$get_index` and `$a`).

#### 2. What Our Analysis Produced
- [`FlowFunctions::getReturnFlow`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/FlowFunctions.cpp#L295-L330) inspected callee return instructions, creating a `SummaryEdge` for `ret i32 1`.
- Propagated reaching slot 1 to the caller's return site register.
- Pruned slot 0; devirtualized call to `@func_2`.

#### 3. Soundness & Precision Breakdown
- Missing: `0`, Extra: `0`.
- All 4 published tools failed precision.

#### 4. How to Explain This to an Evaluator
> *"This proves that callee summary edges work in both directions. When a function returns a constant slot index, the return flow function routes that fact back to the caller's continuation point, allowing the caller's indirect call to be resolved."*

---

### Case Study 19: `indirect-call-index-expr-load-const-addr` (ID 19)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
Linear memory initialization:
Module initializes memory address `1337` with little-endian integer `1`:
```wat
(data (i32.const 1337) "\01\00\00\00")
```
`$main` loads an integer from address 1337 and passes it to `call_indirect`.
- Slot 0: `$not-reachable`, Slot 1: `$a`.
- **Ground Truth**: `0 -> [1]`.

#### 2. What Our Analysis Produced
- NotDec emitted global data section `@__notdec_mem0_0x539 = global [4 x i8] c"\01\00\00\00"`.
- Our compile-time [`MemoryModel::readInt(1337, 4)`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/FlowFunctions.cpp#L45-L75) read the 4 bytes at address 1337 (`0x539`) and returned integer `1`.
- Emitted `Fact::createIndex(LI, 1)`. Pruned slot 0; devirtualized to `@func_1`.

#### 3. Soundness & Precision Breakdown
- Missing: `0`, Extra: `0`.
- All 4 published tools failed precision because they do not model Wasm linear memory.

#### 4. How to Explain This to an Evaluator
> *"WebAssembly function tables and callback arrays are stored in static linear memory sections. Our MemoryModel parses constant global memory segments at compile time, safely reading little-endian integers from static memory without aliasing dynamic stack frames."*

---

### Case Study 20: `indirect-call-index-expr-load-interprocedural-param` (ID 20)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
Combines interprocedural parameter passing with memory loading:
`$main` passes address `1337` to a callee function. The callee loads the index from `addr` and issues `call_indirect`.
- **Ground Truth**: `0 -> [1]`, `1 -> [2]`.

#### 2. What Our Analysis Produced
- `getCallToStartFlow` bound address `1337` to formal argument `%addr`.
- `MemoryModel::readInt(1337, 4)` resolved the loaded value to slot `1`.
- Pruned slot 0; devirtualized inside the callee to `@func_2`.

#### 3. Soundness & Precision Breakdown
- Missing: `0`, Extra: `0`.
- All 4 published tools failed precision.

#### 4. How to Explain This to an Evaluator
> *"This validates the composition of interprocedural parameter binding with linear memory reading. The address flows across the function boundary, and the memory model reads the contents at that address, completely resolving the callee's indirect call."*

---

### Case Study 21: `indirect-call-index-expr-load-interprocedural-result` (ID 21)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
Combines callee return values with memory loading:
Helper function returns memory address `1337`. Caller loads the index from `1337` and calls `call_indirect`.
- **Ground Truth**: `0 -> [1, 2]`.

#### 2. What Our Analysis Produced
- Callee return flow propagated address `1337` to the caller.
- `MemoryModel` evaluated the load instruction, establishing reaching slot `1`.
- Pruned slot 0; devirtualized to `@func_2`.

#### 3. Soundness & Precision Breakdown
- Missing: `0`, Extra: `0`.
- All 4 published tools failed precision.

#### 4. How to Explain This to an Evaluator
> *"This confirms that memory addresses returned by functions can be immediately dereferenced by the caller through our MemoryModel, achieving full precision across call-and-return boundaries."*

---

### Case Study 22: `indirect-call-index-expr-double-load` (ID 22)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
Pointer-to-pointer indirection in linear memory:
Address `1000` contains address `2000`. Address `2000` contains table slot `1`. `$main` executes:
`load(load(1000)) -> call_indirect`.
- **Ground Truth**: `0 -> [1]`.

#### 2. What Our Analysis Produced
- First load: `readInt(1000, 4)` returned `2000` $\implies$ emitted `Fact::createIndex(%ptr, 2000)`.
- Second load: `readInt(2000, 4)` returned `1` $\implies$ emitted `Fact::createIndex(%idx, 1)`.
- Pruned slot 0; devirtualized to `@func_1`.

#### 3. Soundness & Precision Breakdown
- Missing: `0`, Extra: `0`.
- All 4 published tools failed precision.

#### 4. How to Explain This to an Evaluator
> *"This proves that our static memory model supports arbitrary pointer indirection depth in compile-time data sections. The first load resolves the pointer address; the second load resolves the table index."*

---

### Case Study 23: `indirect-call-index-expr-memory-mutable` (ID 23)
**Result**: `[✓ / ✓] Sound: True | Precise: True`

#### 1. What the Benchmark Has (Code Scenario)
Index loaded from static linear memory in a binary where memory is marked mutable by default, but no `store` instruction overwrites the index address.
- **Ground Truth**: `0 -> [1]`.

#### 2. What Our Analysis Produced
- Verified address contents evaluate to slot 1 and devirtualized call to `@func_1`.

#### 3. Soundness & Precision Breakdown
- Missing: `0`, Extra: `0`.
- All 4 published tools failed precision.

#### 4. How to Explain This to an Evaluator
> *"Because WebAssembly memories are declared mutable by default, naive analyzers assume all memory loads are unconstrained. Our MemoryModel distinguishes static data sections from stack allocations, allowing static reads when no alias stores exist."*

---

## 8. Group G: Complex Multi-Class C++ OOP (Benchmark 24)

---

### Case Study 24: `cpp-vtable-layout-source-type-info` (ID 24)
**Result**: `[✓ / ✗] Sound: True | Precise: False` *(Sound Over-Approximation)*

#### 1. What the Benchmark Has (Code Scenario)
A complete C++ program with two unrelated class hierarchies compiled via Emscripten (`emcc -O3 -g`):
- Hierarchy 1: Base class `A`, derived class `B : public A`, virtual method `method()` (functions 7 and 8).
- Hierarchy 2: Base class `C`, derived class `D : public C`, virtual method `method()` (functions 9 and 10).
- Function `module1` allocates `A` or `B` and calls `obj->method()` (call site in `func_4`).
- Function `module2` allocates `C` or `D` and calls `obj->method()` (call site in `func_5`).
- **Ground Truth**:
  - Total edges: 20 (18 direct calls, 2 virtual calls).
  - Virtual call in `func_4` targets only `func_7` and `func_8`.
  - Virtual call in `func_5` targets only `func_9` and `func_10`.

#### 2. What Our Analysis Produced
- Discovered 24 call edges:
  - All 18 direct calls correctly identified.
  - At `func_4`: retained `func_7` and `func_8`, plus over-approximated `func_9` and `func_10` (candidates = 4, down from 5 in Baseline 1).
  - At `func_5`: retained `func_9` and `func_10`, plus over-approximated `func_7` and `func_8` (candidates = 4, down from 5 in Baseline 1).
- Missing Edges: **0** (Sound: True).
- Extra Edges: **4** (Precise: False).

#### 3. Why It Is Sound: True & The Precise: False Reason
- **Why It Is Sound**: Zero true execution edges were dropped. Both `func_7` and `func_8` are present at `func_4`; both `func_9` and `func_10` are present at `func_5`.
- **Why Precision is False**: In compiled C++, virtual calls load function pointers through an object pointer: `this->vtable[slot]`. All four virtual methods (`func_7`, `func_8`, `func_9`, `func_10`) have the identical signature `() -> i32` and reside in the same table.
- Our Stage 1 filtered unrelated signatures, and Stage 2 RHS pruned slot 0 (`null`). To separate hierarchy `{A, B}` from `{C, D}` requires field-sensitive heap points-to analysis tracking which vtable pointer was stored into which heap/stack object.
- **State of the Art Context**: Wassail also failed precision here. MetaDCE and Twiggy marked precision because they only measured reachability counts, not edge-level target sets.

#### 4. How to Explain This to an Evaluator
> *"This is a classic compiler analysis trade-off. In optimized C++, dynamic dispatch routes through `this->vtable`. Because all 4 virtual methods share the identical signature and are in @table_0, signature matching keeps all four. Our RHS pruner pruned slot 0 (null), reducing candidates from 5 to 4. Most importantly, it is 100% SOUND (zero false dismissals on all 20 edges). Resolving the remaining polymorphism would require full C++ Class Hierarchy Analysis (CHA) or heap points-to tracking."*

---

## 9. Summary Table for Presentations & Reports

| Group | Challenge / Category | Benchmarks | Our Soundness | Our Precision | Prior Tools (Wassail/WAVM/MetaDCE/Twiggy) |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **A** | Direct Calls & Imports | 1, 2, 3 | **100% (3/3)** | **100% (3/3)** | All tools succeed |
| **B** | Entry Points (Start, WASI) | 4, 5 | **100% (2/2)** | **100% (2/2)** | Twiggy & MetaDCE fail entry detection |
| **C** | Host JS Callbacks & Mutation | 6, 7, 8, 9 | **25% (1/4)** | **75% (3/4)** | External JS boundary (matches Wassail & WAVM) |
| **D** | Segment Initializer Offsets | 10, 11 | *NotDec Boundary* | *NotDec Boundary* | NotDec parser limitation on imported globals |
| **E** | Table & Signature Filtering | 12, 13 | **100% (2/2)** | **100% (2/2)** | WAVM, MetaDCE, and Twiggy over-approximate |
| **F** | **Data-Flow Index Challenges** | **14–23** | **100% (10/10)** | **100% (10/10)** | **ALL 4 PRIOR TOOLS FAILED (0/10 precision)** |
| **G** | Complex C++ OOP Vtables | 24 | **100% (1/1)** | Sound Over-Approx | Zero false dismissals across 20 ground-truth edges |
| **Total** | **All Lifted Microbenchmarks** | **22** | **86.4% (19/22)** | **90.9% (20/22)** | **18 / 22 (81.8%) Both Sound & Perfectly Precise** |
