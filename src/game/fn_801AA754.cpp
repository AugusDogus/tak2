// ppcdiff-run: --sane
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
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int);
void __OSMaskInterrupts(U32);
extern U8 lbl_80405F14;                     // adapter detected flag (its address is handed to the caller)
extern GP(U8) lbl_80405F10;                 // pointer to the detected flag
extern GFN(void, lbl_80405F00, (int));      // attach callback of the debugger link
}
#ifdef TAK2_HOST
#define EXIRegs ((volatile U32*)0xCC006800)
#else
volatile U32 EXIRegs[16] : 0xCC006800;    // EXI registers: 10 = channel 2 status, 13 = control, 14 = immediate data
#endif
// Opens the debugger link (DBInitComm of OdemuExi2): hands the caller the address of the detected flag, remembers the
// attach callback, masks the EXI channel 2 interrupts (0x18000) and clears its status register.
static inline void Init(void)
{
    __OSMaskInterrupts(0x18000);
    EXIRegs[10] = 0;
}
extern "C" void fn_801AA754(GP(U8)* out, void* attach)
{
    int ie = OSDisableInterrupts();
    lbl_80405F10 = &lbl_80405F14;
    *out = lbl_80405F10;
    lbl_80405F00 = (void (*)(int))attach;
    Init();
    OSRestoreInterrupts(ie);
}
