/* WASI: fd_write. One struct whose fields are touched by different functions
 * (the case inter-procedural type recovery is meant for). */
#include "wasi_p1.h"

typedef struct { uint32_t a; uint32_t b; uint32_t c; } Triple;

static void set_ab(Triple *t)            { t->a = 1; t->b = 2; }
static void set_c(Triple *t, uint32_t v) { t->c = v * 10; }
static uint32_t total(const Triple *t)   { return t->a + t->b + t->c; }

void _start(void) {
    Triple t;
    set_ab(&t);
    set_c(&t, 4);
    print("total="); print_num(total(&t)); print("\n");
}
