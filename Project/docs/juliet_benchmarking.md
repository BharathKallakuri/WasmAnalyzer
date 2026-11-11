# NIST Juliet WebAssembly Taint Analysis Benchmark Report

## 1. Executive Summary

- **Benchmark Dataset**: Curated subset of NIST Juliet C/C++ Test Suite v1.3
- **Evaluated CWEs**: CWE-134 (Format String), CWE-369 (Divide by Zero), CWE-121 (Stack Buffer Overflow)
- **Flow Variants**: 01 (Baseline), 02 (Branch), 12 (Two-way Branch), 17 (Loop), 41 (Interprocedural Arg), 42 (Interprocedural Ret), 44 (Function Pointer)
- **Total Test Cases**: 21 binaries (63 distinct execution flows)
- **Target Environment**: WebAssembly lifted to LLVM IR via NotDec (`--tr-level=2`)

## 2. Overall Performance Metrics

| Metric | Value | Description |
| :--- | :--- | :--- |
| **True Positives (TP)** | `21` / 21 | Flaws correctly identified in `bad()` functions |
| **True Negatives (TN)** | `42` / 42 | Safe paths correctly verified in `good()` functions |
| **False Positives (FP)** | `0` | Spurious warnings on safe code |
| **False Negatives (FN)** | `0` | Missed vulnerabilities |
| **Recall (Sensitivity)** | **`100.00%`** | Probability of detection ($TP / (TP + FN)$) |
| **Precision (PPV)** | **`100.00%`** | Soundness against false alarms ($TP / (TP + FP)$) |
| **Specificity (TNR)** | **`100.00%`** | Ability to clear safe code ($TN / (TN + FP)$) |
| **F1-Score** | **`100.00%`** | Harmonic mean of precision and recall |

## 3. Hero Benchmark: Impact of Stage 2 RHS Call Graph Refinement on Flow Variant 44

Flow Variant 44 evaluates indirect function calls dispatched via function pointers through WebAssembly's `@table_0` function table. In these benchmarks, `badSink`, `goodG2BSink`, and `goodB2GSink` share identical signatures.

| Analysis Configuration | True Positives | False Positives | Precision | False Positive Reduction |
| :--- | :---: | :---: | :---: | :---: |
| **Baseline 2: Naive Call Graph** (Sig-Filtered) | `3` | `3` | `50.0%` | Baseline |
| **Baseline 4: Refined Call Graph** (RHS-Pruned) | `3` | `0` | **`100.0%`** | **-3 FPs (100% reduction)** |

> [!IMPORTANT]
> **Empirical Conclusion**: Under an unrefined call graph, indirect calls in `goodB2G()` over-approximate all signature-compatible table entries, falsely invoking `badSink` and generating spurious alerts. Stage 2's RHS tabulation tracks the precise reaching table slot index to prune `badSink`, eliminating all false alarms and driving precision to **100%**.

## 4. Detailed Per-Testcase Evaluation Results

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
| CWE-121 | 17 | `cwe121_17.ll` | 1 | 0 | 0 | 2 | 3 |
| CWE-121 | 41 | `cwe121_41.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-121 | 42 | `cwe121_42.ll` | 1 | 0 | 0 | 2 | 1 |
| CWE-121 | 44 | `cwe121_44.ll` | 1 | 0 | 0 | 2 | 1 |
