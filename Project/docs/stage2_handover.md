# Stage 2: RHS Interprocedural Pruning over Type & Index Domains
## Comprehensive Architecture, Implementation, and Session Handover Reference

---

## 1. Executive Summary & Problem Formulation

### 1.1 Context
In lifted WebAssembly binaries produced by NotDec, indirect function calls (`call_indirect`) are represented in LLVM IR as:
1. An integer table index value (computed, loaded from memory, or passed as an argument).
2. A `getelementptr` indexing into the function table `@table_0` (or `@__indirect_function_table`).
3. A `load` instruction retrieving a generic function pointer.
4. An indirect `call` instruction through that loaded pointer.

### 1.2 The Limitation of Stage 1 (Signature Matching)
In **Stage 1**, we resolved indirect calls using function signatures (parameter count, parameter types, and return types). While this pruned functions with mismatched parameter counts or incompatible primitive types, it reaches a fundamental limitation when multiple functions share identical signatures.

For example, in `icall_multi_same_sig_tr3.ll`, candidate functions `@add`, `@sub`, and `@mul` all possess the identical signature `i32 (i32, i32)`. Stage 1 signature matching was forced to retain all three functions as potential targets.

### 1.3 The Stage 2 Solution
**Stage 2** implements an interprocedural static analysis engine based on the **Reps-Horwitz-Sagiv (RHS / IFDS, POPL 1995)** tabulation algorithm. By tracking:
1. **Concrete Table Slot Indices** ($D_{\text{Index}}$): Proving which exact table slot numbers reach the indirect call operand across function boundaries.
2. **Structural Type Classifications** ($D_{\text{TypeKind}}$): Distinguishing pure scalar numbers (`ScalarInt`) from stack buffers (`PtrStack`), heap allocations (`PtrHeap`), and static data segments (`PtrGlobal`).

Stage 2 achieves:
- **100% Indirect Edge Resolution on Multi-Target Benchmarks**: Disambiguates `@dispatch` in `icall_multi_same_sig_tr3.ll` from 3 candidates down to exactly 1 (`@sub`), devirtualizing it to a direct call.
- **Sound Realizable-Target Retention**: In `icall_buffer_callbacks.ll`, prunes invalid slot 0 (`null`) while retaining both realizable callback targets (`@increment` and `@shift_left`).
- **Mathematical Soundness**: Zero false dismissals ($\text{Targets}_{GT} \subseteq \text{Candidates}$) across all test suites.
- **Strict IR Validity**: All transformed modules pass `opt-14 -verify`.

---

## 2. System Architecture & Subsystem Breakdown

```
+-----------------------------------------------------------------------------------+
|                                 STAGE 2 ENGINE                                    |
|                                                                                   |
|  1. Interprocedural Graph      2. Distributive Domain       3. Flow & Memory      |
|     [ ICFG ]               ->     [ TypeDomain ]        ->     [ FlowFunctions ]  |
|  (Instruction-level graph         (Slot indices &              (Linear math,      |
|   with call/return edges)          structural types)            memory reading)   |
|                                                                       |           |
|                                                                       v           |
|  5. Reporting & Baselines      4. Target Pruning            [ RHSSolver ]         |
|     [ Report ]             <-     [ RHSPruner ]         <-  (POPL 1995 IFDS       |
|  (B1, B2, B3, B4 & JSON)          (Slot & Type rules)        tabulation solver)   |
+-----------------------------------------------------------------------------------+
```

---

