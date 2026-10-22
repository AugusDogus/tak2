// ppcdiff-run: --sane PPC_POKE=0x80405F00=0
// ppcdiff-run: --sane PPC_POKE=0x80405F00=0x80123456
#include "port/types.h"
extern "C" {
extern void (*lbl_80405F00)(int);           // debugger link mode / attach callback
extern U8 lbl_80405F14;                     // adapter detected flag
}
// Debugger adapter attached (library code built by Metrowerks; Equivalent): sets the detected flag and calls the
// attach callback with 0 if one is set.
extern "C" void fn_801AA80C(void)
{
    void (*cb)(int) = lbl_80405F00;
    lbl_80405F14 = 1;
    if (cb != 0) cb(0);
}
