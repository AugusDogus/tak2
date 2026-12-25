// ppcdiff-run: --sane PPC_POKE=0x80405F04=0
// ppcdiff-run: --sane PPC_POKE=0x80405F04=0x80123456
// Library code built by Metrowerks: matches with mwcc GC/1.2.5n and cflags_base, never with ProDG.
#ifdef TAK2_HOST
#include "port/types.h"
#else
typedef unsigned char U8;
typedef int S32;
typedef unsigned int U32;
#define GFN(R, name, args) R (*name) args
#endif
extern "C" {
extern GFN(void, lbl_80405F04, (short, void*));   // interrupt callback of the debugger link (guest function address)
}
// Debugger adapter interrupt handler (library code built by Metrowerks; Equivalent): acknowledges the external
// interrupt (PI_INTSR bit 0x1000) and runs the callback if one is set.
#ifdef TAK2_HOST
#define PIRegs ((volatile U32*)0xCC003000)
#else
volatile U32 PIRegs[12] : 0xCC003000;     // processor interface registers
#endif
extern "C" void fn_801AA7CC(int irq, void* ctx)
{
    PIRegs[0] = 0x1000;
    if (lbl_80405F04) lbl_80405F04(irq, ctx);   // the original passes both on
}
