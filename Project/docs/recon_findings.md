# Stage 0: Recon Findings Note

## 1. Overview & Purpose
Stage 0 confirms the exact LLVM IR representations produced by NotDec for WebAssembly `call_indirect` instructions before writing `CallSiteFinder`, `TableInfo`, `WasmSig`, and analysis passes.

Test fixtures generated in `Project/tests/fixtures/`:
- `icall_const.c` / `icall_const.wasm` / `icall_const_tr1.ll` / `icall_const_tr3.ll`
- `icall_var_sig.c` / `icall_var_sig.wasm` / `icall_var_sig_tr1.ll` / `icall_var_sig_tr3.ll`
- `icall_multi_same_sig.c` / `icall_multi_same_sig.wasm` / `icall_multi_same_sig_tr1.ll` / `icall_multi_same_sig_tr3.ll`
- `direct_const_icall.wat` / `direct_const_icall.wasm` / `direct_const_icall.ll`

---

## 2. Table Representation (`@table_0`)

In NotDec (`notdec-wasm2llvm/parser.cpp:525-625`):
- Tables are emitted as global variables named `@table_<index>` (usually `@table_0`).
- **Array Type**: Always typed as an array of generic function pointers: `[N x void ()*]`.
- **Linkage**: Emitted with `ExternalLinkage` and `isConstant = false` (`@table_0 = global [N x void ()*] [...]`).
- **Initializer**: A `ConstantArray` where:
  - Empty or null slots are `void ()* null` (`ConstantPointerNull`).
  - Active slots are bitcasts: `void ()* bitcast (<FuncType>* @func to void ()*)`.
- **Slot 0**: In C/Wasm binaries, slot 0 is virtually always `null` to ensure null pointer dereferences trap.

### Implication for `TableInfo`:
1. `TableInfo` must search for global variables matching `table_*`.
2. Extract the `ConstantArray` initializer.
3. For each element:
   - If `ConstantPointerNull`: record slot as `nullptr`.
   - If `ConstantExpr` bitcast: extract operand 0 to obtain the underlying `llvm::Function*`.
4. Mutability: Because NotDec always sets `isConstant = false`, we check if any instruction in the module writes to `@table_0` (`store` to GEP of `@table_0`) or if Wasm table instructions (`table.set`, `table.grow`, `table.copy`) exist. If not, the table content is statically fixed.

---

## 3. Call-Site Instruction Patterns

We observed two distinct IR forms depending on how the index is computed:

### Pattern A: Variable Index (or register-loaded index)
```llvm
%0 = getelementptr [N x void ()*], [N x void ()*]* @table_0, i32 0, i32 %idx
%cast = bitcast void ()** %0 to <FuncType>**
%callind_funcptr = load <FuncType>*, <FuncType>** %cast, align 4
%ret = call <FuncType> %callind_funcptr(<args>...)
```

### Pattern B: Constant Index (directly in Wasm)
When the index is a constant in Wasm (e.g. `call_indirect (i32.const 1)`), NotDec folds the GEP and bitcast into a `ConstantExpr` inside the `load`:
```llvm
%callind_funcptr = load <FuncType>*, <FuncType>** bitcast (void ()** getelementptr inbounds ([N x void ()*], [N x void ()*]* @table_0, i32 0, i32 1) to <FuncType>**), align 4
%ret = call <FuncType> %callind_funcptr(<args>...)
```

### Implication for `CallSiteFinder`:
`CallSiteFinder` cannot assume the GEP is an `Instruction`!
It must trace the `load` pointer operand:
1. Strip pointer casts (`stripPointerCasts()`) or inspect `BitCastInst` / `ConstantExpr::BitCast`.
2. Check if the pointer is:
   - A `GetElementPtrInst`: extract index operand `getOperand(2)`.
   - A `ConstantExpr` with opcode `Instruction::GetElementPtr`: extract operand 2.
3. Verify that the base pointer is `@table_0`.
4. If operand 2 is a `ConstantInt`, record it as a constant index.

---

## 4. Call Type Preservation & NotDec Type Recovery

1. **Metadata**: NotDec does **not** attach LLVM metadata (like `!wasm.type`) to indirect call instructions.
2. **Instruction Signature**: NotDec explicitly converts the Wasm signature from the binary into LLVM's `FunctionType` during lifting (`notdec-wasm2llvm/parser-instruction.cpp:1888-1900`). The `bitcast`, `load`, and `call` instructions are all typed with this exact function type.
3. **Type Recovery Logs**:
   During `--tr-level=3` (full type recovery), NotDec prints:
   `Warn: ConstraintsGenerator: indirect call not supported yet`
   NotDec's constraint-based type recovery currently leaves indirect call sites unanalyzed. However, functions in the table *do* undergo type recovery. This means a function definition might have its parameter type recovered to a pointer (e.g. `i8*`), while the indirect call site still has type `i32`.
4. **Validation of `WasmSig`**:
   This confirms that comparing raw `llvm::FunctionType*` would fail whenever type recovery refines an `i32` into a pointer. Normalizing both sides to Wasm kinds (`I32`, `I64`, `F32`, `F64`) via `WasmSig` is mandatory for soundness.

---

## 5. Constant Index Folding Behavior

Because NotDec emits `@table_0` with `isConstant = false`, standard LLVM optimization passes like `opt -sccp -instcombine` will **not** automatically fold:
```llvm
load ... getelementptr (@table_0, 0, 1)
```
into direct calls! LLVM treats `@table_0` as a potentially mutable global.

### Implication for Devirtualization:
This highlights the importance of our Stage 1 `SigAnalysis` pass:
- When the GEP index is a `ConstantInt`, our pass directly looks up slot `idx` in `TableInfo`.
- If the function signature matches, we classify it as `ResolvedConstIndex` and devirtualize it directly to `call @target(...)`.
- This succeeds where standard LLVM passes fail!

---

## 6. Summary of Fixtures Saved in `Project/tests/fixtures/`

| Fixture | Scenario | Table Slots | Call Sites | Expected Stage 1 Outcome |
|---------|----------|-------------|------------|--------------------------|
| `direct_const_icall.ll` | Constant index 1 in WAT | 2 slots: `func_0`, `func_1` | 1 call site | `ResolvedConstIndex` $\to$ `func_1` (Devirtualized) |
| `icall_const_tr3.ll` | Constant index via memory load | 3 slots: `null`, `f1`, `f2` | 1 call site | `ResolvedSingle` / `ResolvedMulti` depending on VSA |
| `icall_var_sig_tr3.ll` | Struct ops with 3 distinct signatures | 4 slots: `null`, `fn_nullary`, `fn_unary`, `fn_binary` | 3 call sites | All 3 `ResolvedSingle` $\to$ 100% Devirtualized |
| `icall_multi_same_sig_tr3.ll` | 3 functions sharing `i32(i32,i32)` | 4 slots: `null`, `add`, `sub`, `mul` | 1 call site | `ResolvedMulti` $\to$ candidate set `{add, sub, mul}` |
