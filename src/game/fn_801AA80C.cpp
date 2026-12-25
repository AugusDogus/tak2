// ppcdiff-run: --sane PPC_POKE=0x80405F00=0
// ppcdiff-run: --sane PPC_POKE=0x80405F00=0x80123456
// Library code built by Metrowerks: matches with mwcc GC/1.2.5n and cflags_base, never with ProDG.
#ifdef TAK2_HOST
#include "port/types.h"
#else
typedef unsigned char U8;
typedef int S32;
typedef unsigned int U32;
#define GP(T) T*
#define GFN(R, name, args) R (*name) args
#define PORT_TEMP0(T, name) T name
#endif
extern "C" {
extern GFN(void, lbl_80405F00, (int));      // attach callback of the debugger link
extern U8 lbl_80405F14;                     // adapter detected flag
}
// Debugger adapter attached (MWCallback of OdemuExi2): sets the detected flag and calls the attach callback with 0
// if one is set.
extern "C" void fn_801AA80C(void)
{
    lbl_80405F14 = 1;
    if (lbl_80405F00) lbl_80405F00(0);
}