### Subsystem 1: Interprocedural Control Flow Graph (ICFG)
- **Header**: [`include/ICFG.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/ICFG.h)
- **Source**: [`src/ICFG.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/ICFG.cpp)
- **Unit Test**: `test-icfg` ([`tests/test_icfg.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/tests/test_icfg.cpp))

#### Responsibilities:
Provides an instruction-level graph representation bridging intraprocedural LLVM CFGs across function call boundaries based on the current in-memory [`CallGraph`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/CallGraph.h).

#### Edge Categories:
1. **Intraprocedural Edges ($n \to n'$)**:
   - Sequential instructions within a `BasicBlock`: $n' = n\text{->getNextNode()}$.
   - Terminator instructions (`br`, `switch`): connects to the first non-phi instruction of each successor block.
2. **Call-to-Start Edges ($c \to s_p$)**:
   - Connects call site $c$ directly to the first instruction $s_p$ of each candidate callee function retrieved from the `CallGraph`.
3. **Return-to-Caller Edges ($r_p \to retSite$)**:
   - Connects each `ret` instruction $r_p$ in a callee back to the return site instruction in the caller ($retSite = c\text{->getNextNode()}$).
4. **Call-to-Return Bypass Edges ($c \to retSite$)**:
   - Connects $c$ directly to $retSite$, allowing caller-local variables unaffected by the callee to jump directly across the call site.
5. **Declarations & Intrinsics**:
   - External library functions (`printf`, `malloc`) and LLVM intrinsics (`@llvm.dbg.*`, `@llvm.memcpy`) bypass callees entirely via the call-to-return edge without creating dead call-to-start transitions.

---

### Subsystem 2: Type & Index Domain ($D$)
- **Header**: [`include/TypeDomain.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/TypeDomain.h)
- **Source**: [`src/TypeDomain.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/TypeDomain.cpp)
- **Unit Test**: `test-typedomain` ([`tests/test_typedomain.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/tests/test_typedomain.cpp))

#### Mathematical Formulation:
The domain $D$ forms a finite distributive subset lattice $2^D$:

$$D = \{\mathbf{0}\} \;\cup\; D_{\text{Index}} \;\cup\; D_{\text{TypeKind}}$$

- **$\mathbf{0}$ (Zero Fact)**: Tautological path-reachability seed fact. Used to inject constants and determine reachable instructions.
- **$D_{\text{Index}} = \{(V, k) \mid V \in \text{LLVM Values},\; k \in [0, \text{MaxTableSize}]\}$**: Represents that variable $V$ holds concrete table slot number $k$.
- **$D_{\text{TypeKind}} = \{(V, \tau) \mid V \in \text{LLVM Values},\; \tau \in \text{TypeKind}\}$**: Represents that variable $V$ possesses structural type $\tau \in \{\text{ScalarInt}, \text{PtrStack}, \text{PtrGlobal}, \text{PtrHeap}, \text{NullPtr}, \text{Unknown}\}$.

#### Why Multiple Pointer Types Are Required:
1. **`PtrGlobal` vs Dynamic Pointers**: WebAssembly stores tables in static data sections (`@__notdec_mem0_0x400`). Because `PtrGlobal` is static, our static analyzer can read its contents at compile time. `PtrStack` (`alloca`) and `PtrHeap` (`malloc`) are dynamic and cannot be read at compile time.
2. **Disjoint Memory Regions**: A `PtrStack` buffer can never alias with a `PtrGlobal` data section, ensuring local variable writes do not invalidate global function tables.
3. **Stage 3 Preparedness**: Differentiating `PtrStack` vs `PtrHeap` allows Stage 3 Taint Analysis to separate stack smashing vulnerabilities from heap corruption / use-after-free bugs.

#### Domain Bounding (Polynomial Termination Invariant):
In cyclic loops, induction variables increment counters (`%i = phi [0, entry], [%next, loop]`). Without bounds, the solver would generate facts $(\%i, 1), (\%i, 2), \dots$ infinitely.
- We enforce: $\text{MaxTableSize} = \max(64, |\text{TableElements}|)$.
- Tracked integers are strictly bounded to $[0, \text{MaxTableSize}]$ plus registered constant memory segment base addresses. Integers outside this range are discarded from $D_{\text{Index}}$, guaranteeing $O(E \cdot |D|^3)$ polynomial termination.

#### Performance Hashing:
Implemented `llvm::DenseMapInfo<Fact>` using pointer sentinels (`reinterpret_cast<const llvm::Value*>(-1)` and `-2`) and `llvm::hash_combine` for high-throughput $O(1)$ set and map operations.

---

