// ppcdiff-run: --sane PPC_POKE=0x80405F08=0x10000 PPC_ARGS=a3=5
// ppcdiff-run: --sane PPC_POKE=0x80405F08=0 PPC_ARGS=a3=8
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
int fn_801AA9D0(U32 addr, void* buf, int n);    // debugger link: read from the adapter
extern U32 lbl_80405F08;        // debugger adapter id word
extern S32 lbl_80405F0C;        // debugger adapter present (bytes waiting)
extern U8 lbl_80405F14;         // adapter detected this call
}
// Reads the waiting message of n bytes (rounded up to words) from the debugger adapter (DBRead of OdemuExi2): the
// buffer is 0x1e000, or 0x1f000 when id bit 16 is set; the message is then marked as taken. Returns 0.
extern "C" int fn_801AA5D8(U8* buf, int n)
{
    int ie = OSDisableInterrupts();
    U32 base = (lbl_80405F08 & 0x10000) ? 0x1000 : 0;
    fn_801AA9D0(base + 0x1e000, buf, (n + 3) & ~3);
    lbl_80405F0C = 0;
    lbl_80405F14 = 0;
    OSRestoreInterrupts(ie);
    return 0;
}
