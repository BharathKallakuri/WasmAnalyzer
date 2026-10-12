#include <stdbool.h>

// ====== Type Declarations ======
struct struct_342;
typedef int undef32;
// ====== End of Type Declarations ======

// ====== Function Declarations ======
extern undef32 fd_write(int _arg_0, undef32 *_arg_1, int _arg_2, void *_arg_3);
void _start();
// ====== End of Function Declarations ======

// ====== Type Definitions ======
struct struct_342 {
    char field_343[8] /* at offset: 0 */ ;
};
// ====== End of Type Definitions ======

// ====== Global Declarations ======
// ====== End of Global Declarations ======

// ====== Global Definitions ======
char __notdec_mem0[131072] = {};
static const char __notdec_mem0_0x400[17] = "hello from wasi\n\000";
// ====== End of Global Definitions ======

// ====== Function Definitions ======
void _start() {
    struct struct_342 stack__16;
    undef32 stack__8;
    stack__8 = 1024;
    fd_write(1, &stack__8, 1, (void *)&stack__16.field_343[4]);
    return;
}
// ====== End of Function Definitions ======

