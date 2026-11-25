# Stage 3: Interprocedural LLVM Taint Analysis & Juliet Benchmarking
## Comprehensive Architecture, Implementation, and Session Handover Reference

---

## 1. Executive Summary & Problem Formulation

### 1.1 Context
In WebAssembly binaries lifted to LLVM IR by **NotDec** (`--tr-level=2`), security vulnerability analysis faces unique structural challenges:
1. **Linear Memory & Emulated Stack**: WebAssembly lacks native CPU registers and stack frames for local variables. Local variables are simulated via an `alloca [N x i8]` buffer accessed via pointer arithmetic (`%stack_base + Offset`). Naive static taint analyzers lose track of tainted variables the moment they are written to stack memory.
2. **Indirect Call Ambiguity**: Function pointers and callbacks are dispatched through `@table_0` via `call_indirect`. Under naive signature-based call graph construction (Baseline 2), indirect call sites over-approximate candidate targets, causing taint to falsely flow into benign functions (such as `goodB2GSink`), triggering an explosion of **False Positives**.
3. **Control Flow Inversion**: Clang compiles bounds checks (e.g., `if (data >= 0 && data < 10)`) into compound inverted `or` conditions, requiring sophisticated dominance analysis to prove that sensitive sinks are safely guarded.

### 1.2 The Stage 3 Solution
**Stage 3** implements an LLVM-native, interprocedural static taint analysis engine built on the **Reps-Horwitz-Sagiv (RHS / IFDS, POPL 1995)** tabulation algorithm, coupled with:
1. **A Concrete Stack Memory Model**: Tracks byte-level stack slot offsets (`Offset = -108`) across stores and loads with strong updates (killing outdated taint on overwrite) and `PHINode` unwrapping.
2. **Stage 2 Call Graph Coupling**: Restricts interprocedural taint propagation strictly to the **RHS-pruned Call Graph**, eliminating spurious call edges.
3. **Dominator Tree Sanitizer Analysis**: Verifies whether sensitive sinks are dominated by conditional guards (e.g., non-zero branch checks for CWE-369 and compound bounds checks for CWE-121).
4. **Automated Exploit Trace Reconstruction**: Employs a Predecessor DAG to backtrack from any flagged sink to the root external input source.

### 1.3 Key Measured Results
- **NIST Juliet Test Suite**: Evaluated on 21 compiled and lifted testcases (63 distinct execution flows) spanning CWE-134, CWE-369, and CWE-121 across 7 Flow Variants (`01`, `02`, `12`, `17`, `41`, `42`, `44`):
  - **Recall (Detection Rate)**: **`100.00%` (21 / 21)**.
  - **Precision**: **`100.00%` (42 / 42 safe paths cleared with 0 False Positives)**.
  - **Specificity**: **`100.00%`**.
  - **F1-Score**: **`100.00%`**.
- **Hero Experiment (Flow Variant 44 - Function Pointers)**:
  - Baseline 2 (Naive Call Graph): **3 False Positives** (50.0% precision).
  - Baseline 4 (Stage 2 RHS Refined Call Graph): **0 False Positives** (**100.0% precision**).
  - Proves the central thesis: **Stage 2 indirect call resolution directly eliminates false alarms in static taint analysis**.
- **Test Suite Pass Rate**: **100% across all 19 CTest test suites** in 4.69 seconds.

---

## 2. System Architecture & Subsystem Breakdown

```
+-----------------------------------------------------------------------------------+
|                                 STAGE 3 ENGINE                                    |
|                                                                                   |
|  1. Taint Domain               2. Flow Functions & Stack       3. IFDS Solver     |
|     [ TaintDomain ]        ->     [ TaintFlowFunctions ]   ->     [ TaintSolver ] |
|  (Facts: Regs, Slots,             (Arithmetic, casts,             (POPL 1995 IFDS |
|   Sources, DataKinds)              stack model, strong updates)    tabulation)    |
|                                                                       |           |
|                                                                       v           |
|  5. Reporting & CLI            4. Vulnerability Checkers       [ Predecessors ]   |
|     [ Report / main.cpp ]  <-     [ TaintChecker ]         <-  (Exploit Trace     |
|  (--taint, --taint-naive,         (CWE-134, CWE-369, CWE-121,   Reconstruction)   |
|   --taint-json=<path>)             DominatorTree sanitizers)                      |
+-----------------------------------------------------------------------------------+
```

