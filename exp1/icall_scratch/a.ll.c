#include <stdbool.h>

// ====== Type Declarations ======
struct struct_2231;
struct struct_2234;
struct struct_2237;
struct struct_2240;
typedef int undef32;
// ====== End of Type Declarations ======

// ====== Function Declarations ======
static undef32 add(undef32 _arg_0, undef32 _arg_1);
static undef32 sub(undef32 _arg_0, undef32 _arg_1);
static int mul(int _arg_0, int _arg_1);
static unsigned int div(unsigned int _arg_0, unsigned int _arg_1);
static int compute(int _arg_0, int _arg_1, int _arg_2);
static undef32 __original_main();
undef32 main(int _arg_0, char **_arg_1);
extern void *memcpy(void *destination, void *const source, unsigned long num);
// ====== End of Function Declarations ======

// ====== Type Definitions ======
struct struct_2231 {
    int field_2232 /* at offset: -8 */ ;
    int field_2233 /* at offset: -4 */ ;
};
struct struct_2234 {
    undef32 field_2235 /* at offset: -8 */ ;
    undef32 field_2236 /* at offset: -4 */ ;
};
struct struct_2237 {
    unsigned int field_2238 /* at offset: -8 */ ;
    unsigned int field_2239 /* at offset: -4 */ ;
};
struct struct_2240 {
    undef32 field_2241 /* at offset: -8 */ ;
    undef32 field_2242 /* at offset: -4 */ ;
};
// ====== End of Type Definitions ======

// ====== Global Declarations ======
// ====== End of Global Declarations ======

// ====== Global Definitions ======
char __notdec_mem0[131072] = {};
static const char __notdec_mem0_0x400[16] = "\001\000\000\000\002\000\000\000\003\000\000\000\004\000\000\000";
void (*table_0[5])(void) = {(void (*)(void))0, (void (*)(void))&add, (void (*)(void))&sub, (void (*)(void))&mul, (void (*)(void))&div};
// ====== End of Global Definitions ======

// ====== Function Definitions ======
static undef32 add(undef32 _arg_0, undef32 _arg_1) {
    struct struct_2240 stack;
    stack.field_2242 = _arg_0;
    stack.field_2241 = _arg_1;
    return stack.field_2242 + _arg_1;
}
static undef32 sub(undef32 _arg_0, undef32 _arg_1) {
    struct struct_2234 stack;
    stack.field_2236 = _arg_0;
    stack.field_2235 = _arg_1;
    return stack.field_2236 - _arg_1;
}
static int mul(int _arg_0, int _arg_1) {
    struct struct_2231 stack;
    stack.field_2233 = _arg_0;
    stack.field_2232 = _arg_1;
    return stack.field_2233 * _arg_1;
}
static unsigned int div(unsigned int _arg_0, unsigned int _arg_1) {
    struct struct_2237 stack;
    stack.field_2239 = _arg_0;
    stack.field_2238 = _arg_1;
    if (_arg_1 != 0) {
        return stack.field_2239 / _arg_1;
    }
    return (unsigned int)0;
}
static int compute(int _arg_0, int _arg_1, int _arg_2) {
    undef32 stack__32[4];
    void (*callind_funcptr19)(void);
    memcpy((void *)&stack__32, (void *const)1024, (unsigned long)16ULL);
    if ((unsigned int)_arg_0 <= 3) {
        callind_funcptr19 = table_0[stack__32[_arg_0]];
        return (int)((int (*)(int, int))callind_funcptr19)(_arg_1, _arg_2);
    }
    return -1;
}
static undef32 __original_main() {
    compute(0, 10, 11);
    return 0;
}
undef32 main(int _arg_0, char **_arg_1) {
    return __original_main();
}
// ====== End of Function Definitions ======

