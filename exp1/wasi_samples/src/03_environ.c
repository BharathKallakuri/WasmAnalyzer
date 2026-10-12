/* WASI: environ_sizes_get, environ_get (+fd_write). */
#include "wasi_p1.h"

static char *env_ptrs[64];
static char env_buf[2048];

void _start(void) {
    uint32_t count = 0, size = 0, i = 0;
    if (environ_sizes_get(&count, &size) == 0 && count <= 64 && size <= sizeof(env_buf)) {
        environ_get(env_ptrs, env_buf);
        print("env count="); print_num(count); print("\n");
        while (i < count && i < 3) {
            print("  "); print(env_ptrs[i]); print("\n");
            i++;
        }
    }
}
