# NIST Juliet WebAssembly Taint Analysis Benchmark Report

## 1. Executive Summary

- **Benchmark Dataset**: Curated subset of NIST Juliet C/C++ Test Suite v1.3
- **Evaluated CWEs**: 15 CWEs (CWE-134, CWE-369, CWE-121, CWE-78, CWE-23, CWE-36, CWE-124, CWE-126, CWE-127, CWE-190, CWE-191, CWE-194, CWE-195, CWE-197, CWE-606)
- **Flow Variants**: `01` (Baseline), `02` (Constant Branch), `12` (Dynamic Branch), `17` (Loop), `41` (Callee Sink), `42` (Caller Source), `44` (Function Pointer)
- **Total Test Cases**: 105 binaries (273 execution flows: 105 vulnerable `bad()` + 168 safe `good()`)
- **Target Environment**: WebAssembly lifted to LLVM IR via NotDec (`--tr-level=2`)

## 2. How to Read These Results

Each Juliet binary contains both vulnerable and safe control-flow paths:
- **`bad()`** executes an unsanitized source-to-sink vulnerability. Detecting it counts as a **True Positive (TP)**; missing it is a **False Negative (FN)**.
- **`goodG2B()`** passes a safe constant input into the sink; **`goodB2G()`** (present in 9 of the 15 CWEs) passes tainted input through a sanitizer guard before the sink. Staying silent on each safe path counts as a **True Negative (TN)**; flagging one is a **False Positive (FP)**.
- **Recall** ($TP / (TP + FN)$) measures whether all real vulnerabilities are caught; **Precision** ($TP / (TP + FP)$) measures whether alarms are free of false positives.

## 3. Overall Performance Metrics

| Metric | Value | Description |
| :--- | :--- | :--- |
| **True Positives (TP)** | `105` / 105 | Flaws correctly identified in `bad()` functions |
| **True Negatives (TN)** | `168` / 168 | Safe paths correctly cleared in `good()` functions |
| **False Positives (FP)** | `0` | Spurious warnings on safe code |
| **False Negatives (FN)** | `0` | Missed vulnerabilities |
| **Recall (Sensitivity)** | **`100.00%`** | Detection rate across all `bad()` paths |
| **Precision (PPV)** | **`100.00%`** | Soundness against false alarms |
| **Specificity (TNR)** | **`100.00%`** | Ability to clear safe paths |
| **F1-Score** | **`100.00%`** | Harmonic mean of precision and recall |

## 4. Per-CWE Summary

| CWE | Vulnerability | Variants Passed | TP | FP | FN | TN | Variant 44 (Naive FP → Refined FP) |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **CWE-134** | Uncontrolled Format String | 7 / 7 | 7 | 0 | 0 | 14 | 1 → 0 |
| **CWE-369** | Divide by Zero | 7 / 7 | 7 | 0 | 0 | 14 | 1 → 0 |
| **CWE-121** | Stack-Based Buffer Overflow | 7 / 7 | 7 | 0 | 0 | 14 | 1 → 0 |
| **CWE-78** | OS Command Injection | 7 / 7 | 7 | 0 | 0 | 7 | 1 → 0 |
| **CWE-23** | Relative Path Traversal | 7 / 7 | 7 | 0 | 0 | 7 | 1 → 0 |
| **CWE-36** | Absolute Path Traversal | 7 / 7 | 7 | 0 | 0 | 7 | 1 → 0 |
| **CWE-124** | Buffer Underwrite | 7 / 7 | 7 | 0 | 0 | 14 | 1 → 0 |
| **CWE-126** | Buffer Over-read | 7 / 7 | 7 | 0 | 0 | 14 | 1 → 0 |
| **CWE-127** | Buffer Under-read | 7 / 7 | 7 | 0 | 0 | 14 | 1 → 0 |
| **CWE-190** | Integer Overflow | 7 / 7 | 7 | 0 | 0 | 14 | 1 → 0 |
| **CWE-191** | Integer Underflow | 7 / 7 | 7 | 0 | 0 | 14 | 1 → 0 |
| **CWE-194** | Unexpected Sign Extension | 7 / 7 | 7 | 0 | 0 | 7 | 1 → 0 |
| **CWE-195** | Signed-to-Unsigned Conversion Error | 7 / 7 | 7 | 0 | 0 | 7 | 1 → 0 |
| **CWE-197** | Numeric Truncation Error | 7 / 7 | 7 | 0 | 0 | 7 | 1 → 0 |
| **CWE-606** | Unchecked Input for Loop Condition | 7 / 7 | 7 | 0 | 0 | 14 | 1 → 0 |

## 5. Hero Benchmark: Impact of Stage 2 RHS Call Graph Refinement on Flow Variant 44

Flow Variant 44 dispatches sinks via function pointers (`call_indirect` through `@table_0`). Because `badSink`, `goodG2BSink`, and `goodB2GSink` share identical Wasm signatures, a signature-only call graph (Baseline 2) connects tainted calls in `bad()` or `goodB2G()` to the wrong sink, creating false positives.

