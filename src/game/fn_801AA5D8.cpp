// ppcdiff-run: --sane PPC_POKE=0x80405F08=0x10000 PPC_ARGS=a3=5
// ppcdiff-run: --sane PPC_POKE=0x80405F08=0 PPC_ARGS=a3=8
#include "port/types.h"
extern "C" {
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int);
int fn_801AA9D0(U32 cmd, U8* buf, int n);    // debugger EXI link write (cmd 0xA0000000 | address)
extern U32 lbl_80405F08;        // debugger adapter id word
extern S32 lbl_80405F0C;        // debugger adapter present
extern U8 lbl_80405F14;         // adapter detected this call
}
// Sends a message of n bytes (rounded up to words) to the debugger adapter (library code built by Metrowerks;
// Equivalent): the target address is 0x18000 (0x19000 for the adapter kind flagged by id bit 16), and the adapter
// is marked absent afterwards. Returns 0.
extern "C" int fn_801AA5D8(U8* buf, int n)
{
    int ie = OSDisableInterrupts();
    int base = (lbl_80405F08 & 0x10000) ? 0x1000 : 0;
    fn_801AA9D0(base + 0x20000 - 0x2000, buf, (n + 3) & ~3);
    lbl_80405F0C = 0;
    lbl_80405F14 = 0;
    OSRestoreInterrupts(ie);
    return 0;
}