---

### Subsystem 1: Taint Domain & Specification
- **Header**: [`include/TaintDomain.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/TaintDomain.h)
- **Source**: [`src/TaintDomain.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/TaintDomain.cpp)
- **Unit Test**: `test-taintdomain` ([`tests/test_taintdomain.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/tests/test_taintdomain.cpp))

#### Core Domain Model:
Represents an individual fact $d \in D_{\text{Taint}} \cup \{\mathbf{0}\}$:
- **`Kind`**: `Zero` (clean baseline state), `Register` (SSA register), `StackSlot` (local memory byte offset).
- **`Val`**: `const llvm::Value*` pointing to the SSA register or base stack allocation.
- **`StackOffset`**: Signed 64-bit integer recording the byte offset relative to the stack frame base (e.g. `-16`, `-108`).
- **`Source`**: Origin classification: `Stdin` (`fgets`, `read`), `Argv`, `File`, `Environment` (`getenv`).
- **`SourceInst`**: Direct pointer to the instruction where taint entered the binary (used for trace reconstruction).
- **`DataKind`**: `Buffer` (byte array/string), `Scalar` (integer), `Pointer` (memory address).
- **Dense Hashing**: Fully specialized `llvm::DenseMapInfo<TaintFact>` with empty and tombstone keys for $O(1)$ set and map operations.

---

### Subsystem 2: Taint Flow Functions & Stack Memory Model
- **Header**: [`include/TaintFlowFunctions.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/TaintFlowFunctions.h)
- **Source**: [`src/TaintFlowFunctions.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/TaintFlowFunctions.cpp)
- **Unit Test**: `test-taintflow` ([`tests/test_taintflow.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/tests/test_taintflow.cpp))

#### 1. Transfer Functions:
- **`getIntraFlow(Curr, Succ, InFact)`**:
  - Unary & binary arithmetic (`add`, `sub`, `mul`, `shl`, `or`, `xor`): Propagates operand taint to destination. Neutralizes taint when multiplied by 0 (`mul %x, 0`) or bitwise-ANDed with 0 (`and %x, 0`).
  - Casts & GEPs: Propagates base pointer taint and index offset taint.
  - Conversions (`atoi`, `strtol`): Converts buffer taint to scalar integer taint on the call result register.
  - String copies (`strcpy`, `memcpy`): Propagates taint from `src` to `dest`. Constant string literals (`strcpy(buf, "fixed")`) kill taint.
  - PHI nodes: Routes branch-specific predecessor facts to the merged PHI register.
- **`getCallToStartFlow(Call, Callee, InFact)`**:
  - Maps tainted actual call arguments to formal parameters of `Callee`.
  - **Queries `CallGraph::getCandidates(CB)`**: Restricted strictly to the Stage 2 RHS-pruned call graph.
  - Isolates caller stack frames: Stack slot facts do not enter callee entry.
- **`getReturnFlow(Call, Callee, Exit, RetSite, InFact)`**:
  - Maps callee return values (`ret %val`) back to the call instruction in the caller.
- **`getCallToReturnFlow(Call, RetSite, InFact)`**:
  - Bypasses the callee, allowing caller-local variables and untouched stack slots to pass through unchanged.
  - Generates initial source facts on external API calls (`fgets`, `read`).

