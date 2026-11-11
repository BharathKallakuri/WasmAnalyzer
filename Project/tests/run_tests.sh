#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
BUILD_DIR="${PROJECT_DIR}/build"

echo "============================================================"
echo "    WebAssembly Indirect Call Analysis Test Suite"
echo "============================================================"

# Step 1: Build the project
echo "[1/6] Building with Ninja..."
if [ ! -f "${BUILD_DIR}/build.ninja" ]; then
    cmake -B "${BUILD_DIR}" -G Ninja -DCMAKE_CXX_COMPILER=clang++-14 -DCMAKE_C_COMPILER=clang-14
fi
ninja -C "${BUILD_DIR}"

# Step 2: Run CTest unit test suites
echo "[2/6] Running CTest unit test suites..."
ctest --test-dir "${BUILD_DIR}" --output-on-failure

# Step 3: Run standalone soundness test
echo "[3/6] Running microbenchmark soundness check..."
"${BUILD_DIR}/test-soundness" "${PROJECT_DIR}/tests/fixtures"

# Step 4: Run driver on all fixtures and verify devirtualized IR (Stages 1 & 2)
echo "[4/6] Running icall-resolve driver on all fixtures (Stages 1 & 2)..."
TMP_DIR=$(mktemp -d)
trap 'rm -rf "${TMP_DIR}"' EXIT

for FIXTURE in "${PROJECT_DIR}"/tests/fixtures/*.ll; do
    FNAME=$(basename "${FIXTURE}")
    echo "  Testing fixture: ${FNAME}..."
    
    # Stage 1: Signature-filtered devirtualization
    "${BUILD_DIR}/icall-resolve" "${FIXTURE}" \
        --dot "${TMP_DIR}/${FNAME}.s1.dot" \
        --json "${TMP_DIR}/${FNAME}.s1.json" \
        --report-json "${TMP_DIR}/${FNAME}.s1.report.json" \
        -o "${TMP_DIR}/${FNAME}.s1.devirt.ll" > /dev/null

    # Verify Stage 1 transformed IR
    opt-14 -verify "${TMP_DIR}/${FNAME}.s1.devirt.ll" -o /dev/null

    # Stage 2: Reps-Horwitz-Sagiv (RHS) Interprocedural Pruning
    "${BUILD_DIR}/icall-resolve" "${FIXTURE}" --rhs \
        --dot "${TMP_DIR}/${FNAME}.s2.dot" \
        --json "${TMP_DIR}/${FNAME}.s2.json" \
        --report-json "${TMP_DIR}/${FNAME}.s2.report.json" \
        -o "${TMP_DIR}/${FNAME}.s2.devirt.ll" > /dev/null

    # Verify Stage 2 transformed IR
    opt-14 -verify "${TMP_DIR}/${FNAME}.s2.devirt.ll" -o /dev/null
done

# Step 5: Run Tough Call (ISSTA 2023) benchmark evaluation
echo ""
echo "[5/6] Running Tough Call (ISSTA 2023) benchmark evaluation..."
python3 "${PROJECT_DIR}/tests/eval_toughcall.py" \
    --bin="${BUILD_DIR}/icall-resolve" \
    --fixtures="${PROJECT_DIR}/tests/fixtures/toughcall" \
    --markdown="${PROJECT_DIR}/docs/toughcall_benchmarking.md" \
    --json="${BUILD_DIR}/toughcall_results.json"

# Step 6: Run Juliet Benchmark Evaluation (Stage 3 Taint Analysis)
echo ""
echo "[6/6] Running NIST Juliet WebAssembly Taint Analysis benchmark evaluation..."
python3 "${PROJECT_DIR}/tests/juliet_eval/eval_juliet.py" \
    --bin="${BUILD_DIR}/icall-resolve" \
    --fixtures="${PROJECT_DIR}/tests/fixtures/juliet" \
    --markdown="${PROJECT_DIR}/docs/juliet_benchmarking.md" \
    --json="${BUILD_DIR}/juliet_results.json"



echo ""
echo "============================================================"
echo "    ALL TESTS & VERIFICATIONS PASSED SUCCESSFULLY!"
echo "============================================================"