| Analysis Configuration | True Positives | False Positives | Precision | False Positive Reduction |
| :--- | :---: | :---: | :---: | :---: |
| **Baseline 2: Naive Call Graph** (Sig-Filtered) | `15` | `15` | `50.0%` | Baseline |
| **Baseline 4: Refined Call Graph** (RHS-Pruned) | `15` | `0` | **`100.0%`** | **-15 FPs (100% reduction)** |

## 6. Detailed Per-Testcase Evaluation Results

| CWE ID | Flow Variant | Fixture Name | TP | FP | FN | TN | Total Findings |
| :--- | :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| CWE-134 | 01 | `cwe134_01.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-134 | 02 | `cwe134_02.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-134 | 12 | `cwe134_12.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-134 | 17 | `cwe134_17.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-134 | 41 | `cwe134_41.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-134 | 42 | `cwe134_42.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-134 | 44 | `cwe134_44.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-369 | 01 | `cwe369_01.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-369 | 02 | `cwe369_02.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-369 | 12 | `cwe369_12.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-369 | 17 | `cwe369_17.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-369 | 41 | `cwe369_41.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-369 | 42 | `cwe369_42.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-369 | 44 | `cwe369_44.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-121 | 01 | `cwe121_01.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-121 | 02 | `cwe121_02.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-121 | 12 | `cwe121_12.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-121 | 17 | `cwe121_17.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-121 | 41 | `cwe121_41.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-121 | 42 | `cwe121_42.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-121 | 44 | `cwe121_44.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-78 | 01 | `cwe78_01.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-78 | 02 | `cwe78_02.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-78 | 12 | `cwe78_12.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-78 | 17 | `cwe78_17.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-78 | 41 | `cwe78_41.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-78 | 42 | `cwe78_42.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-78 | 44 | `cwe78_44.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-23 | 01 | `cwe23_01.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-23 | 02 | `cwe23_02.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-23 | 12 | `cwe23_12.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-23 | 17 | `cwe23_17.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-23 | 41 | `cwe23_41.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-23 | 42 | `cwe23_42.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-23 | 44 | `cwe23_44.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-36 | 01 | `cwe36_01.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-36 | 02 | `cwe36_02.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-36 | 12 | `cwe36_12.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-36 | 17 | `cwe36_17.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-36 | 41 | `cwe36_41.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-36 | 42 | `cwe36_42.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-36 | 44 | `cwe36_44.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-124 | 01 | `cwe124_01.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-124 | 02 | `cwe124_02.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-124 | 12 | `cwe124_12.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-124 | 17 | `cwe124_17.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-124 | 41 | `cwe124_41.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-124 | 42 | `cwe124_42.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-124 | 44 | `cwe124_44.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-126 | 01 | `cwe126_01.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-126 | 02 | `cwe126_02.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-126 | 12 | `cwe126_12.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-126 | 17 | `cwe126_17.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-126 | 41 | `cwe126_41.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-126 | 42 | `cwe126_42.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-126 | 44 | `cwe126_44.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-127 | 01 | `cwe127_01.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-127 | 02 | `cwe127_02.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-127 | 12 | `cwe127_12.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-127 | 17 | `cwe127_17.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-127 | 41 | `cwe127_41.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-127 | 42 | `cwe127_42.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-127 | 44 | `cwe127_44.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-190 | 01 | `cwe190_01.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-190 | 02 | `cwe190_02.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-190 | 12 | `cwe190_12.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-190 | 17 | `cwe190_17.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-190 | 41 | `cwe190_41.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-190 | 42 | `cwe190_42.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-190 | 44 | `cwe190_44.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-191 | 01 | `cwe191_01.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-191 | 02 | `cwe191_02.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-191 | 12 | `cwe191_12.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-191 | 17 | `cwe191_17.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-191 | 41 | `cwe191_41.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-191 | 42 | `cwe191_42.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-191 | 44 | `cwe191_44.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-194 | 01 | `cwe194_01.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-194 | 02 | `cwe194_02.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-194 | 12 | `cwe194_12.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-194 | 17 | `cwe194_17.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-194 | 41 | `cwe194_41.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-194 | 42 | `cwe194_42.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-194 | 44 | `cwe194_44.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-195 | 01 | `cwe195_01.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-195 | 02 | `cwe195_02.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-195 | 12 | `cwe195_12.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-195 | 17 | `cwe195_17.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-195 | 41 | `cwe195_41.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-195 | 42 | `cwe195_42.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-195 | 44 | `cwe195_44.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-197 | 01 | `cwe197_01.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-197 | 02 | `cwe197_02.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-197 | 12 | `cwe197_12.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-197 | 17 | `cwe197_17.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-197 | 41 | `cwe197_41.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-197 | 42 | `cwe197_42.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-197 | 44 | `cwe197_44.ll` | 1 | 0 | 0 | 1 | 1 |
| CWE-606 | 01 | `cwe606_01.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-606 | 02 | `cwe606_02.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-606 | 12 | `cwe606_12.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-606 | 17 | `cwe606_17.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-606 | 41 | `cwe606_41.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-606 | 42 | `cwe606_42.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-606 | 44 | `cwe606_44.ll` | 1 | 0 | 0 | 2 | 1 |
