/*
 * posix_demo.c
 *
 * Deliberately uses low-level POSIX calls (not stdio) so that clang's
 * LLVM IR output shows *direct* external `declare`s for open/read/write/close,
 * with no libc wrapper layer in between.
 *
 * Build (native, to see LLVM IR):
 *   clang -S -emit-llvm -O0 posix_demo.c -o posix_demo.ll
 *
 * Look inside posix_demo.ll for:
 *   declare i32 @open(i8*, i32, ...)
 *   declare i64 @read(i32, i8*, i64)
 *   declare i64 @write(i32, i8*, i64)
 *   declare i32 @close(i32)
 * and `call` sites to each from @main. None of these have a body in this .ll —
 * that's the point: they're resolved later, at link time, against libc.
 */

#include <fcntl.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        const char *usage = "usage: posix_demo <file>\n";
        write(2, usage, 26);
        return 1;
    }

    /* SOURCE: reading from a file the caller names on the command line */
    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        const char *err = "open failed\n";
        write(2, err, 12);
        return 1;
    }

    char buf[256];
    long n = read(fd, buf, sizeof(buf));
    close(fd);

    if (n <= 0) {
        return 0;
    }

    /* SINK: the bytes we just read from disk flow straight out to stdout,
     * unmodified -- this is the taint-relevant source-to-sink path. */
    write(1, buf, (unsigned long)n);

    return 0;
}
