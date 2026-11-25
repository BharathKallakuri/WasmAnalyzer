# Stage 3 Tier 1 CWE Detection: Observations, Results & Usage Guide

## 1. Evaluation Observations & Results

### 1.1 Overall Test Execution (Inside `notdec-build`)
All builds and tests were executed inside the Ubuntu `notdec-build` distrobox container against LLVM 14.0.0:
- **Build (`ninja -C build`)**: **53 / 53** targets compiled with `-Wall -Wextra -Wpedantic` and zero warnings.
- **CTest (`ctest --test-dir build --output-on-failure`)**: **19 / 19** test suites passed in `14.95 s` (including `test-juliet` across all 105 Juliet fixtures).

---

### 1.2 Performance on NIST Juliet Fixtures (105 Binaries, 273 Flows)
Evaluated via `tests/juliet_eval/eval_juliet.py` across all **105** compiled (`wasi-sdk` + `wasm_stubs.c`) and NotDec-lifted (`--tr-level=2`) fixtures in `tests/fixtures/juliet/` (**15 CWEs** × **7 Flow Variants** `01, 02, 12, 17, 41, 42, 44`):

- **CWEs Evaluated**: `CWE-134`, `CWE-369`, `CWE-121`, `CWE-78`, `CWE-23`, `CWE-36`, `CWE-124`, `CWE-126`, `CWE-127`, `CWE-190`, `CWE-191`, `CWE-194`, `CWE-195`, `CWE-197`, `CWE-606`.

| Metric | Result | Notes |
| :--- | :---: | :--- |
| **True Positives (TP)** | `105 / 105` | `100.00%` Recall (`FN = 0`) |
| **True Negatives (TN)** | `168 / 168` | `100.00%` Specificity (`FP = 0`; 9 CWEs have 2 `good` paths, 6 have 1 `good` path) |
| **Precision (PPV)** | **`100.00%`** | Zero false alarms on `goodG2B` / `goodB2G` |
| **F1-Score** | **`100.00%`** | Harmonic mean of precision and recall |
| **Variant 44 (Naive B2 vs. RHS B4)** | `15 FP` → `0 FP` | `50.0%` → **`100.0%`** precision (`15` FPs eliminated by Stage 2 RHS) |

Full per-testcase report: `docs/juliet_benchmarking.md` and `build/juliet_results.json`.

---

### 1.3 Coverage in Synthetic LLVM IR Unit Tests (`test-taintdomain`, `test-taintflow`, `test-taintchecker`)
In addition to the 105 real Juliet binaries, synthetic LLVM IR unit tests cover edge cases such as `fdiv`, `strcpy`/`memcpy` length taint, `read`/`recv`/`fscanf` argument-index propagation, and isolated guard conditions:

| CWE / Feature | Unit Test Coverage (`test-taintchecker` / `test-taintflow`) | Sanitizer / Guard Verified |
| :--- | :--- | :--- |
| **CWE-78** (Command Injection) | `recv` → `system(buf)` flagged; `system("ls")` cleared | Constant string literal |
| **CWE-23 / CWE-36** (Path Traversal) | `recv` → `fopen(buf, "r")` flagged; `fopen("safe.txt", "r")` cleared | Constant string literal (plus dominating `strstr`/`strchr` check) |
| **CWE-121** (`strcpy` / `memcpy`) | `getenv` → `strcpy(dst, env)` and `rand` → `memcpy(..., len)` flagged | Dominator upper-bound guard on `len` |
| **CWE-124** (Buffer Underwrite) | `store` via GEP with only `idx < 10` (missing `>= 0`) flagged; `idx >= 0 && idx < 10` cleared | Dominating non-negative check (`sge 0` / `sgt -1`) |
| **CWE-126** (Buffer Over-read) | `load` via GEP with unguarded tainted `idx` flagged; `idx >= 0 && idx < 10` cleared | Dominating upper-bound guard |
| **CWE-127** (Buffer Under-read) | `load` via GEP with only `idx < 10` (missing `>= 0`) flagged; `idx >= 0 && idx < 10` cleared | Dominating non-negative check |
| **CWE-190** (Integer Overflow) | `rand` → `add` unguarded flagged; guarded `val < INT32_MAX` cleared | Dominating upper-bound / `ne INT_MAX` check |
| **CWE-191** (Integer Underflow) | `rand` → `sub` unguarded flagged; guarded `val > INT32_MIN` cleared | Dominating lower-bound / `ne INT_MIN` check |
| **CWE-194** (Sign Extension) | `rand` → `sext` → `malloc` unguarded flagged; guarded `val >= 0 && val < 100` cleared | Dominating non-negative check (including pre-cast operand) |
| **CWE-195** (Signed-to-Unsigned) | `rand` → `memcpy` with only `val < 100` flagged; `val >= 0 && val < 100` cleared | Dominating non-negative check |
| **CWE-197** (Numeric Truncation) | `sext(rand)` → `trunc i64 to i16` unguarded flagged; guarded `val < 100` cleared | Dominating upper-bound check (including pre-cast operand) |
| **CWE-369** (`fdiv` variant) | `rand` → `sitofp` → `fdiv 100.0, val` flagged | Dominating `FCmpInst` / `ICmpInst` non-zero guard |
| **CWE-606** (Loop Condition) | `for (i = 0; i < idx; i++)` with unguarded `idx` flagged; pre-loop `idx < 10` cleared | Pre-loop dominating upper-bound guard (`LoopInfo` + `DominatorTree`) |
| **Multi-arg source seeding** | `read(0, buf, 32)` taints `buf` (register + stack slot) and does **not** taint `fd` (`0`) | Exact arg-index mapping via `getTaintSourceOutputArgs` |

