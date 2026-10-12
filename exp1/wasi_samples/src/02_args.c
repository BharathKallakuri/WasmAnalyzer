/* WASI: args_sizes_get, args_get (+fd_write). Global arrays, pointer array. */
#include "wasi_p1.h"

static char *argv_ptrs[16];
static char argv_buf[512];

void _start(void) {
    uint32_t argc = 0, size = 0, i = 0;
    if (args_sizes_get(&argc, &size) == 0 && argc <= 16 && size <= sizeof(argv_buf)) {
        args_get(argv_ptrs, argv_buf);
        print("argc="); print_num(argc); print("\n");
        while (i < argc) {
            print(argv_ptrs[i]); print("\n");
            i++;
        }
    }
}
