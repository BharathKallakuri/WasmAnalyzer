#include <stdint.h>

typedef struct {
    const char *buf;
    uint32_t len;
} iovec_t;

__attribute__((import_module("wasi_snapshot_preview1"), import_name("fd_write")))
uint16_t fd_write(uint32_t fd, const iovec_t *iovs, uint32_t n, uint32_t *nwritten);

static const char msg[] = "hello from wasi\n";

void _start(void) {
    iovec_t v;
    uint32_t written;

    v.buf = msg;
    v.len = sizeof(msg) - 1;
    fd_write(1, &v, 1, &written);
}
