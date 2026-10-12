/* WASI: path_open (directory), fd_readdir, fd_close. Parses variable-length dirent records. Run with --dir=. */
#include "wasi_p1.h"

static char dirbuf[1024];

static void list(uint32_t dirfd) {
    uint32_t used = 0, off = 0, i, n;
    int go = 1;
    char name[64];
    if (fd_readdir(dirfd, dirbuf, sizeof(dirbuf), 0, &used) == 0) {
        while (go && off + sizeof(wasi_dirent_t) <= used) {
            const wasi_dirent_t *d = (const wasi_dirent_t *)(dirbuf + off);
            uint32_t total = sizeof(wasi_dirent_t) + d->namlen;
            if (off + total > used) {
                go = 0;
            } else {
                n = d->namlen < 63 ? d->namlen : 63;
                i = 0;
                while (i < n) { name[i] = dirbuf[off + sizeof(wasi_dirent_t) + i]; i++; }
                name[n] = 0;
                print("type="); print_num(d->type); print(" name="); print(name); print("\n");
                off += total;
            }
        }
    }
}

void _start(void) {
    uint32_t dirfd = find_preopen();
    if (dirfd != 0xFFFFFFFFu) list(dirfd);
    else print("no preopened directory\n");
}
