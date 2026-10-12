/* WASI: path_create_directory, path_open, fd_close, path_unlink_file, path_remove_directory.
 * Run with --dir=. (creates and removes ./ndtest_dir). */
#include "wasi_p1.h"

static const char dname[] = "ndtest_dir";
static const char fname[] = "ndtest_dir/f.txt";

static void report(const char *label, int64_t v) {
    print(label); print("="); print_int(v); print("\n");
}

static void run(uint32_t dirfd) {
    uint32_t fd = 0;
    wasi_errno_t e2;
    report("mkdir ", path_create_directory(dirfd, dname, sizeof(dname) - 1));
    e2 = path_open(dirfd, 0, fname, sizeof(fname) - 1, WASI_O_CREAT, WASI_RIGHT_FD_WRITE, 0, 0, &fd);
    report("create", e2);
    if (e2 == 0) fd_close(fd);
    report("unlink", path_unlink_file(dirfd, fname, sizeof(fname) - 1));
    report("rmdir ", path_remove_directory(dirfd, dname, sizeof(dname) - 1));
}

void _start(void) {
    uint32_t dirfd = find_preopen();
    if (dirfd != 0xFFFFFFFFu) run(dirfd);
    else print("no preopened directory\n");
}
