/* WASI: path_open, fd_write, fd_seek, fd_read, fd_close (+prestat, clock).
 * Struct written to a file then read back and compared. Run with --dir=. */
#include "wasi_p1.h"

typedef struct {
    uint32_t magic;
    uint32_t version;
    uint64_t stamp;
    uint8_t  tag[8];
} Record;

static void record_fill(Record *r) {
    uint32_t i = 0;
    r->magic = 0x4E444543;
    r->version = 1;
    r->stamp = 0;
    clock_time_get(WASI_CLOCK_MONOTONIC, 1, &r->stamp);
    while (i < 8) { r->tag[i] = (uint8_t)(i * 3 + 1); i++; }
}

static int record_equal(const Record *a, const Record *b) {
    uint32_t i = 0;
    int eq = (a->magic == b->magic) && (a->version == b->version) && (a->stamp == b->stamp);
    while (i < 8) { if (a->tag[i] != b->tag[i]) eq = 0; i++; }
    return eq;
}

static int roundtrip(uint32_t dirfd) {
    Record out, in;
    wasi_iovec_t v;
    uint32_t fd = 0, n = 0;
    uint64_t off = 0;
    static const char path[] = "ndtest_rw.bin";
    int rc = -1;

    record_fill(&out);
    if (path_open(dirfd, 0, path, sizeof(path) - 1, WASI_O_CREAT | WASI_O_TRUNC,
                  WASI_RIGHTS_RW, 0, 0, &fd) == 0) {
        v.buf = &out; v.len = sizeof(out);
        if (fd_write(fd, &v, 1, &n) == 0 && n == sizeof(out)) {
            fd_seek(fd, 0, WASI_WHENCE_SET, &off);
            v.buf = &in; v.len = sizeof(in);
            if (fd_read(fd, &v, 1, &n) == 0 && n == sizeof(in))
                rc = record_equal(&out, &in) ? 0 : -4;
            else
                rc = -3;
        } else {
            rc = -2;
        }
        fd_close(fd);
    }
    return rc;
}

void _start(void) {
    uint32_t dirfd = find_preopen();
    if (dirfd != 0xFFFFFFFFu) {
        print("roundtrip rc="); print_int(roundtrip(dirfd)); print("\n");
    } else {
        print("no preopened directory\n");
    }
}
