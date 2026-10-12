# NotDec build fix: duplicate LLVM (Ubuntu, apt LLVM 14)

## Problem

`notdec` aborted at startup, even on `--help`, with:

```
CommandLine Error: Option 'print-pipeline-passes' registered more than once!
LLVM ERROR: inconsistency in registered CommandLine options
```

**Cause:** the binary contained a static copy of LLVM Support (`libLLVMSupport.a`) and also loaded the shared `libLLVM-14.so.1`. Both registered the same command-line options. The repo linked static components (`LLVMCore`, `clangAST` and others), and Ubuntu's static Clang libraries also depend on the shared LLVM.

**Fix:** link everything against the shared `LLVM` and `clang-cpp` libraries, and remove all static `LLVM*` and `clang*` names.

## Prerequisites (inside the Ubuntu container)

```bash
sudo apt install llvm-14-dev libclang-14-dev libclang-cpp14-dev clang-14 cmake ninja-build
```

## Changes

**1. `external/NotDec-llvm2c/lib/notdec-llvm2c/CMakeLists.txt`** (the `target_link_libraries(notdec-llvm2c ...)` block):

```cmake
# before
LLVMCore LLVMIRReader LLVMSupport LLVMPasses
clangAST clangTooling

# after
LLVM
clang-cpp
```

**2. `external/NotDec-wasm2llvm/lib/notdec-wasm2llvm/CMakeLists.txt`:**

```cmake
# before
wabt::wabt LLVMCore

# after
wabt::wabt LLVM
```

Command form:
```bash
sed -i 's/wabt::wabt LLVMCore/wabt::wabt LLVM/' external/NotDec-wasm2llvm/lib/notdec-wasm2llvm/CMakeLists.txt
```

**3. `external/NotDec-wasm2llvm/tools/notdec-wasm2llvm/CMakeLists.txt`:**

```cmake
# before
notdec-wasm2llvm LLVMBitWriter

# after
notdec-wasm2llvm LLVM
```

**4. Top-level `CMakeLists.txt`:** I suggested adding `set(LLVM_LINK_LLVM_DYLIB OFF)` after `find_package(LLVM 14 REQUIRED CONFIG)`. It had no effect on the fix and can be removed.

## Build

```bash
cd ~/NotDecAnalysis/NotDec
rm -rf build
cmake -B build -G Ninja \
  -DCMAKE_C_COMPILER=/usr/bin/clang-14 \
  -DCMAKE_CXX_COMPILER=/usr/bin/clang++-14 \
  -DLLVM_DIR=/usr/lib/llvm-14/lib/cmake/llvm \
  -DLT_LLVM_INSTALL_DIR=/usr/lib/llvm-14 \
  -DNOTDEC_LLVM_INSTALL_DIR=/usr/lib/llvm-14 \
  -DBUILD_TESTING=OFF \
  -DCMAKE_BUILD_TYPE=Release
ninja -C build bin/notdec -j4
```

## Verify

```bash
# Both shared libs should be listed
readelf -d build/bin/notdec | grep -iE "llvm|clang"

# Should print 0 (no static LLVM Support inside the binary)
nm -C build/bin/notdec | grep -c " T llvm::cl::Option::addArgument"

# Should run without aborting
build/bin/notdec --help
```

## Debugging commands used along the way

```bash
# Show what the final link command passes to the linker
ninja -C build -t commands bin/notdec | tail -1 | tr ' ' '\n' | grep -E "\.a$|\.so|-l" | sort -u

# Find which static archive defines the duplicate symbol
for f in $(ninja -C build -t commands bin/notdec | tail -1 | tr ' ' '\n' | grep -E "\.a$"); do
  p=$f; [ -f "$p" ] || p="build/$f"
  nm -C "$p" 2>/dev/null | grep -q " T llvm::cl::Option::addArgument" && echo "DEFINES IT: $p"
done

# Find leftover static LLVM/Clang names in the CMake files
grep -rnE "LLVM[A-Z][A-Za-z]+|clang[A-Z][A-Za-z]+" --include=CMakeLists.txt . | grep -v -E "^./(llvm-source|build)|FindLLVM.cmake|wabt"
```

## Notes

- The `compiler-rt` / `linux/scc.h` error only applies to building LLVM from source, so it doesn't matter with apt LLVM. You can delete the `llvm-source` directory if it isn't needed.
- These edits are inside `external/` subprojects, which may be git submodules. Commit them there, or keep them as a local patch (`git diff > shared-llvm.patch`) so they survive a submodule update.
