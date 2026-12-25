// ppcdiff-run: --sane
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
void __OSMaskInterrupts(U32);
void __OSUnmaskInterrupts(U32);
void __OSSetInterruptHandler(int, void (*)(short, void*));
void fn_801AA7CC(short irq, void* ctx);     // debugger adapter interrupt handler
void fn_801AA80C(void);                     // debugger adapter: adapter attached callback
extern GFN(void, lbl_80405F04, (short, void*));   // interrupt callback of the debugger link (called with irq, ctx)
}
// Installs the debugger adapter interrupt (library code built by Metrowerks; Equivalent): masks the EXI channel 2
// interrupts and the external interrupt 0x40, sets the callback and the handler of interrupt 25, unmasks 0x40.
extern "C" void fn_801AA700(void)
{
    __OSMaskInterrupts(0x18000);
    __OSMaskInterrupts(0x40);
    lbl_80405F04 = (void (*)(short, void*))fn_801AA80C;   // ignores both arguments
    __OSSetInterruptHandler(25, fn_801AA7CC);
    __OSUnmaskInterrupts(0x40);
}
