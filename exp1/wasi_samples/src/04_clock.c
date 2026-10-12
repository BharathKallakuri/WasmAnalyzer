/* WASI: clock_res_get, clock_time_get (+fd_write). Struct of u64 filled by imports. */
#include "wasi_p1.h"

typedef struct {
    uint64_t realtime_ns;
    uint64_t mono_ns;
    uint64_t mono_res_ns;
} Times;

static void sample(Times *t) {
    t->realtime_ns = 0; t->mono_ns = 0; t->mono_res_ns = 0;
    clock_time_get(WASI_CLOCK_REALTIME, 1, &t->realtime_ns);
    clock_time_get(WASI_CLOCK_MONOTONIC, 1, &t->mono_ns);
    clock_res_get(WASI_CLOCK_MONOTONIC, &t->mono_res_ns);
}

static uint64_t elapsed(const Times *a, const Times *b) {
    return b->mono_ns - a->mono_ns;
}

void _start(void) {
    Times a, b;
    sample(&a);
    sample(&b);
    print("resolution_ns="); print_num(a.mono_res_ns); print("\n");
    print("elapsed_ns=");    print_num(elapsed(&a, &b)); print("\n");
}
