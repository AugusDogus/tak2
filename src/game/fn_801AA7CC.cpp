#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=0x80405F04=0
// ppcdiff-run: --sane PPC_POKE=0x80405F04=0x80123456
extern "C" {
extern GFN(void, lbl_80405F04, (short, void*));   // interrupt callback of the debugger link (guest function address)
}
// Debugger adapter interrupt handler (library code built by Metrowerks; Equivalent): acknowledges the external
// interrupt (PI_INTSR bit 0x1000) and runs the callback if one is set.
extern "C" void fn_801AA7CC(short irq, void* ctx)
{
    GFN(void, cb, (short, void*)) = lbl_80405F04;
    *(volatile U32*)0xCC003000 = 0x1000;
    if (cb != 0) cb(irq, ctx);   // the original passes both on (extsh r3; r4 untouched)
}