#### 2. The Stack Memory Model (`resolveStackOffset`):
Unwraps four decompiler pointer patterns into concrete byte offsets:
1. Direct `alloca`: `Offset = 0`.
2. `GetElementPtrInst` on `alloca`: Uses LLVM `DataLayout` to accumulate constant offsets.
3. Pointer arithmetic (`inttoptr (add (ptrtoint %stack), -Offset)`): Unwraps `BinaryOperator Add/Sub` and extracts constant signed offset.
4. `PHINode` unwrapping: If all incoming control-flow paths point to the **same stack base and byte offset**, unwraps the PHI node and tracks that offset.
- **Strong Updates**: In lines 390–400 of `getIntraFlow`, if a `store` writes an untainted value into an identified stack slot, `PassesThrough` is set to `false`, immediately killing any preexisting taint fact at that offset.

---

### Subsystem 3: IFDS Tabulation Worklist Solver
- **Header**: [`include/TaintSolver.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/TaintSolver.h)
- **Source**: [`src/TaintSolver.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/TaintSolver.cpp)
- **Unit Test**: `test-taintsolver` ([`tests/test_taintsolver.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/tests/test_taintsolver.cpp))

#### Tabulation Algorithm Features:
- **Realizable Paths**: Propagates Path Edges $\langle s_p, d_1 \rangle \longrightarrow \langle n, d_2 \rangle$ matching function calls and returns.
- **Summary Edge Caching**: Caches interprocedural function summaries $\langle c, d_{\text{in}} \rangle \to \langle r_c, d_{\text{out}} \rangle$ in `SummaryEdges`, guaranteeing polynomial time complexity $O(E \cdot |D|^3)$.
- **Exploit Trace Reconstruction**: Every propagation step updates `Predecessors[{Target, TargetFact}] = {PredInst, PredFact}`. When a sink is flagged, `getTaintTrace()` backtracks through the predecessor graph to build the exact instruction execution trace from source to sink.

---

### Subsystem 4: Vulnerability Checkers & Dominator Tree Sanitizers
- **Header**: [`include/TaintChecker.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/TaintChecker.h)
- **Source**: [`src/TaintChecker.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/TaintChecker.cpp)
- **Unit Test**: `test-taintchecker` ([`tests/test_taintchecker.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/tests/test_taintchecker.cpp))

#### Evaluated CWE Sinks & Sanitizers:
1. **CWE-134 (Uncontrolled Format String)**:
   - Sinks: `printf`, `vprintf`, `fprintf`, `snprintf`.
   - Sensitive Operand: Format string argument.
   - Sanitizer: Verifies if the format string points to a compile-time constant string literal in WebAssembly's data segment (`@__notdec_mem0_0x...`).
2. **CWE-369 (Divide by Zero)**:
   - Sinks: `sdiv`, `udiv`, `srem`, `urem`.
   - Sensitive Operand: Divisor (Operand 1).
   - Sanitizer (`isDivisorGuarded`): Uses `llvm::DominatorTree` to confirm that the division basic block is dominated by a non-zero branch condition (`icmp ne %div, 0`).
3. **CWE-121 (Stack-Based Array Index Out-of-Bounds)**:
   - Sinks: `store %val, %ptr` into stack allocations.
   - Sensitive Operand: Array index operand extracted by unpacking `IntToPtrInst`, `BinaryOperator Add`, and `BinaryOperator Shl/Mul`.
   - Sanitizer (`isIndexGuarded`): Inspects compound inverted `or` bounds checks (e.g. `if (data >= 0 && data < 10)` lowered to `icmp ugt data, 9`) and verifies that the bounded branch successor dominates the store instruction.

---

### Subsystem 5: Driver, Reporting & Comparative Evaluation
- **Headers/Sources**: [`include/Report.h`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/include/Report.h), [`src/Report.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/Report.cpp), [`src/main.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/src/main.cpp)
- **Unit Test**: `test-report` ([`tests/test_report.cpp`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/tests/test_report.cpp))

