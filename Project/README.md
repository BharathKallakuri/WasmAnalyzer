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

---

## Documentation

- [`docs/recon_findings.md`](docs/recon_findings.md): Initial reconnaissance findings on NotDec's lifted WebAssembly IR patterns.
- [`docs/stage2_handover.md`](docs/stage2_handover.md): Detailed architectural specification, RHS formulation, and session handover reference for Stage 2.
- [`docs/toughcall_benchmarking.md`](docs/toughcall_benchmarking.md): Empirical benchmark evaluation against the ISSTA 2023 "That's a Tough Call" benchmark suite.

---

## Building and Testing

```bash
# Build the analysis tool and test suites
cmake -B build -G Ninja
ninja -C build

# Run all 14 CTest unit test suites (including Tough Call benchmark evaluation)
ctest --test-dir build --output-on-failure

# Run the full end-to-end regression and soundness suite across all fixtures
./tests/run_tests.sh

# Run the standalone Tough Call benchmark evaluator
python3 tests/eval_toughcall.py
```

### Running the Driver

```bash
# Run Stage 1 (Signature Filtering & Devirtualization)
./build/icall-resolve tests/fixtures/icall_multi_same_sig_tr3.ll

# Run Stage 2 (RHS Interprocedural Pruning across all 4 baselines)
./build/icall-resolve tests/fixtures/icall_multi_same_sig_tr3.ll --rhs --report-json=report.json -o devirtualized.ll
```

---

## Next Steps
- **Stage 3**: Run LLVM taint analysis using the refined call graph to trace sensitive data flows across devirtualized and pruned interprocedural paths.
