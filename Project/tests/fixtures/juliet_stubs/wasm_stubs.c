#include <stddef.h>

typedef struct FILE FILE;

static char dummy_stdin_buf = 0;
FILE *stdin = (FILE*)&dummy_stdin_buf;
FILE *stdout = (FILE*)&dummy_stdin_buf;
FILE *stderr = (FILE*)&dummy_stdin_buf;

static char dummy_env_val[] = "42";

__attribute__((export_name("getenv")))
char *getenv(const char *name) {
    (void)name;
    return dummy_env_val;
}

__attribute__((export_name("fgets")))
char *fgets(char *str, int num, FILE *stream) {
    (void)stream;
    if (num > 0) {
        str[0] = '5';
        str[1] = '\0';
    }
    return str;
}

__attribute__((export_name("read")))
long read(int fd, void *buf, size_t count) {
    (void)fd;
    if (buf && count > 0) {
        ((char *)buf)[0] = '5';
        if (count > 1) ((char *)buf)[1] = '\0';
        return 1;
    }
    return 0;
}

__attribute__((export_name("recv")))
long recv(int sockfd, void *buf, size_t len, int flags) {
    (void)sockfd;
    (void)flags;
    if (buf && len > 0) {
        ((char *)buf)[0] = '5';
        if (len > 1) ((char *)buf)[1] = '\0';
        return 1;
    }
    return 0;
}

__attribute__((export_name("fscanf")))
int fscanf(FILE *stream, const char *fmt, ...) {
    (void)stream;
    (void)fmt;
    return 1;
}

__attribute__((export_name("scanf")))
int scanf(const char *fmt, ...) {
    (void)fmt;
    return 1;
}

__attribute__((export_name("sscanf")))
int sscanf(const char *str, const char *fmt, ...) {
    (void)str;
    (void)fmt;
    return 1;
}

__attribute__((export_name("exit")))
void exit(int status) {
    (void)status;
    while (1) {}
}

__attribute__((export_name("fclose")))
int fclose(FILE *stream) {
    (void)stream;
    return 0;
}

__attribute__((export_name("malloc")))
void *malloc(size_t size) {
    static unsigned char heap_buf[4096];
    static size_t heap_off = 0;
    if (size > sizeof(heap_buf) - heap_off) return NULL;
    void *ptr = &heap_buf[heap_off];
    heap_off += (size + 7) & ~((size_t)7);
    return ptr;
}

__attribute__((export_name("free")))
void free(void *ptr) {
    (void)ptr;
}

__attribute__((export_name("system")))
int system(const char *command) {
    (void)command;
    return 0;
}

__attribute__((export_name("popen")))
FILE *popen(const char *command, const char *type) {
    (void)command;
    (void)type;
    return (FILE *)&dummy_stdin_buf;
}

__attribute__((export_name("fopen")))
FILE *fopen(const char *pathname, const char *mode) {
    (void)pathname;
    (void)mode;
    return (FILE *)&dummy_stdin_buf;
}

__attribute__((export_name("open")))
int open(const char *pathname, int flags, ...) {
    (void)pathname;
    (void)flags;
    return 3;
}

__attribute__((export_name("strstr")))
char *strstr(const char *haystack, const char *needle) {
    (void)haystack;
    (void)needle;
    return NULL;
}

__attribute__((export_name("strchr")))
char *strchr(const char *s, int c) {
    (void)s;
    (void)c;
    return NULL;
}

__attribute__((export_name("printf")))
int printf(const char *fmt, ...) {
    (void)fmt;
    return 1;
}

__attribute__((export_name("snprintf")))
int snprintf(char *str, size_t size, const char *fmt, ...) {
    (void)str;
    (void)size;
    (void)fmt;
    return 1;
}

__attribute__((export_name("atoi")))
int atoi(const char *str) {
    int res = 0;
    if (!str) return 0;
    while (*str >= '0' && *str <= '9') {
        res = res * 10 + (*str - '0');
        str++;
    }
    return res;
}

__attribute__((export_name("strlen")))
size_t strlen(const char *str) {
    size_t len = 0;
    if (!str) return 0;
    while (*str++) len++;
    return len;
}

__attribute__((export_name("strcpy")))
char *strcpy(char *dest, const char *src) {
    char *d = dest;
    while ((*d++ = *src++));
    return dest;
}

__attribute__((export_name("strncpy")))
char *strncpy(char *dest, const char *src, size_t n) {
    size_t i = 0;
    for (; i < n && src[i] != '\0'; i++)
        dest[i] = src[i];
    for (; i < n; i++)
        dest[i] = '\0';
    return dest;
}

__attribute__((export_name("strcat")))
char *strcat(char *dest, const char *src) {
    char *d = dest;
    while (*d) d++;
    while ((*d++ = *src++));
    return dest;
}

__attribute__((export_name("strncat")))
char *strncat(char *dest, const char *src, size_t n) {
    char *d = dest;
    while (*d) d++;
    while (n-- && (*d++ = *src++));
    *d = '\0';
    return dest;
}

__attribute__((export_name("memset")))
void *memset(void *ptr, int value, size_t num) {
    unsigned char *p = (unsigned char *)ptr;
    while (num--) *p++ = (unsigned char)value;
    return ptr;
}

__attribute__((export_name("memcpy")))
void *memcpy(void *dest, const void *src, size_t n) {
    char *d = (char *)dest;
    const char *s = (const char *)src;
    while (n--) *d++ = *s++;
    return dest;
}

__attribute__((export_name("printLine")))
void printLine(const char *str) {
    (void)str;
}

__attribute__((export_name("printIntLine")))
void printIntLine(int intNumber) {
    (void)intNumber;
}

__attribute__((export_name("printHexCharLine")))
void printHexCharLine(char charHex) {
    (void)charHex;
}

__attribute__((export_name("printFloatLine")))
void printFloatLine(float floatNumber) {
    (void)floatNumber;
}

__attribute__((export_name("printShortLine")))
void printShortLine(short shortNumber) {
    (void)shortNumber;
}

__attribute__((export_name("time")))
long time(long *timer) {
    (void)timer;
    return 123456789;
}

__attribute__((export_name("srand")))
void srand(unsigned int seed) {
    (void)seed;
}

__attribute__((export_name("rand")))
int rand(void) {
    return 42;
}

const int GLOBAL_CONST_TRUE = 1;
const int GLOBAL_CONST_FALSE = 0;
const int GLOBAL_CONST_FIVE = 5;

int globalTrue = 1;
int globalFalse = 0;
int globalFive = 5;

int globalReturnsTrue(void) {
    return 1;
}

int globalReturnsFalse(void) {
    return 0;
}

int globalReturnsTrueOrFalse(void) {
    return 1;
}
