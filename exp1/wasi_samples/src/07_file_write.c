/* WASI: path_open, fd_write, fd_close (+prestat). Creates ndtest_write.txt. Run with --dir=. */
#include "wasi_p1.h"

static const char path[] = "ndtest_write.txt";
static const char text[] = "written through WASI path_open + fd_write\n";

static int write_file(uint32_t dirfd) {
    uint32_t fd = 0, n = 0;
    wasi_iovec_t v;
    int rc = -1;
    if (path_open(dirfd, 0, path, sizeof(path) - 1, WASI_O_CREAT | WASI_O_TRUNC,
                  WASI_RIGHT_FD_WRITE, 0, 0, &fd) == 0) {
        v.buf = text;
        v.len = sizeof(text) - 1;
        rc = (fd_write(fd, &v, 1, &n) == 0) ? (int)n : -2;
        fd_close(fd);
    }
    return rc;
}

void _start(void) {
    uint32_t dirfd = find_preopen();
    if (dirfd != 0xFFFFFFFFu) {
        print("bytes written: "); print_int(write_file(dirfd)); print("\n");
    } else {
        print("no preopened directory\n");
    }
}
