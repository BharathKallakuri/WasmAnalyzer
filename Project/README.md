# WebAssembly Static Analysis

---

## Progress So Far

### Stage 1: Indirect Call Resolution (Completed)
- **Table Parsing**: Reads the WebAssembly function table and checks that it is not modified at runtime.
- **Call Site Detection**: Scans the code to find direct calls and indirect calls that use the function table.
- **Signature Matching**: Normalizes types so that indirect calls can be matched to valid target functions based on their parameters and return types.
- **Call Graph Construction**: Builds a call graph that tracks all potential targets for each indirect call.
- **Devirtualization**: Converts indirect calls with only one possible target into regular direct calls, while cleaning up unused table-lookup code.
- **Verification**: Verified on test programs that no valid targets are missed and all generated IR is valid.

### Stage 2: RHS Interprocedural Pruning (Completed)
- **ICFG Construction**: Builds an instruction-level Interprocedural Control Flow Graph connecting intraprocedural CFG flow and interprocedural call-to-start, return-to-caller, and call-to-return bypass edges.
- **Type & Index Domain**: Defines a finite distributive lattice domain ($D = D_{\text{Index}} \cup D_{\text{TypeKind}}$) tracking table slot indices and structural types (scalars vs stack/global/heap pointers).
- **Transfer Functions & Memory Model**: Models intraprocedural arithmetic, pointer casts, phi node routing, argument/return bindings, and reads constant data segments from lifted globals (`@__notdec_mem0_0x400`).
- **RHS Tabulation Solver**: Implements the Reps-Horwitz-Sagiv (POPL 1995) IFDS algorithm over realizable paths, computing reachability using path edges and reusable summary edges in polynomial time.
- **Candidate Pruning & Devirtualization**: Prunes incompatible multi-target candidate edges from the call graph based on reaching table slots and argument types. Automatically devirtualizes newly monomorphic sites into direct calls with dead code elimination.
- **Evaluation & Reporting**: Evaluates call graph shrinkage across 4 baselines (All-of-Table, Signature-Filtered, Stage 1 Devirtualized, Stage 2 RHS-Pruned) with formatted text and JSON outputs via the `--rhs` CLI flag.
- **Verification**: Verified on test programs that no valid targets are missed (zero false dismissals across all microbenchmarks), all 13 CTest unit test suites pass, and all generated IR passes `opt-14 -verify`.
- **Documentation**: See [`docs/stage2_handover.md`](docs/stage2_handover.md) for the complete architectural specification and session handover reference.

### Stage 3: Interprocedural Taint Analysis & Juliet Benchmarking (Completed)
- **Taint Domain**: Defined finite distributive lattice $D_{\text{Taint}}$ tracking tainted variables, source origins (`stdin`, `fgets`), source instructions, and lifted stack frame slot byte offsets.
- **Distributive Transfer Functions**: Modeled intraprocedural arithmetic (`add`, `sub`, etc.), casts/bit manipulations, GEP/pointer offsets, string conversions (`atoi`), stack slot store/load aliases, and conditional sanitizer checks across basic blocks.
- **RHS IFDS Tabulation Solver**: Implemented Reps-Horwitz-Sagiv tabulation over realizable paths on the instruction-level ICFG with reusable summary edges, computing reaching taint sets and full instruction path traces in polynomial time.
- **Refined Call Graph Integration**: Interprocedural call-to-start transitions query the Stage 2 RHS-refined `CallGraph`, preventing taint from flowing into pruned spurious targets.
- **Vulnerability Checker**: Detects three critical vulnerability classes:
  - **CWE-134** (Uncontrolled Format String): Tainted format argument in `printf` without constant string literal sanitization.
  - **CWE-369** (Divide by Zero): Tainted divisor in integer division without dominating non-zero branch condition.
  - **CWE-121** (Stack-Based Array Out-of-Bounds): Tainted array index calculating memory offsets into stack allocations without dominating bounds check.
- **Juliet Benchmark Evaluation**: Evaluated against 21 compiled and lifted WebAssembly testcases (63 distinct flow paths) from the NIST Juliet C/C++ Test Suite across 7 flow variants (01, 02, 12, 17, 41, 42, 44):
  - **100% Detection Rate (Recall)**: 21 / 21 true vulnerabilities detected.
  - **100% Specificity / Precision**: 42 / 42 safe `good()` variants cleared with 0 False Positives under the refined call graph.
  - **Hero Benchmark (Flow Variant 44 - Function Pointers)**: Baseline 2 (Naive Call Graph) generates 3 False Positives due to indirect call over-approximation; Stage 2 RHS call graph refinement eliminates all 3 False Positives, improving precision from 50.0% to 100.0%.

---

## Documentation

- [`docs/recon_findings.md`](docs/recon_findings.md): Initial reconnaissance findings on NotDec's lifted WebAssembly IR patterns.
- [`docs/stage2_handover.md`](docs/stage2_handover.md): Detailed architectural specification, RHS formulation, and session handover reference for Stage 2.
- [`docs/stage3_cwe_testing_plan.md`](docs/stage3_cwe_testing_plan.md): Stage 3 CWE testing and Juliet benchmarking specification.
- [`docs/juliet_benchmarking.md`](docs/juliet_benchmarking.md): Comprehensive empirical benchmark report across 21 Juliet testcases and Hero experiment.
- [`docs/toughcall_benchmarking.md`](docs/toughcall_benchmarking.md): Empirical benchmark evaluation against the ISSTA 2023 "That's a Tough Call" benchmark suite.
- [`docs/toughcall_case_by_case.md`](docs/toughcall_case_by_case.md): Case-by-case technical analysis guide for all 24 Tough Call microbenchmarks.

---

## Building and Testing

```bash
# Build the analysis tool and test suites
cmake -B build -G Ninja
ninja -C build

# Run all 19 CTest unit test suites (including Tough Call and Juliet benchmark evaluations)
ctest --test-dir build --output-on-failure

# Run the full end-to-end regression and soundness suite across all fixtures
./tests/run_tests.sh

# Run the standalone Tough Call benchmark evaluator
python3 tests/eval_toughcall.py

# Run the standalone Juliet taint benchmark evaluator
python3 tests/juliet_eval/eval_juliet.py --bin=build/icall-resolve --fixtures=tests/fixtures/juliet
```

### Running the Driver

```bash
# Run Stage 1 (Signature Filtering & Devirtualization)
./build/icall-resolve tests/fixtures/icall_multi_same_sig_tr3.ll

# Run Stage 2 (RHS Interprocedural Pruning across all 4 baselines)
./build/icall-resolve tests/fixtures/icall_multi_same_sig_tr3.ll --rhs --report-json=report.json -o devirtualized.ll

# Run Stage 3 (Taint Analysis with Stage 2 RHS Refined Call Graph)
./build/icall-resolve tests/fixtures/juliet/cwe134_44.ll --taint --taint-json=taint_report.json

# Run Stage 3 Comparative Evaluation (Naive Call Graph vs Refined Call Graph)
./build/icall-resolve tests/fixtures/juliet/cwe134_44.ll --taint --taint-naive
```
