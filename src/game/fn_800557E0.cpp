#include "port/types.h"
extern "C" {
extern S32 lbl_80404F00;
extern S32 lbl_80404F44;
extern GP(char) lbl_80404F48;              // streaming thread stack
void fn_801BBAA8(int);
void MemDebugStub(void*);
}

// Streaming state reset; allocates the streaming thread's stack on first use.
extern "C" void* fn_800557E0(void* p) {
    lbl_80404F44 = 0;
    lbl_80404F00 = 0;
    if (!lbl_80404F48) {
        fn_801BBAA8(0x20);
        lbl_80404F48 = new char[0x2000];
        MemDebugStub(lbl_80404F48);
    }
    return p;
}