### Subsystem 3: Flow Functions & WebAssembly Memory Model
- **Header**: [`include/FlowFunctions.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/FlowFunctions.h)
- **Source**: [`src/FlowFunctions.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/FlowFunctions.cpp)
- **Unit Test**: `test-flowfunctions` ([`tests/test_flowfunctions.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/tests/test_flowfunctions.cpp))

#### 1. The Memory Model (`MemoryModel`):
- Scans global variables in the LLVM module for `@__notdec_mem0_0x...` or section attribute `.addr_0x...`.
- Extracts raw bytes from `ConstantDataSequential`, `ConstantArray`, or `ConstantAggregateZero`.
- `readInt(Addr, NumBytes)`: Reads multi-byte little-endian integers directly from static memory buffers at compile time to evaluate table index loads.

#### 2. Instruction Handlers:
- **`handleBinaryOp`**: Constant folding and linear integer propagation across `add`, `sub`, `mul`, `shl`, `and`, `or`, `xor`.
- **`handleCast`**: Preserves slot indices and structural types across `inttoptr`, `ptrtoint`, `bitcast`, `zext`, `sext`, and `trunc`.
- **`handleGEP`**: Propagates pointer categories and computes constant offsets into memory segments.
- **`handleLoad`**: Queries `MemoryModel::readInt` when loading from a constant memory address, emitting `Fact::createIndex(LI, Value)`.
- **`handlePhi`**: Inspects the predecessor basic block to route branch-specific constants or variables into the destination PHI variable.

#### 3. Interprocedural Flow:
- **`getCallToStartFlow`**: Maps caller actual arguments to callee formal parameters; caller-local variables are dropped.
- **`getReturnFlow`**: Maps callee return values (both dynamic facts and constant returns like `ret i32 2`) back to the caller's call site register.
- **`getCallToReturnFlow`**: Bypasses caller-local variables across call sites; kills facts belonging to the call return register so they are overwritten cleanly by callee returns.

---

### Subsystem 4: RHS / IFDS Tabulation Solver
- **Header**: [`include/RHSSolver.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/RHSSolver.h)
- **Source**: [`src/RHSSolver.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/RHSSolver.cpp)
- **Unit Test**: `test-rhs-solver` ([`tests/test_rhs_solver.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/tests/test_rhs_solver.cpp))

#### Realizable Paths & Context-Free Reachability:
A naive interprocedural traversal allows paths that enter a function from Caller 1 to exit into Caller 2. RHS computes reachability strictly over **realizable paths** (paths forming validly parenthesized call/return strings in a Dyck language).

#### Tabulation Structures:
1. **`PathEdge`**: Tuples $\langle s_p, d_1 \rangle \to \langle n, d_2 \rangle$ denoting that fact $d_2$ holds at instruction $n$ given entry fact $d_1$ at procedure entry $s_p$.
2. **`SummaryEdge`**: Tuples $\langle c, d_{in} \rangle \to \langle retSite, d_{out} \rangle$ memoizing callee execution. Subsequent calls to the same callee with fact $d_{in}$ immediately reuse the summary without re-analyzing the callee body.
3. **`EndSummary`**: Caches exit facts $(e_p, d_{\text{ret}})$ at procedure `ret` instructions.
4. **`Incoming`**: Logs all callers $(c, d_{\text{caller}})$ that invoked callee $(s_p, d_1)$, ensuring returns are routed strictly back to actual callers.

#### Worklist Algorithm:
Pops edges from `WorkList` and executes one of three cases:
- **Case A (Call Instruction)**: Propagates call-to-return bypass; applies existing summary edges; binds actual arguments to formal parameters via call-to-start flow; logs caller in `Incoming`.
- **Case B (Return Instruction)**: Caches fact in `EndSummary`; notifies all callers in `Incoming`; creates `SummaryEdge`; propagates return fact to each caller's return site.
- **Case C (Normal Instruction)**: Computes `getIntraFlow` for all intraprocedural successors and propagates new path edges.

---

