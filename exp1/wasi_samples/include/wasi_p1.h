/* Minimal WASI preview1 ("wasi_snapshot_preview1") declarations.
 * No libc. Functions that are declared but never called do NOT become
 * Wasm imports, so each sample only imports what it really uses. */
#ifndef WASI_P1_H
#define WASI_P1_H
#include <stdint.h>

#define WASI_IMPORT(n) __attribute__((import_module("wasi_snapshot_preview1"), import_name(#n)))

typedef uint16_t wasi_errno_t;

/* ---- structures (layouts from the preview1 spec) ---- */
typedef struct { const void *buf; uint32_t len; } wasi_iovec_t;                 /* 8 bytes  */
typedef struct { uint8_t tag; uint32_t name_len; } wasi_prestat_t;              /* 8 bytes  */
typedef struct { uint8_t filetype; uint16_t flags;
                 uint64_t rights_base; uint64_t rights_inheriting; } wasi_fdstat_t;   /* 24 bytes */
typedef struct { uint64_t dev; uint64_t ino; uint8_t filetype; uint64_t nlink;
                 uint64_t size; uint64_t atim; uint64_t mtim; uint64_t ctim; } wasi_filestat_t; /* 64 bytes */
typedef struct { uint64_t next; uint64_t ino; uint32_t namlen; uint8_t type; } wasi_dirent_t;   /* 24 bytes */

/* ---- constants ---- */
#define WASI_CLOCK_REALTIME  0
#define WASI_CLOCK_MONOTONIC 1
#define WASI_O_CREAT 1
#define WASI_O_DIRECTORY 2
#define WASI_O_EXCL 4
#define WASI_O_TRUNC 8
#define WASI_WHENCE_SET 0
#define WASI_WHENCE_CUR 1
#define WASI_WHENCE_END 2
#define WASI_RIGHT_FD_READ  (1ULL << 1)
#define WASI_RIGHT_FD_SEEK  (1ULL << 2)
#define WASI_RIGHT_FD_WRITE (1ULL << 6)
#define WASI_RIGHTS_RW (WASI_RIGHT_FD_READ | WASI_RIGHT_FD_SEEK | WASI_RIGHT_FD_WRITE)

/* ---- imports ---- */
WASI_IMPORT(args_sizes_get)   wasi_errno_t args_sizes_get(uint32_t *argc, uint32_t *buf_size);
WASI_IMPORT(args_get)         wasi_errno_t args_get(char **argv, char *argv_buf);
WASI_IMPORT(environ_sizes_get)wasi_errno_t environ_sizes_get(uint32_t *count, uint32_t *buf_size);
WASI_IMPORT(environ_get)      wasi_errno_t environ_get(char **environ, char *environ_buf);
WASI_IMPORT(clock_res_get)    wasi_errno_t clock_res_get(uint32_t id, uint64_t *res);
WASI_IMPORT(clock_time_get)   wasi_errno_t clock_time_get(uint32_t id, uint64_t precision, uint64_t *time);
WASI_IMPORT(random_get)       wasi_errno_t random_get(void *buf, uint32_t len);
WASI_IMPORT(sched_yield)      wasi_errno_t sched_yield(void);
WASI_IMPORT(fd_prestat_get)   wasi_errno_t fd_prestat_get(uint32_t fd, wasi_prestat_t *out);
WASI_IMPORT(fd_prestat_dir_name) wasi_errno_t fd_prestat_dir_name(uint32_t fd, char *path, uint32_t len);
WASI_IMPORT(fd_fdstat_get)    wasi_errno_t fd_fdstat_get(uint32_t fd, wasi_fdstat_t *out);
WASI_IMPORT(fd_filestat_get)  wasi_errno_t fd_filestat_get(uint32_t fd, wasi_filestat_t *out);
WASI_IMPORT(fd_write)         wasi_errno_t fd_write(uint32_t fd, const wasi_iovec_t *iovs, uint32_t n, uint32_t *nwritten);
WASI_IMPORT(fd_read)          wasi_errno_t fd_read(uint32_t fd, const wasi_iovec_t *iovs, uint32_t n, uint32_t *nread);
WASI_IMPORT(fd_seek)          wasi_errno_t fd_seek(uint32_t fd, int64_t delta, uint8_t whence, uint64_t *newoff);
WASI_IMPORT(fd_close)         wasi_errno_t fd_close(uint32_t fd);
WASI_IMPORT(fd_readdir)       wasi_errno_t fd_readdir(uint32_t fd, void *buf, uint32_t buf_len, uint64_t cookie, uint32_t *bufused);
WASI_IMPORT(path_open)        wasi_errno_t path_open(uint32_t dirfd, uint32_t lookupflags,
                                   const char *path, uint32_t path_len, uint16_t oflags,
                                   uint64_t rights_base, uint64_t rights_inheriting,
                                   uint16_t fdflags, uint32_t *opened_fd);
WASI_IMPORT(path_create_directory) wasi_errno_t path_create_directory(uint32_t dirfd, const char *path, uint32_t len);
WASI_IMPORT(path_remove_directory) wasi_errno_t path_remove_directory(uint32_t dirfd, const char *path, uint32_t len);
WASI_IMPORT(path_unlink_file) wasi_errno_t path_unlink_file(uint32_t dirfd, const char *path, uint32_t len);
WASI_IMPORT(proc_exit)        _Noreturn void proc_exit(uint32_t code);

/* ---- tiny helpers (single-exit control flow on purpose; unused ones are not emitted) ---- */
static uint32_t str_len(const char *s) {
    uint32_t n = 0;
    while (s[n]) n++;
    return n;
}

static void print(const char *s) {
    wasi_iovec_t v;
    uint32_t w = 0;
    v.buf = s;
    v.len = str_len(s);
    fd_write(1, &v, 1, &w);
}

static void print_num(uint64_t x) {
    char b[21];
    int i = 20;
    b[i] = 0;
    if (x == 0) { i--; b[i] = '0'; }
    while (x) { i--; b[i] = (char)('0' + (x % 10)); x /= 10; }
    print(&b[i]);
}

static void print_int(int64_t x) {
    if (x < 0) { print("-"); print_num((uint64_t)(-x)); }
    else       { print_num((uint64_t)x); }
}

/* first preopened directory fd, or 0xFFFFFFFF */
static uint32_t find_preopen(void) {
    wasi_prestat_t ps;
    uint32_t result = 0xFFFFFFFFu;
    uint32_t fd = 3;
    int go = 1;
    while (go && fd < 16) {
        if (fd_prestat_get(fd, &ps) != 0) go = 0;
        else if (ps.tag == 0) { result = fd; go = 0; }
        else fd++;
    }
    return result;
}
#endif
