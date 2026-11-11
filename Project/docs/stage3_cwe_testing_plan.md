# Stage 3: CWE Testing & Juliet Benchmarking Plan
## Interprocedural Taint Analysis on Refined WebAssembly Call Graphs

---

## 1. Executive Summary & Objective

The objective of Stage 3 is to evaluate our **LLVM-native Interprocedural Taint Analysis** on WebAssembly bytecode lifted by NotDec (`--tr-level=2`), utilizing the refined in-memory `CallGraph` and `ICFG` developed in Stages 1 and 2.

To evaluate this rigorously and objectively, we benchmark against a curated subset of the **NIST Juliet Test Suite v1.3 for C/C++**.

### Key Thesis to Prove Empirically
In WebAssembly binaries, function pointer invocations compile to indirect calls (`call_indirect` via `@table_0`). 
- **Under an Unrefined/Naive Call Graph (Baseline 2: Signature Filtering)**: Indirect calls over-approximate candidate targets, connecting tainted sources to incompatible sinks and triggering **False Positives** in safe functions (`goodB2G()`).
- **Under Stage 2's RHS-Pruned Call Graph (Baseline 4)**: Realizable reaching table slot indices disambiguate indirect calls, eliminating false edges. Taint analysis achieves **Zero False Positives (100% Precision)** on function pointer benchmarks (Juliet Flow Variant 44).

---

## 2. Selected CWE Portfolio

We focus on three cohesive, complementary Common Weakness Enumerations (CWEs) that span string/buffer, numeric/scalar, and memory offset taint domains:

| CWE | Name | Taint Category | Source | Sink | Sanitizer |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **CWE-134** | Uncontrolled Format String | String / Buffer | `fgets(stdin)` | `printf(data)` | Constant format string literal (`"%s\n"`) |
| **CWE-369** | Divide by Zero | Scalar / Arithmetic | `fgets(stdin)` $\to$ `atoi` | `%res = sdiv 100, %data` | Non-zero branch guard (`icmp ne %data, 0`) |
| **CWE-121** | Stack Buffer Overflow (via CWE-129) | Linear Memory Offset | `fgets(stdin)` $\to$ `atoi` | `store 1, (%stack_end + (data << 2))` | Upper-bound branch guard (`icmp sgt %data, 9`) |

### Detailed CWE Profiles & Verified Lifted IR

#### 1. CWE-134 (Uncontrolled Format String)
- **Directory**: `Julite-Test-Suites-C/testcases/CWE134_Uncontrolled_Format_String/s01/`
- **Pattern**: `CWE134_Uncontrolled_Format_String__char_console_printf_<variant>.c`
- **Vulnerable IR (`bad()`)**:
  ```llvm
  %new_1153 = load i32, i32* %.pre-phi, align 4      ; Tainted string buffer
  %new_1160 = call i32 @printf(i32 %new_1153, i32 0) ; Format argument is tainted!
  ```
- **Sanitized IR (`goodB2G()`)**:
  ```llvm
  %new_1453 = call i32 @printf(i32 1173, i32 %stack_end) ; Arg 1173 is constant "%s\n" in @__notdec_mem0
  ```
- **Checker Logic**: Flag if operand 0 of `@printf` carries reaching taint and is not a constant string address.

#### 2. CWE-369 (Divide by Zero)
- **Directory**: `Julite-Test-Suites-C/testcases/CWE369_Divide_by_Zero/s01/`
- **Pattern**: `CWE369_Divide_by_Zero__int_fgets_divide_<variant>.c`
- **Vulnerable IR (`badSink`)**:
  ```llvm
  %new_367 = sdiv i32 100, %_arg_0    ; Divisor %_arg_0 is tainted with NO guard
  call void @printIntLine(i32 %new_367)
  ```
- **Sanitized IR (`goodB2GSink`)**:
  ```llvm
  %new_795 = icmp eq i32 %_arg_0, 0   ; Checked against zero
  br i1 %new_795, label %blk_exit2, label %brif_next
  brif_next:
  %new_802 = sdiv i32 100, %_arg_0    ; Only reached when divisor != 0
  call void @printIntLine(i32 %new_802)
  ```
- **Checker Logic**: Flag if operand 1 of `sdiv`/`udiv` carries reaching taint without a dominating non-zero branch condition.

