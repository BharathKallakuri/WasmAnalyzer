/* TRICKY: sched_yield + proc_exit. _start never returns normally, and NotDec's stack
 * recovery previously logged "Cannot find sp restore" for such a _start. */
#include "wasi_p1.h"

void _start(void) {
    sched_yield();
    print("bye\n");
    proc_exit(3);
}
