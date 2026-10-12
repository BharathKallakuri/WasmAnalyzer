/* WASI: random_get (+fd_write). Struct with an array member, loop over it. */
#include "wasi_p1.h"

typedef struct {
    uint8_t bytes[16];
    uint32_t sum;
    uint32_t xor_all;
} RandBlock;

static void fill(RandBlock *r) {
    uint32_t i = 0;
    random_get(r->bytes, sizeof(r->bytes));
    r->sum = 0;
    r->xor_all = 0;
    while (i < sizeof(r->bytes)) {
        r->sum += r->bytes[i];
        r->xor_all ^= r->bytes[i];
        i++;
    }
}

void _start(void) {
    RandBlock r;
    fill(&r);
    print("sum="); print_num(r.sum); print("\n");
    print("xor="); print_num(r.xor_all); print("\n");
}
