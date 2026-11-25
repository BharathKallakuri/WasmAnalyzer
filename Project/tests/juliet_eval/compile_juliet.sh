#!/usr/bin/env bash
# ==============================================================================
# compile_juliet.sh - Automated Compilation & Decompilation for Juliet Subset
# ==============================================================================
# Compiles 105 curated NIST Juliet testcases (15 CWEs x 7 Flow Variants) into
# WebAssembly bytecode via wasi-sdk clang/clang++, and decompiles to LLVM IR
# via NotDec (--tr-level=2).
# ==============================================================================

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd "${SCRIPT_DIR}/../.." && pwd)"
JULIET_ROOT="${PROJECT_DIR}/../Julite-Test-Suites-C"
STUBS="${PROJECT_DIR}/tests/fixtures/juliet_stubs/wasm_stubs.c"
STUBS_OBJ="/tmp/juliet_wasm_stubs.o"
FIXTURES_DIR="${PROJECT_DIR}/tests/fixtures/juliet"
NOTDEC_BIN="${PROJECT_DIR}/../NotDec/build/bin/notdec"
WASI_CLANG="/opt/wasi-sdk/bin/clang"
WASI_CLANGXX="/opt/wasi-sdk/bin/clang++"

if [ ! -x "${WASI_CLANG}" ]; then
    echo "Error: wasi-sdk clang not found at ${WASI_CLANG}"
    exit 1
fi

if [ ! -x "${NOTDEC_BIN}" ]; then
    echo "Error: NotDec decompiler binary not found at ${NOTDEC_BIN}"
    exit 1
fi

mkdir -p "${FIXTURES_DIR}"

# Compile C stubs once so both .c and .cpp Juliet testcases link cleanly
"${WASI_CLANG}" -nostdlib -O0 -g -c "${STUBS}" -o "${STUBS_OBJ}"

VARIANTS=("01" "02" "12" "17" "41" "42" "44")

echo "===================================================================="
echo "  Compiling & Decompiling Curated Juliet Benchmark Subset (105 cases)"
echo "===================================================================="

compile_case() {
    local cwe="$1"
    local src_path="$2"
    local base_name="$3"

    local wasm_out="${FIXTURES_DIR}/${base_name}.wasm"
    local ll_out="${FIXTURES_DIR}/${base_name}.ll"
    local cc="${WASI_CLANG}"
    if [[ "${src_path}" == *.cpp ]]; then
        cc="${WASI_CLANGXX}"
    fi

    echo -n "  [${cwe}] Compiling ${base_name}... "

    "${cc}" -nostdlib -O0 -g \
        -I"${JULIET_ROOT}/testcasesupport" \
        -Wl,--no-entry -Wl,--export-all -Wl,--growable-table \
        "${STUBS_OBJ}" "${src_path}" \
        -o "${wasm_out}" 2>/dev/null

    echo -n "Decompiling... "
    "${NOTDEC_BIN}" "${wasm_out}" -o "${ll_out}" --tr-level=2 >/dev/null 2>&1
    echo "Done."
}

compile_cwe_suite() {
    local cwe_label="$1"
    local prefix="$2"
    local file_prefix="$3"
    local ext="${4:-c}"

    echo "--- ${cwe_label} ---"
    for v in "${VARIANTS[@]}"; do
        local src_file="${JULIET_ROOT}/testcases/${prefix}_${v}.${ext}"
        if [ -f "${src_file}" ]; then
            compile_case "${cwe_label}" "${src_file}" "${file_prefix}_${v}"
        else
            echo "Warning: ${src_file} not found"
        fi
    done
}

# Existing 3 CWEs
compile_cwe_suite "CWE-134" "CWE134_Uncontrolled_Format_String/s02/CWE134_Uncontrolled_Format_String__char_environment_printf" "cwe134" "c"
compile_cwe_suite "CWE-369" "CWE369_Divide_by_Zero/s01/CWE369_Divide_by_Zero__int_fgets_divide" "cwe369" "c"
compile_cwe_suite "CWE-121" "CWE121_Stack_Based_Buffer_Overflow/s01/CWE121_Stack_Based_Buffer_Overflow__CWE129_fgets" "cwe121" "c"

# Tier 1 CWEs
compile_cwe_suite "CWE-78"  "CWE78_OS_Command_Injection/s02/CWE78_OS_Command_Injection__char_console_system" "cwe78" "c"
compile_cwe_suite "CWE-23"  "CWE23_Relative_Path_Traversal/s01/CWE23_Relative_Path_Traversal__char_environment_fopen" "cwe23" "cpp"
compile_cwe_suite "CWE-36"  "CWE36_Absolute_Path_Traversal/s01/CWE36_Absolute_Path_Traversal__char_environment_fopen" "cwe36" "cpp"
compile_cwe_suite "CWE-124" "CWE124_Buffer_Underwrite/s01/CWE124_Buffer_Underwrite__CWE839_fgets" "cwe124" "c"
compile_cwe_suite "CWE-126" "CWE126_Buffer_Overread/s01/CWE126_Buffer_Overread__CWE129_fgets" "cwe126" "c"
compile_cwe_suite "CWE-127" "CWE127_Buffer_Underread/s01/CWE127_Buffer_Underread__CWE839_fgets" "cwe127" "c"
compile_cwe_suite "CWE-190" "CWE190_Integer_Overflow/s02/CWE190_Integer_Overflow__int_fgets_add" "cwe190" "c"
compile_cwe_suite "CWE-191" "CWE191_Integer_Underflow/s02/CWE191_Integer_Underflow__int_fgets_sub" "cwe191" "c"
compile_cwe_suite "CWE-194" "CWE194_Unexpected_Sign_Extension/s01/CWE194_Unexpected_Sign_Extension__fgets_memcpy" "cwe194" "c"
compile_cwe_suite "CWE-195" "CWE195_Signed_to_Unsigned_Conversion_Error/s01/CWE195_Signed_to_Unsigned_Conversion_Error__fgets_memcpy" "cwe195" "c"
compile_cwe_suite "CWE-197" "CWE197_Numeric_Truncation_Error/s01/CWE197_Numeric_Truncation_Error__int_fgets_to_short" "cwe197" "c"
compile_cwe_suite "CWE-606" "CWE606_Unchecked_Loop_Condition/CWE606_Unchecked_Loop_Condition__char_environment" "cwe606" "c"

rm -f "${STUBS_OBJ}"

echo ""
echo "Compilation and decompilation completed successfully!"
echo "Generated fixtures in ${FIXTURES_DIR}:"
ls -lh "${FIXTURES_DIR}"/*.ll | wc -l
echo "LLVM IR fixtures ready."
