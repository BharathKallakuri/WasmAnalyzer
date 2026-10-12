/* WASI: fd_prestat_get, fd_prestat_dir_name (+fd_write). Run with --dir=. */
#include "wasi_p1.h"

void _start(void) {
    char name[64];
    wasi_prestat_t ps;
    uint32_t fd = find_preopen();
    if (fd != 0xFFFFFFFFu) {
        fd_prestat_get(fd, &ps);
        if (ps.name_len < sizeof(name)) {
            fd_prestat_dir_name(fd, name, ps.name_len);
            name[ps.name_len] = 0;
            print("preopen fd="); print_num(fd);
            print(" path="); print(name); print("\n");
        }
    } else {
        print("no preopened directory (run with --dir=.)\n");
    }
}
