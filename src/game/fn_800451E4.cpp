#include "port/types.h"
extern "C" {
extern GP(void) gEngine;
void fn_801AC9C4(void*, S32*);  // in a2=3
}

// Hard reset request; never returns.
extern "C" void fn_800451E4(void) {
    void* sys = gEngine;
    S32 args[3];
    args[0] = 1;
    args[1] = 0;
    args[2] = 1;
    fn_801AC9C4(sys, args);
    for (;;)
        ;
}