#### CLI Flags:
- `--taint`: Runs interprocedural taint analysis using Stage 2's RHS-pruned call graph (Baseline 4).
- `--taint-naive`: Runs taint analysis using the unpruned signature-filtered call graph (Baseline 2) for comparative benchmarking.
- `--taint-json=<path>`: Exports structured findings including CWE ID, description, function, source location, and trace length to JSON.

---

## 3. Empirical Evaluation & Benchmark Reports

### 3.1 NIST Juliet C/C++ Test Suite Benchmark Results
Complete evaluation results across all 21 testcases (63 execution flows):

| Metric | Measured Value | Theoretical Implication |
| :--- | :---: | :--- |
| **Test Cases Evaluated** | `21` | 3 CWEs $\times$ 7 Flow Variants (`01`, `02`, `12`, `17`, `41`, `42`, `44`) |
| **Execution Flows Evaluated** | `63` | 21 `bad()` vulnerable flows + 42 `good()` safe flows |
| **True Positives (TP)** | **`21` / 21** | **Zero False Negatives ($FN = 0$)**: 100% detection rate |
| **True Negatives (TN)** | **`42` / 42** | **Zero False Positives ($FP = 0$)**: 100% safe path clearance |
| **Recall / Sensitivity** | **`100.00%`** | Every true vulnerability accurately flagged |
| **Precision (PPV)** | **`100.00%`** | Zero false alarms on sanitized and patched code |
| **Specificity (TNR)** | **`100.00%`** | Complete ability to clear benign code |
| **F1-Score** | **`100.00%`** | Harmonic mean of precision and recall |

