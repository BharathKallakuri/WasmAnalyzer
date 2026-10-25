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

### Stage 2: RHS Interprocedural Pruning (In Progress)
- **Task 10 (ICFG Construction - Completed)**: Implemented fine-grained instruction-level Interprocedural Control Flow Graph (`ICFG.h` / `ICFG.cpp`) connecting intraprocedural CFG flow and interprocedural call-to-start / return transitions querying the live `CallGraph`. Fully verified with unit test suite `test-icfg`.
- **Task 11 (Type & Index Domain Definition - Completed)**: Implemented finite distributive domain $D = D_{\text{Index}} \cup D_{\text{TypeKind}}$ (`TypeDomain.h` / `TypeDomain.cpp`) supporting tautological zero fact $\mathbf{0}$, reaching slot extraction, type compatibility checking, and hashing for both `std::unordered_set` and `llvm::DenseSet`. Fully verified with unit test suite `test-typedomain`.
- **Task 12 (Flow Functions & Transfer Logic - Completed)**: Implemented distributive flow functions (`FlowFunctions.h` / `FlowFunctions.cpp`) supporting intraprocedural linear arithmetic, pointer/int casts, PHI node routing, interprocedural argument binding, return flow, call-to-return bypass, and constant-memory folding from global data sections (`@__notdec_mem0_0x400`). Fully verified with unit test suite `test-flowfunctions` (11/11 CTest passing).

---

## Next Steps
- **Stage 2 Next Task**: Task 13 - Core RHS / IFDS Worklist Solver (`RHSSolver.h` / `RHSSolver.cpp`).
- **Stage 3**: Run LLVM taint analysis using the refined call graph.
