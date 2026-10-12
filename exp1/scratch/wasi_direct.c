#include <stdint.h>

#define WASI(n) __attribute__((import_module("wasi_snapshot_preview1"), import_name(#n)))

/* ---- WASI structures (layouts from the preview1 spec) ---- */
typedef struct { const void *buf; uint32_t len; } iovec_t;      /* ciovec / iovec */
typedef struct { uint8_t tag; uint32_t dir_name_len; } prestat_t;

/* ---- WASI imports ---- */
WASI(fd_prestat_get)     uint16_t fd_prestat_get(uint32_t fd, prestat_t *out);
WASI(fd_prestat_dir_name)uint16_t fd_prestat_dir_name(uint32_t fd, char *path, uint32_t len);
WASI(environ_sizes_get)  uint16_t environ_sizes_get(uint32_t *count, uint32_t *buf_size);
WASI(environ_get)        uint16_t environ_get(char **environ, char *buf);
WASI(random_get)         uint16_t random_get(void *buf, uint32_t len);
WASI(clock_time_get)     uint16_t clock_time_get(uint32_t id, uint64_t precision, uint64_t *out);
WASI(path_open)          uint16_t path_open(uint32_t dirfd, uint32_t dirflags,
                                            const char *path, uint32_t path_len,
                                            uint16_t oflags,
                                            uint64_t rights_base, uint64_t rights_inheriting,
                                            uint16_t fdflags, uint32_t *opened_fd);
WASI(fd_write)           uint16_t fd_write(uint32_t fd, const iovec_t *iovs, uint32_t n, uint32_t *nw);
WASI(fd_read)            uint16_t fd_read(uint32_t fd, const iovec_t *iovs, uint32_t n, uint32_t *nr);
WASI(fd_seek)            uint16_t fd_seek(uint32_t fd, int64_t delta, uint8_t whence, uint64_t *newoff);
WASI(fd_close)           uint16_t fd_close(uint32_t fd);
WASI(proc_exit)          _Noreturn void proc_exit(uint32_t code);

/* ---- constants ---- */
#define RIGHT_FD_READ   (1ULL << 1)
#define RIGHT_FD_SEEK   (1ULL << 2)
#define RIGHT_FD_WRITE  (1ULL << 6)
#define O_CREAT 1
#define O_TRUNC 8
#define SEEK_SET_ 0
#define CLOCK_MONOTONIC 1
#define STDOUT 1

/* ---- tiny helpers ---- */
static uint32_t str_len(const char *s) { uint32_t n = 0; while (s[n]) n++; return n; }

static void print(const char *s) {
    iovec_t v; uint32_t w;
    v.buf = s; v.len = str_len(s);
    fd_write(STDOUT, &v, 1, &w);
}

static void print_num(uint64_t x) {
    char b[21]; int i = 20;
    b[i] = 0;
    if (!x) b[--i] = '0';
    while (x) { b[--i] = '0' + (char)(x % 10); x /= 10; }
    print(&b[i]);
}

/* ---- a record we write to a file and read back ---- */
typedef struct {
    uint32_t magic;
    uint32_t version;
    uint64_t timestamp;
    uint8_t  rnd[8];
    uint32_t checksum;
} Record;

static uint32_t checksum(const Record *r) {
    uint32_t s = r->magic ^ r->version ^ (uint32_t)r->timestamp;
    for (int i = 0; i < 8; i++) s = s * 31 + r->rnd[i];
    return s;
}

static void record_fill(Record *r) {
    uint64_t t = 0;
    r->magic = 0x4E444543;               /* "NDEC" */
    r->version = 1;
    clock_time_get(CLOCK_MONOTONIC, 1000, &t);
    r->timestamp = t;
    random_get(r->rnd, sizeof(r->rnd));
    r->checksum = checksum(r);
}

static int record_valid(const Record *r) {
    return r->magic == 0x4E444543 && r->checksum == checksum(r);
}

/* ---- WASI-driven steps ---- */
static uint32_t find_preopen(void) {
    prestat_t ps;
    for (uint32_t fd = 3; fd < 16; fd++) {
        if (fd_prestat_get(fd, &ps) != 0) break;
        if (ps.tag == 0) {                       /* 0 = directory */
            char name[64];
            if (ps.dir_name_len < sizeof(name)) {
                fd_prestat_dir_name(fd, name, ps.dir_name_len);
                name[ps.dir_name_len] = 0;
                print("preopen fd="); print_num(fd);
                print(" path=");      print(name); print("\n");
            }
            return fd;
        }
    }
    return 0xFFFFFFFF;
}

static void show_env(void) {
    uint32_t count = 0, size = 0;
    static char *envp[32];
    static char  envbuf[1024];
    if (environ_sizes_get(&count, &size) != 0) return;
    print("env vars="); print_num(count); print("\n");
    if (count > 32 || size > sizeof(envbuf)) return;
    environ_get(envp, envbuf);
    for (uint32_t i = 0; i < count && i < 3; i++) { print("  "); print(envp[i]); print("\n"); }
}

static int roundtrip(uint32_t dirfd) {
    Record out, in;
    iovec_t v; uint32_t n, fd; uint64_t off;
    const char *path = "notdec_test.bin";

    record_fill(&out);

    if (path_open(dirfd, 0, path, str_len(path), O_CREAT | O_TRUNC,
                  RIGHT_FD_READ | RIGHT_FD_WRITE | RIGHT_FD_SEEK, 0, 0, &fd) != 0)
        return -1;

    v.buf = &out; v.len = sizeof(out);
    if (fd_write(fd, &v, 1, &n) != 0 || n != sizeof(out)) return -2;

    fd_seek(fd, 0, SEEK_SET_, &off);

    v.buf = &in; v.len = sizeof(in);
    if (fd_read(fd, &v, 1, &n) != 0 || n != sizeof(in)) return -3;

    fd_close(fd);
    return record_valid(&in) ? 0 : -4;
}

void _start(void) {
    uint32_t dirfd;
    int rc;

    print("== NotDec WASI test ==\n");
    show_env();

    dirfd = find_preopen();
    if (dirfd == 0xFFFFFFFF) { print("no preopened dir (use --dir=.)\n"); proc_exit(2); }

    rc = roundtrip(dirfd);
    print("roundtrip result="); print_num((uint64_t)(int64_t)rc); print("\n");
    proc_exit(rc == 0 ? 0 : 1);
}