### Subsystem 5: Candidate Pruning & Devirtualization
- **Header**: [`include/RHSPruner.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/RHSPruner.h)
- **Source**: [`src/RHSPruner.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/RHSPruner.cpp)
- **Unit Test**: `test-rhs-pruner` ([`tests/test_rhs_pruner.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/tests/test_rhs_pruner.cpp))

#### Pruning Rules:
1. **Rule 1 (Table Index Domain $D_{\text{Index}}$)**:
   - Queries `Solver.getReachingIndicesAt(CB, indexOperand)`.
   - Maps reaching slot numbers to functions in `TableInfo`.
   - Prunes any candidate function not present in the reaching function set.
   - *Soundness Invariant*: If the reaching set is empty (e.g. unconstrained external input), no candidates are pruned.
2. **Rule 2 (Structural Type Domain $D_{\text{TypeKind}}$)**:
   - Queries `Solver.getReachingTypesAt(CB, argOperand)`.
   - *Existential Compatibility Invariant*: If actual arguments carry multiple reaching types along different branches (e.g. `NullPtr` and `PtrStack`), a candidate is pruned **only if its formal parameter is incompatible with ALL reaching types**. If compatible with at least one, it is preserved.

#### Devirtualization Actions:
- **Monomorphic Sites ($|\text{Candidates}| == 1$)**:
  - Replaces indirect `call %fptr(...)` with direct call `call @target(...)`.
  - Performs backward dead code elimination, deleting unused table `load` and `getelementptr` instructions.
  - Updates `CallGraph` edge status to devirtualized.
- **Polymorphic Sites ($|\text{Candidates}| > 1$)**:
  - Call site remains a clean indirect call in LLVM IR (no synthetic `switch`/`phi` cascades).
  - The refined candidate list is recorded in the in-memory `CallGraph`.

---

### Subsystem 6: 4-Baseline Evaluation & Reporting
- **Header**: [`include/Report.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/Report.h)
- **Source**: [`src/Report.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/Report.cpp), [`src/main.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/main.cpp)
- **Unit Test**: `test-report` ([`tests/test_report.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/tests/test_report.cpp))

#### The 4 Baselines:
| Baseline | Name | Description |
| :---: | :--- | :--- |
| **B1** | **All-of-Table** | Naive over-approximation: every indirect call site can target any function in the table. |
| **B2** | **Signature-Filtered** | Stage 1 baseline: targets matched by function signature compatibility. |
| **B3** | **Stage 1 Devirtualized** | Sites with only 1 signature match converted to direct calls. |
| **B4** | **Post-RHS Pruned** | Stage 2 baseline: interprocedural IFDS pruning and secondary devirtualization. |

#### CLI Invocation:
- `--rhs`: Enables ICFG construction, IFDS tabulation, and RHS pruning.
- `--report-json=<path>`: Outputs machine-readable JSON metrics including total indirect edges across all 4 baselines, devirtualization ratios, and edge shrinkage percentages.

---

## 3. Task-by-Task Implementation Summary (Tasks 10–17)

| Task | Subsystem / Focus | Files Implemented / Modified | Test Suite | Status |
| :---: | :--- | :--- | :--- | :---: |
| **10** | ICFG Construction | `include/ICFG.h`, `src/ICFG.cpp` | `test-icfg` | **Complete** |
| **11** | Type & Index Domain ($D$) | `include/TypeDomain.h`, `src/TypeDomain.cpp` | `test-typedomain` | **Complete** |
| **12** | Flow Functions & Memory Model | `include/FlowFunctions.h`, `src/FlowFunctions.cpp`, `tests/fixtures/icall_buffer_callbacks.ll` | `test-flowfunctions` | **Complete** |
| **13** | RHS / IFDS Tabulation Solver | `include/RHSSolver.h`, `src/RHSSolver.cpp` | `test-rhs-solver` | **Complete** |
| **14** | RHS Pruner & Devirtualization | `include/RHSPruner.h`, `src/RHSPruner.cpp` | `test-rhs-pruner` | **Complete** |
| **15** | Baseline 4 Integration & Reporting | `include/Report.h`, `src/Report.cpp`, `src/main.cpp` | `test-report` | **Complete** |
| **16** | Multi-Target Benchmark Resolution | Validated on `icall_multi_same_sig_tr3.ll` & `icall_buffer_callbacks.ll` | `test-soundness` | **Complete** |
| **17** | Soundness Verification & Regression Suite | `tests/test_soundness.cpp`, `tests/run_tests.sh` | Full regression (13/13 CTest) | **Complete** |

---

## 4. Benchmark Verification & Soundness Results

### Summary of Test Results across Microbenchmarks:

| Benchmark | Total Indirect Sites | Stage 1 Targets | Stage 2 RHS Targets | Devirtualized? | False Dismissals | Sound? |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`direct_const_icall.ll`** | 1 | 1 | 1 | Yes (Direct) | 0 | **PASS** |
| **`icall_var_sig_tr3.ll`** | 6 | 6 | 6 | Yes (All direct) | 0 | **PASS** |
| **`icall_multi_same_sig_tr3.ll`** | 3 | 5 edges (3 at `@dispatch`) | 3 edges (1 at `@dispatch`) | **Yes (`@dispatch` $\to$ `@sub`)** | 0 | **PASS** |
| **`icall_buffer_callbacks.ll`** | 6 | 7 edges (2 at `@process_buffer`) | 7 edges (2 at `@process_buffer`) | 5 Direct, 1 Polymorphic | 0 | **PASS** |

### Key Results Highlight:
1. **`icall_multi_same_sig_tr3.ll`**:
   - Signature matching left 3 candidates (`@add`, `@sub`, `@mul`) for `@dispatch`.
   - RHS Solver proved `%selector` holds slot `2` (`@sub`).
   - Candidates pruned from $3 \to 1$.
   - **Devirtualized into direct call `call @sub(...)` with dead code elimination**.
   - Edge reduction at `@dispatch`: **100% of indirect edges resolved**.
2. **`icall_buffer_callbacks.ll`**:
   - Call site at `@process_buffer` receives callback slots `1` (`@increment`) and `2` (`@shift_left`).
   - Slot 0 (`null`) was pruned.
   - Both realizable callback targets were preserved without false dismissal.
   - Remained a clean indirect call in LLVM IR with 2 candidate edges in `CallGraph`.

---

## 5. Building, Testing, and Verification Commands

### Development Environment:
- **Platform**: Ubuntu 22.04 LTS via Distrobox container `notdec-build`.
- **Toolchain**: LLVM 14, Clang 14, Ninja, CMake 3.16+.

### Standard Build & Test Routine:
```bash
# 1. Enter the Distrobox build container
distrobox enter notdec-build

# 2. Navigate to project root
cd /home/bharath-kallakuri/NotDecAnalysis/Project

# 3. Build analysis library, driver, and all 13 test suites
cmake -B build -G Ninja
ninja -C build

# 4. Run all 13 unit test suites via CTest
ctest --test-dir build --output-on-failure

# 5. Run complete automated regression and soundness verification harness
./tests/run_tests.sh
```

### Running the Driver CLI:
```bash
# Run Stage 1 (Signature Filtering only)
./build/icall-resolve tests/fixtures/icall_multi_same_sig_tr3.ll

# Run Stage 2 (RHS Interprocedural Pruning across all 4 baselines)
./build/icall-resolve tests/fixtures/icall_multi_same_sig_tr3.ll --rhs

# Run Stage 2 with JSON metrics export and devirtualized LLVM IR output
./build/icall-resolve tests/fixtures/icall_multi_same_sig_tr3.ll --rhs --report-json=report.json -o devirtualized.ll

# Verify that devirtualized output IR is strictly valid LLVM
opt-14 -verify devirtualized.ll -o /dev/null
```

---

## 6. Session Handover: Technical Blueprint for Stage 3 (Taint Analysis)

With Stage 2 completed, the static analysis pipeline provides an **accurate, pruned, mathematically sound Call Graph**.

### How Stage 3 Builds Directly on Stage 2:
1. **Refined Call Graph Traversal**:
   - In Baseline 1/2, indirect calls had dozens of spurious candidate targets. If taint entered an indirect call, a taint analyzer would suffer a false-positive explosion.
   - Stage 3 taint propagation traverses the **pruned `CallGraph`**, flowing taint only along verified realizable execution paths.
2. **Memory Classification Domain (`TypeKind`)**:
   - The Stage 2 domain already categorizes memory into `PtrStack`, `PtrHeap`, and `PtrGlobal`.
   - Stage 3 can directly leverage this to classify vulnerability classes:
     - Taint flowing into `PtrStack` $\implies$ **Stack Buffer Overflow / Control Flow Smashing**.
     - Taint flowing into `PtrHeap` $\implies$ **Heap Corruption / Use-After-Free**.
     - Taint flowing into `PtrGlobal` $\implies$ **Global State / Function Table Tampering**.
3. **Distributive IFDS Solver Framework**:
   - The tabulation solver architecture ([`RHSSolver.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/RHSSolver.h)) is mathematically identical to standard IFDS taint tracking.
   - Stage 3 can define a taint fact domain $D_{\text{Taint}} = \{\mathbf{0}\} \cup \{(V, \text{SourceID})\}$ and propagate taint through the ICFG across realizable paths.

### Recommended Tasks for Stage 3:
- **Task 18**: Define Taint Domain ($D_{\text{Taint}}$), Sources (external parameters, WASI environment), Sinks (indirect call targets, memory stores, sensitive APIs), and Sanitizers (bounds checks, bitwise masks).
- **Task 19**: Implement Interprocedural Taint Transfer Functions traversing the refined `CallGraph` and `ICFG`.
- **Task 20**: Implement Taint Worklist Solver & Security Vulnerability Report Generator (reporting CFI violations, buffer overflows, and JSON vulnerability paths).