#### 3. CWE-121 (Stack-Based Array Index Out-of-Bounds Store via CWE-129)
- **Directory**: `Julite-Test-Suites-C/testcases/CWE121_Stack_Based_Buffer_Overflow/s01/`
- **Pattern**: `CWE121_Stack_Based_Buffer_Overflow__CWE129_fgets_<variant>.c`
- **Vulnerable IR (`badSink`)**:
  ```llvm
  %brif_val.not = icmp sgt i32 %new_424, -1   ; Checks ONLY lower bound (data >= 0)
  br i1 %brif_val.not, label %brif_next, label %blk_exit7
  brif_next:
  %new_435 = shl i32 %new_424, 2
  %new_442 = add i32 %stack_end, %new_435
  %new_446 = inttoptr i32 %new_442 to i32*
  store i32 1, i32* %new_446, align 4        ; FLAW: Unchecked upper bound writes past array
  ```
- **Sanitized IR (`goodB2GSink`)**:
  ```llvm
  %brif_val.not = icmp sle i32 %new_1128, -1  ; Checks data < 0
  %new_1142 = icmp sgt i32 %new_1128, 9       ; Checks data > 9 (UPPER BOUND CHECK!)
  %or.cond = or i1 %brif_val.not, %new_1142
  br i1 %or.cond, label %blk_exit7, label %brif_next10
  brif_next10:
  store i32 1, i32* %new_1164, align 4        ; SAFE: Upper bound strictly guarded
  ```
- **Checker Logic**: Flag if a `store` instruction writes to an address offset computed from a tainted index without a dominating upper-bound branch condition.

---

## 3. Flow Variant Taxonomy & Test Progression

For each of the 3 CWEs, we evaluate across 7 representative flow variants:

| Variant | Flow Complexity | Control Flow Construct | What It Verifies |
| :---: | :--- | :--- | :--- |
| **`01`** | **Baseline** | Intraprocedural straight-line | Basic source-to-sink dataflow propagation |
| **`02`** | **Constant Branch** | `if (1)` / `if (0)` | Constant branch resolution & unreachable block elimination |
| **`12`** | **Dynamic Branch** | `if (globalReturnsTrueOrFalse())` | Taint merging across multi-path branch joins |
| **`17`** | **Loop** | `for (i = 0; i < 1; i++)` | Taint preservation across loop headers and back-edges |
| **`41`** | **Interprocedural (Callee Sink)** | `helperSink(data)` | Call-to-start formal parameter binding |
| **`42`** | **Interprocedural (Caller Source)**| `data = helperSource()` | Return-to-caller result binding |
| **`44`** | **Function Pointer (Indirect Call)**| `void (*fp)(...) = sink; fp(...)` | **Hero Benchmark**: Devirtualization & CallGraph refinement impact |

**Suite Total**: 3 CWEs $\times$ 7 Variants = **21 Test Suites** (evaluating **63 distinct functions**: 21 `bad`, 21 `goodG2B`, 21 `goodB2G`).

---

## 4. WebAssembly Compilation & Stub Harness (`wasm_stubs.c`)

### The Challenge
Compiling Juliet tests with the full `wasi-libc` pulls in complex floating-point formatting (`vfprintf`) and dynamic heap management (`dlmalloc`). When NotDec runs full type recovery on these massive libraries, it either triggers assertion crashes or generates 20,000+ line IR files that take minutes to analyze.

### The Solution: Lightweight WebAssembly Stubbing
We provide `tests/fixtures/juliet_stubs/wasm_stubs.c` implementing minimal prototypes:

```c
#include <stddef.h>

typedef void* FILE;
extern FILE *stdin;
FILE *stdin = (FILE*)1;

int printf(const char *format, ...) { return 0; }
char *fgets(char *s, int size, FILE *stream) { return s; }
size_t strlen(const char *s) { size_t n = 0; while (s && s[n]) n++; return n; }
char *strcpy(char *dest, const char *src) { char *d = dest; while ((*d++ = *src++)); return dest; }
void *memset(void *s, int c, size_t n) { unsigned char *p = s; while(n--) *p++ = (unsigned char)c; return s; }
int atoi(const char *s) { return 0; }
void printLine(const char *line) {}
void printIntLine(int i) {}
long time(long *t) { return 0; }
void srand(unsigned int seed) {}
```

