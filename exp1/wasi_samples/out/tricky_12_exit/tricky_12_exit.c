#include <stdbool.h>

// ====== Type Declarations ======
struct struct_1094;
typedef int undef32;
// ====== End of Type Declarations ======

// ====== Function Declarations ======
extern undef32 sched_yield();
extern void proc_exit(int _arg_0);
extern undef32 fd_write(int _arg_0, undef32 *_arg_1, int _arg_2, undef32 *_arg_3);
void _start();
static void print(undef32 _arg_0);
static undef32 str_len(undef32 _arg_0);
// ====== End of Function Declarations ======

// ====== Type Definitions ======
struct struct_1094 {
    undef32 field_1095 /* at offset: -8 */ ;
    undef32 field_1096 /* at offset: -4 */ ;
};
// ====== End of Type Definitions ======

// ====== Global Declarations ======
// ====== End of Global Declarations ======

// ====== Global Definitions ======
char __notdec_mem0[131072] = {};
static const char __notdec_mem0_0x400[5] = "bye\n\000";
// ====== End of Global Definitions ======

// ====== Function Definitions ======
void _start() {
    sched_yield();
    print(1024);
    proc_exit(3);
}
static void print(undef32 _arg_0) {
    undef32 stack__20;
    undef32 stack__16;
    stack__20 = 0;
    stack__16 = _arg_0;
    str_len(_arg_0);
    fd_write(1, &stack__16, 1, &stack__20);
    return;
}
static undef32 str_len(undef32 _arg_0) {
    struct struct_1094 stack;
    undef32 storemerge;
    stack.field_1096 = _arg_0;
    storemerge = 0;
    while (1)
        {
            stack.field_1095 = storemerge;
            if (*(char *)((unsigned int)stack.field_1096 + (unsigned int)storemerge) != 0)
                break;
            storemerge = storemerge + 1;
        }
    return storemerge;
}
// ====== End of Function Definitions ======

