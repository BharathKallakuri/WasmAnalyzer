#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
BUILD_DIR="${PROJECT_DIR}/build"

echo "============================================================"
echo "    WebAssembly Indirect Call Analysis Test Suite"
echo "============================================================"

# Step 1: Build the project
echo "[1/4] Building with Ninja..."
if [ ! -f "${BUILD_DIR}/build.ninja" ]; then
    cmake -B "${BUILD_DIR}" -G Ninja -DCMAKE_CXX_COMPILER=clang++-14 -DCMAKE_C_COMPILER=clang-14
fi
ninja -C "${BUILD_DIR}"

# Step 2: Run CTest unit test suites
echo "[2/4] Running CTest unit test suites..."
ctest --test-dir "${BUILD_DIR}" --output-on-failure

# Step 3: Run standalone soundness test
echo "[3/4] Running microbenchmark soundness check..."
"${BUILD_DIR}/test-soundness" "${PROJECT_DIR}/tests/fixtures"

# Step 4: Run driver on all fixtures and verify devirtualized IR
echo "[4/4] Running icall-resolve driver on all fixtures..."
TMP_DIR=$(mktemp -d)
trap 'rm -rf "${TMP_DIR}"' EXIT

for FIXTURE in "${PROJECT_DIR}"/tests/fixtures/*.ll; do
    FNAME=$(basename "${FIXTURE}")
    echo "  Testing fixture: ${FNAME}..."
    
    "${BUILD_DIR}/icall-resolve" "${FIXTURE}" \
        --dot "${TMP_DIR}/${FNAME}.dot" \
        --json "${TMP_DIR}/${FNAME}.json" \
        --report-json "${TMP_DIR}/${FNAME}.report.json" \
        -o "${TMP_DIR}/${FNAME}.devirt.ll" > /dev/null

    # Verify transformed IR
    opt-14 -verify "${TMP_DIR}/${FNAME}.devirt.ll" -o /dev/null
done

echo ""
echo "============================================================"
echo "    ALL TESTS & VERIFICATIONS PASSED SUCCESSFULLY!"
echo "============================================================"
