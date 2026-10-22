// ppcdiff-run: --sane
#include "port/types.h"
extern "C" {
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int);
void __OSMaskInterrupts(U32);
extern U8 lbl_80405F14;         // adapter detected flag (its address is handed to the caller)
extern U8* lbl_80405F10;        // pointer to the detected flag
extern void (*lbl_80405F00)(int);   // attach callback of the debugger link
}
// Opens the debugger link (library code built by Metrowerks; Equivalent): hands the caller the address of the
// detected flag, remembers the attach callback, masks the EXI channel 2 interrupts (0x18000) and clears its status register.
extern "C" void fn_801AA754(GP(U8)* out, void* attach)
{
    int ie = OSDisableInterrupts();
    lbl_80405F10 = &lbl_80405F14;
    *out = lbl_80405F10;
    lbl_80405F00 = (void (*)(int))attach;
    __OSMaskInterrupts(0x18000);
    *(volatile U32*)0xCC006828 = 0;
    OSRestoreInterrupts(ie);
}
