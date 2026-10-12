/* WASI: fd_write only. Struct on the stack passed to an import. */
#include "wasi_p1.h"

static const char msg[] = "hello from wasi\n";

void _start(void) {
    wasi_iovec_t v;
    uint32_t written;
    v.buf = msg;
    v.len = sizeof(msg) - 1;
    fd_write(1, &v, 1, &written);
}
