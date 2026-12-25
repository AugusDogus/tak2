#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Busy { S32 a, b, flag; };
extern "C" {
extern GP(Busy) gEngine;
extern const F32 lbl_8034DDF0[];
void fn_801BC184(float);                // wait
}

// Clear the busy flag, wait, then mark the memory card screen as done.
extern "C" void fn_80049440(char* w) {
    gEngine->flag = 0;
    fn_801BC184(lbl_8034DDF0[0]);
    F(int, w, 0x469f0) = 1;
}
