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

---

## Next Steps
- **Stage 2**: Use the RHS (Reps-Horwitz-Sagiv) algorithm to prune multi-target indirect call candidates based on reaching type facts and data flow.
- **Stage 3**: Run LLVM taint analysis using the refined call graph.
