#!/usr/bin/env bash
# ==============================================================================
# compile_juliet.sh - Automated Compilation & Decompilation for Juliet Subset
# ==============================================================================
# Compiles 21 curated NIST Juliet testcases (3 CWEs x 7 Flow Variants) into
# WebAssembly bytecode via wasi-sdk clang, and decompiles to LLVM IR via NotDec.
# ==============================================================================

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"
JULIET_ROOT="${PROJECT_DIR}/../Julite-Test-Suites-C"
STUBS="${PROJECT_DIR}/tests/fixtures/juliet_stubs/wasm_stubs.c"
FIXTURES_DIR="${PROJECT_DIR}/tests/fixtures/juliet"
NOTDEC_BIN="${PROJECT_DIR}/../NotDec/build/bin/notdec"
WASI_CLANG="/opt/wasi-sdk/bin/clang"

if [ ! -x "${WASI_CLANG}" ]; then
    echo "Error: wasi-sdk clang not found at ${WASI_CLANG}"
    exit 1
fi

if [ ! -x "${NOTDEC_BIN}" ]; then
    echo "Error: NotDec decompiler binary not found at ${NOTDEC_BIN}"
    exit 1
fi

mkdir -p "${FIXTURES_DIR}"

VARIANTS=("01" "02" "12" "17" "41" "42" "44")

echo "===================================================================="
echo "  Compiling & Decompiling Curated Juliet Benchmark Subset (21 cases)"
echo "===================================================================="

compile_case() {
    local cwe="$1"
    local c_path="$2"
    local base_name="$3"

    local wasm_out="${FIXTURES_DIR}/${base_name}.wasm"
    local ll_out="${FIXTURES_DIR}/${base_name}.ll"

    echo -n "  [${cwe}] Compiling ${base_name}... "

    "${WASI_CLANG}" -nostdlib -O0 -g \
        -I"${JULIET_ROOT}/testcasesupport" \
        -Wl,--no-entry -Wl,--export-all -Wl,--growable-table \
        "${STUBS}" "${c_path}" \
        -o "${wasm_out}" 2>/dev/null

    echo -n "Decompiling... "
    "${NOTDEC_BIN}" "${wasm_out}" -o "${ll_out}" --tr-level=2 >/dev/null 2>&1
    echo "Done."
}

# 1. CWE-134 (Format String)
echo "--- CWE-134: Uncontrolled Format String ---"
for v in "${VARIANTS[@]}"; do
    c_file="${JULIET_ROOT}/testcases/CWE134_Uncontrolled_Format_String/s02/CWE134_Uncontrolled_Format_String__char_environment_printf_${v}.c"
    if [ -f "${c_file}" ]; then
        compile_case "CWE-134" "${c_file}" "cwe134_${v}"
    else
        echo "Warning: ${c_file} not found"
    fi
done

# 2. CWE-369 (Divide by Zero)
echo "--- CWE-369: Divide by Zero ---"
for v in "${VARIANTS[@]}"; do
    c_file="${JULIET_ROOT}/testcases/CWE369_Divide_by_Zero/s01/CWE369_Divide_by_Zero__int_fgets_divide_${v}.c"
    if [ -f "${c_file}" ]; then
        compile_case "CWE-369" "${c_file}" "cwe369_${v}"
    else
        echo "Warning: ${c_file} not found"
    fi
done

# 3. CWE-121 (Stack-based Buffer Overflow)
echo "--- CWE-121: Stack-based Buffer Overflow ---"
for v in "${VARIANTS[@]}"; do
    c_file="${JULIET_ROOT}/testcases/CWE121_Stack_Based_Buffer_Overflow/s01/CWE121_Stack_Based_Buffer_Overflow__CWE129_fgets_${v}.c"
    if [ -f "${c_file}" ]; then
        compile_case "CWE-121" "${c_file}" "cwe121_${v}"
    else
        echo "Warning: ${c_file} not found"
    fi
done

echo ""
echo "Compilation and decompilation completed successfully!"
echo "Generated fixtures in ${FIXTURES_DIR}:"
ls -lh "${FIXTURES_DIR}"/*.ll | wc -l
echo "LLVM IR fixtures ready."
