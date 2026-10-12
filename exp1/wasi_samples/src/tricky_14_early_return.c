/* TRICKY: `return` from inside a loop (multi-exit loop). This shape made the Phoenix
 * structuring step abort with "Can't collapse edge!" in an earlier experiment. */
#include "wasi_p1.h"

static int first_negative(const int *v, int n) {
    int i;
    for (i = 0; i < n; i++) {
        if (v[i] < 0) return i;
    }
    return -1;
}

void _start(void) {
    int data[5];
    data[0] = 3; data[1] = 7; data[2] = -1; data[3] = 4; data[4] = -9;
    print("first negative at index "); print_int(first_negative(data, 5)); print("\n");
}