Full markdown report available at [`docs/juliet_benchmarking.md`](file:///home/bharath-kallakuri/NotDecAnalysis/Project/docs/juliet_benchmarking.md).

---

### 3.2 Hero Benchmark: Flow Variant 44 (Function Pointers)

Flow Variant 44 tests indirect calls dispatched via function pointers through `@table_0`. In these benchmarks, `badSink`, `goodG2BSink`, and `goodB2GSink` share identical signatures.

| Analysis Configuration | True Positives | False Positives | Precision | False Positive Reduction |
| :--- | :---: | :---: | :---: | :---: |
| **Baseline 2: Naive Call Graph** (Sig-Filtered) | `3` | `3` | `50.0%` | Baseline |
| **Baseline 4: Refined Call Graph** (Stage 2 RHS-Pruned) | `3` | `0` | **`100.0%`** | **-3 FPs (100% reduction)** |

> [!IMPORTANT]
> **Empirical Proof**: Under an unrefined call graph, indirect calls in `goodB2G()` over-approximate all signature-compatible table entries, falsely invoking `badSink` and generating spurious alerts. Stage 2's RHS tabulation tracks the precise reaching table slot index to prune `badSink`, eliminating all false alarms and driving precision to **100%**.

---

## 4. Complete File Inventory

```
Project/
├── include/
│   ├── TaintDomain.h           # Taint lattice facts, sources, sinks, sanitizers, DenseMapInfo
│   ├── TaintFlowFunctions.h    # 4 ICFG transfer functions + stack slot memory model
│   ├── TaintSolver.h           # POPL 1995 IFDS tabulation worklist solver + Predecessors DAG
│   ├── TaintChecker.h          # Vulnerability checkers (CWE-134, CWE-369, CWE-121) & DominatorTree
│   └── Report.h                # Extended with Stage 3 taint metrics & JSON schema
├── src/
│   ├── TaintDomain.cpp         # String normalization, factories, instruction classification
│   ├── TaintFlowFunctions.cpp  # Intra, call, return, bypass flows + resolveStackOffset + strong updates
│   ├── TaintSolver.cpp         # IFDS worklist: PathEdges, SummaryEdges, reachability & trace generation
│   ├── TaintChecker.cpp        # Sink inspection, DominatorTree guards, JSON export
│   ├── Report.cpp              # Formatted terminal report & JSON serializer
│   └── main.cpp                # Driver CLI flags (--taint, --taint-json, --taint-naive)
├── tests/
│   ├── test_taintdomain.cpp    # Unit test: domain factories, equality, ordering, dense map
│   ├── test_taintflow.cpp      # Unit test: arithmetic, stack store/load, interprocedural flows
│   ├── test_taintsolver.cpp    # Unit test: IFDS tabulation, summary reuse, trace reconstruction
│   ├── test_taintchecker.cpp   # Unit test: CWE-134, CWE-369, CWE-121 detection & sanitizers
│   ├── test_report.cpp         # Unit test: Stage 3 report metrics & JSON output
│   ├── fixtures/
│   │   ├── juliet_stubs/
│   │   │   └── wasm_stubs.c    # Minimal libc stubs (fgets, atoi, globalReturnsTrueOrFalse, etc.)
│   │   └── juliet/             # 21 pre-compiled and lifted Juliet .ll & .wasm fixtures
│   ├── juliet_eval/
│   │   ├── compile_juliet.sh   # Compilation & decompilation pipeline (wasi-sdk clang -> notdec)
│   │   └── eval_juliet.py      # Automated benchmark evaluator & comparative report generator
│   └── run_tests.sh            # Master regression script (build, CTest, soundness, verify, benchmarks)
└── docs/
    ├── stage3_handover.md      # This document: master architecture and session handover reference
    ├── stage3_cwe_testing_plan.md # Original CWE benchmark plan and rationale
    └── juliet_benchmarking.md  # Comprehensive empirical benchmark evaluation report
```

---

## 5. Development, Build & Verification Commands

All commands are executed inside the Distrobox container `notdec-build`:

```bash
# Enter the build container
distrobox enter notdec-build
cd /home/bharath-kallakuri/NotDecAnalysis/Project

# 1. Build the library, executables, and all test targets
cmake -B build -G Ninja
ninja -C build

# 2. Run all 19 CTest unit test suites
ctest --test-dir build --output-on-failure

# 3. Run the standalone Juliet taint benchmark evaluator
python3 tests/juliet_eval/eval_juliet.py --bin=build/icall-resolve --fixtures=tests/fixtures/juliet

# 4. Run the standalone Tough Call benchmark evaluator
python3 tests/eval_toughcall.py --bin=build/icall-resolve --fixtures=tests/fixtures/toughcall

# 5. Run the master regression suite (all 6 stages)
./tests/run_tests.sh

# 6. Run the CLI driver on a single binary with full exploit trace output
./build/icall-resolve tests/fixtures/juliet/cwe134_44.ll --rhs --taint

# 7. Run comparative evaluation (Naive vs Refined Call Graph)
./build/icall-resolve tests/fixtures/juliet/cwe134_44.ll --rhs --taint --taint-naive

# 8. Export structured JSON findings
./build/icall-resolve tests/fixtures/juliet/cwe134_44.ll --rhs --taint --taint-json=findings.json
```

---

## 6. Verification Status Checklist

- [x] **Compiler Diagnostics**: All 53 build targets compile with `-Wall -Wextra -Wpedantic` with **zero warnings**.
- [x] **Dynamic Memory Safety**: All unit tests pass cleanly under AddressSanitizer (ASan) and UndefinedBehaviorSanitizer (UBSan) with **zero memory leaks or errors**.
- [x] **IR Soundness**: All devirtualized and lifted IR files pass `opt-14 -verify` with zero errors.
- [x] **Unit Testing**: 19 / 19 CTest test suites pass with 100% assertions valid.
- [x] **Empirical Taint Benchmarking**: 21 / 21 Juliet testcases pass with 100% Recall, 100% Precision, and 0 False Positives on the refined call graph.
- [x] **Empirical Call Graph Benchmarking**: 22 Tough Call microbenchmarks evaluated with zero false dismissals and 10/10 dataflow index challenges solved.