---

### 1.4 Key Technical Observations During Implementation & Testing
1. **Pointer Arithmetic Filtering (`isPointerArithmetic`)**:
   NotDec lowers stack/array indexing to `shl` + `add %stack_end, %offset` + `inttoptr`. Filtering `BinaryOperator` instructions that feed `IntToPtrInst`/`GEP` or trace back to `AllocaInst`/`PtrToIntInst` prevents `CWE-190`/`CWE-191` from falsely firing on CWE-121 array address arithmetic.
2. **Libc Stub Exclusion (`isLibcStubFunction`)**:
   Because Juliet benchmarks link `tests/fixtures/juliet_stubs/wasm_stubs.c` with `-nostdlib`, helper functions like `atoi` and `strcpy` have IR bodies in the module. Skipping known libc stub bodies prevents internal arithmetic/loads inside `atoi` or `strcpy` from being flagged as application vulnerabilities.
3. **Stack-Slot Reloads vs. Tainted-Index Loads (`CWE-126` / `CWE-127`)**:
   Loading a tainted integer from a local stack slot (`load i32, i32* (%stack_addr - 4)`) uses an *untainted* pointer register. `extractTaintedIndex` only flags `LoadInst` when the pointer or its index operand itself is tainted, avoiding false positives on ordinary local variable reads.
4. **Pre-Cast Sanitizer Guards (`CWE-194` / `CWE-195` / `CWE-197`)**:
   C code commonly checks `if (raw >= 0 && raw < 100)` before extending `raw` via `sext` and passing the extended value to `malloc` or `trunc`. Checking dominating bounds on both the cast result and `CastInst::getOperand(0)` eliminates false alarms on properly guarded casts.
5. **Loop-Invariant Bound Inspection (`CWE-606`)**:
   Using `llvm::LoopInfo` with `L->isLoopInvariant(Op)` and `ExcludeLoop = L` ensures `checkCWE606` flags only tainted loop *bounds* (not induction variables) and ignores the loop exit comparison itself when looking for a dominating pre-loop guard.

---

## 2. How to Build, Run & Get Output

All commands below assume you are inside the `notdec-build` Ubuntu distrobox container at `/home/bharath-kallakuri/NotDecAnalysis/Project`.

### 2.1 Enter Container & Build
```bash
distrobox enter notdec-build
cd /home/bharath-kallakuri/NotDecAnalysis/Project

# Configure (only needed if build/ does not exist)
cmake -B build -G Ninja -DCMAKE_CXX_COMPILER=clang++-14 -DCMAKE_C_COMPILER=clang-14

# Incremental build
ninja -C build
```

### 2.2 Run Tests
```bash
# Run all 19 CTest suites (unit tests + ToughCall + Juliet)
ctest --test-dir build --output-on-failure

# Run Stage 3 unit tests individually for detailed output
./build/test-taintdomain
./build/test-taintflow
./build/test-taintsolver
./build/test-taintchecker

# Run the full 6-stage regression script (build, CTest, soundness, opt-14 -verify, ToughCall, Juliet)
./tests/run_tests.sh
```

