/* WASI: fd_fdstat_get, fd_filestat_get (+prestat). Two big out-structs (24 and 64 bytes). */
#include "wasi_p1.h"

void _start(void) {
    wasi_fdstat_t fs;
    wasi_filestat_t st;
    uint32_t dirfd;

    if (fd_fdstat_get(1, &fs) == 0) {
        print("stdout filetype="); print_num(fs.filetype);
        print(" flags=");          print_num(fs.flags);
        print(" rights=");         print_num(fs.rights_base); print("\n");
    }
    dirfd = find_preopen();
    if (dirfd != 0xFFFFFFFFu && fd_filestat_get(dirfd, &st) == 0) {
        print("preopen filetype="); print_num(st.filetype);
        print(" size=");            print_num(st.size);
        print(" nlink=");           print_num(st.nlink); print("\n");
    }
}
