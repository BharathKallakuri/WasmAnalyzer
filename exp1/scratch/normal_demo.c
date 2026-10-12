/*
 * normal_demo.c
 *
 * An "ordinary" program: no direct POSIX/syscall calls, just stdio + libc.
 * The point of this sample is to show that even code with *no visible*
 * syscall usage still bottoms out at a WASI import once compiled and lifted,
 * because printf()'s buffered output eventually has to flush via fd_write.
 *
 * Build to wasm with wasi-sdk (adjust WASI_SDK_PATH to your install, e.g. /opt/wasi-sdk-20.0):
 *   $WASI_SDK_PATH/bin/clang --target=wasm32-wasi -O0 normal_demo.c -o normal_demo.wasm
 *
 * Inspect the import section before decompiling (requires wabt's wasm2wat):
 *   wasm2wat normal_demo.wasm -o normal_demo.wat
 *   grep -A1 'import' normal_demo.wat
 * -> you should see a small number of imports from module "wasi_snapshot_preview1",
 *    e.g. fd_write, proc_exit, environ_sizes_get, environ_get -- and nothing else.
 *    printf, malloc etc. will NOT appear as imports: they were statically linked
 *    into the module as real, defined functions.
 *
 * Then decompile with NotDec (built per its README) to LLVM IR:
 *   ./build/notdec normal_demo.wasm -o normal_demo.ll     (check `--help` for exact flags --
 *                                                           the CLI surface is still evolving)
 *
 * In normal_demo.ll, expect:
 *   - a real, defined (if messy) function body for something like @printf / @__fwrite / @main
 *   - a genuinely empty `declare` for @wasi_snapshot_preview1.fd_write (and similar) --
 *     THIS is the actual host boundary, several call-levels below where you wrote printf().
 */

#include <stdio.h>

static long fib(int n) {
    long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        long t = a + b;
        a = b;
        b = t;
    }
    return a;
}

int main(void) {
    for (int i = 0; i <= 10; i++) {
        printf("fib(%d) = %ld\n", i, fib(i));
    }
    return 0;
}