### Build & Lift Command
```bash
# 1. Compile to Wasm (< 0.2s)
/opt/wasi-sdk/bin/clang -DINCLUDEMAIN \
    -I../Julite-Test-Suites-C/testcasesupport \
    tests/fixtures/juliet_stubs/wasm_stubs.c \
    <juliet_testcase.c> \
    -nostdlib -Wl,--no-entry -Wl,--export-all -O0 \
    -o <testcase.wasm>

# 2. Lift to clean LLVM IR (< 0.8s)
/home/bharath-kallakuri/NotDecAnalysis/NotDec/build/bin/notdec \
    --tr-level=2 <testcase.wasm> -o <testcase_tr2.ll>
```

**Result**: Generates clean, compact LLVM IR (~300–400 instructions) preserving all `@table_0` indirect calls and dataflow paths.

---

## 5. Evaluation Ground Truth & Metrics

### Ground Truth Classification
Every Juliet testcase provides strict ground-truth labeling:
- **`bad()` / `badSink()`**: Tainted source reaches unsanitized sink.  
  $\implies$ **Expected: ALARM**.  
  - Flagged = **True Positive (TP)**
  - Missed = **False Negative (FN)**
- **`goodG2B()`**: Clean constant source reaches bad sink.  
  $\implies$ **Expected: SILENCE**.  
  - Silent = **True Negative (TN)**
  - Flagged = **False Positive (FP)**
- **`goodB2G()` / `goodB2GSink()`**: Tainted source reaches properly sanitized sink.  
  $\implies$ **Expected: SILENCE**.  
  - Silent = **True Negative (TN)**
  - Flagged = **False Positive (FP)**

### Performance Metrics
$$\text{Recall} = \frac{TP}{TP + FN}, \quad \text{Precision} = \frac{TP}{TP + FP}, \quad F_1 = \frac{2 \cdot \text{Precision} \cdot \text{Recall}}{\text{Precision} + \text{Recall}}$$

### The Comparative Experiment: Proving Stage 2's Value
We execute the benchmark under two distinct modes:

1. **Mode A: Unrefined Call Graph (`--taint-naive`)**:
   - Taint propagates across indirect calls using **Baseline 2 (Signature-Filtered)**.
   - At Variant 44 call sites, `funcPtr` is considered capable of calling *both* `goodB2GSink` and `badSink`.
   - **Expected Outcome**: Taint flows into `badSink` during `goodB2G()`, producing **False Positives** and reducing Precision.

2. **Mode B: Refined Call Graph (`--rhs --taint`)**:
   - Taint propagates across indirect calls using **Baseline 4 (RHS-Pruned & Devirtualized)**.
   - At Variant 44 call sites, RHS proves that `funcPtr` strictly targets `goodB2GSink`.
   - **Expected Outcome**: Zero false flows into `badSink`. **0 False Positives, 100% Precision**.

---

## 6. Directory Structure & Automated Pipeline

```
Project/
├── docs/
│   └── stage3_cwe_testing_plan.md      <-- This document
├── tests/
│   ├── fixtures/
│   │   ├── juliet_stubs/
│   │   │   └── wasm_stubs.c             <-- Minimal Wasm libc stubs
│   │   └── juliet/                      <-- Lifted .ll testcase fixtures (offline CTest)
│   ├── juliet_eval/
│   │   ├── compile_juliet.sh            <-- Batch compiler from C -> Wasm -> LLVM IR
│   │   └── eval_juliet.py               <-- Automated benchmark runner & metrics generator
│   └── test_taint*.cpp                  <-- Unit test suites for Stage 3 components
```

---

## 7. Execution Commands

All commands execute inside Distrobox container `notdec-build`:

```bash
# 1. Enter container and workspace
distrobox enter notdec-build
cd /home/bharath-kallakuri/NotDecAnalysis/Project

# 2. Build analysis tool and unit test suites
cmake -B build -G Ninja
ninja -C build

# 3. Compile and lift all 21 curated Juliet testcases
./tests/juliet_eval/compile_juliet.sh

# 4. Run automated Juliet evaluation and generate Markdown report
python3 tests/juliet_eval/eval_juliet.py \
    --bin=build/icall-resolve \
    --fixtures=tests/fixtures/juliet \
    --markdown=docs/juliet_benchmarking.md \
    --json=build/juliet_results.json

# 5. Run comparative analysis (Naive vs RHS-Pruned)
python3 tests/juliet_eval/eval_juliet.py \
    --bin=build/icall-resolve \
    --fixtures=tests/fixtures/juliet \
    --compare-naive \
    --markdown=docs/juliet_comparative_benchmarking.md
```