---

### 2.3 Run the Analyzer CLI (`icall-resolve`) on an LLVM IR File

#### Standard Refined Analysis (Stage 2 RHS Call Graph + Stage 3 Taint)
```bash
./build/icall-resolve tests/fixtures/juliet/cwe121_44.ll --rhs --taint
```
This prints:
1. Module, table, and call-site resolution statistics (Stages 1 & 2).
2. `=== Security Vulnerability Findings ===`: every finding with `[CWE-ID]`, enclosing function, description, source type, and instruction-by-instruction taint trace (`[0] ... [N]`).
3. `Stage 3 Interprocedural Taint Analysis` summary inside the comparison table (including counts per CWE and `False Positives Pruned by RHS`).

#### Comparative Naive vs. Refined Call Graph
```bash
./build/icall-resolve tests/fixtures/juliet/cwe134_44.ll --rhs --taint --taint-naive
```
Note: passing `--taint-naive` runs Stage 3 over Baseline 2 (unpruned signature-filtered call graph) instead of Baseline 4. Passing `--rhs --taint` without `--taint-naive` runs Stage 3 on Baseline 4 **and** automatically compares against Baseline 2 to compute `False Positives Pruned by RHS`.

#### Export Structured JSON Outputs
```bash
# Export vulnerability findings JSON (CWE, description, function, source, file, line, trace_length)
./build/icall-resolve tests/fixtures/juliet/cwe121_44.ll --rhs --taint --taint-json=findings.json

# Export Stage 1/2/3 comparison report JSON (includes taint_analysis counts)
./build/icall-resolve tests/fixtures/juliet/cwe121_44.ll --rhs --taint --report-json=report.json
```

Example `findings.json` format:
```json
{
  "total_findings": 1,
  "findings": [
    {
      "cwe": "CWE-121",
      "description": "Stack Buffer Overflow: tainted array index offset used in store without dominating upper-bound guard",
      "function": "badSink",
      "source": "Stdin",
      "file": "unknown",
      "line": -1,
      "trace_length": 7
    }
  ]
}
```

---

### 2.4 Run the Juliet Benchmark Evaluator
```bash
python3 tests/juliet_eval/eval_juliet.py \
    --bin=build/icall-resolve \
    --fixtures=tests/fixtures/juliet \
    --json=build/juliet_results.json \
    --markdown=docs/juliet_benchmarking.md
```
Outputs:
- Terminal summary of TP / FP / FN / TN, Recall, Precision, Specificity, F1-Score, and the Variant 44 Naive vs. Refined comparison.
- Machine-readable results in `build/juliet_results.json`.
- Markdown report in `docs/juliet_benchmarking.md`.

---

### 2.5 Compiling & Analyzing New Juliet C Testcases (for Any Tier 1 CWE)
To test a real `.c` testcase from the NIST Juliet Test Suite:

1. **Compile C → WebAssembly** (linked against `tests/fixtures/juliet_stubs/wasm_stubs.c` instead of `wasi-libc`):
   ```bash
   /opt/wasi-sdk/bin/clang -nostdlib -O0 -g -DINCLUDEMAIN \
       -I../Julite-Test-Suites-C/testcasesupport \
       -Wl,--no-entry -Wl,--export-all -Wl,--growable-table \
       tests/fixtures/juliet_stubs/wasm_stubs.c \
       <path/to/CWE_testcase.c> \
       -o /tmp/case.wasm
   ```
   *(If the testcase uses an unstubbed libc function, add a minimal stub to `tests/fixtures/juliet_stubs/wasm_stubs.c`.)*

2. **Lift Wasm → LLVM IR with NotDec**:
   ```bash
   ../NotDec/build/bin/notdec /tmp/case.wasm -o /tmp/case_tr2.ll --tr-level=2
   ```

3. **Run Stage 2 + Stage 3 Analysis**:
   ```bash
   ./build/icall-resolve /tmp/case_tr2.ll --rhs --taint --taint-json=/tmp/case_findings.json
   ```

4. *(Optional)* To integrate the new CWE into the automated benchmark suite:
   - Add the `.c` compile loop to `tests/juliet_eval/compile_juliet.sh` (emitting `tests/fixtures/juliet/<prefix>_<variant>.ll`).
   - Add `"<prefix>": "CWE-<ID>"` to `CWE_MAP` in `tests/juliet_eval/eval_juliet.py`.
