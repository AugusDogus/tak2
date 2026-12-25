// ppcdiff-plain: off the transfers wait for bit 0 of the EXI control register to clear, which only hardware does; the runs model it with PPC_MMIO_CLR
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=1
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RETSEQ=fn_801AAB58=0/1
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RETSEQ=fn_801AAB58=1/0
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=0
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
#pragma bool off        // the library was C: ! gives an int, not a C++ bool
#endif
extern "C" int fn_801AAB58(void* buf, int n, U32 write);     // in a1=1 out a1=1   immediate EXI transfer (DBGEXIImm)
#ifdef TAK2_HOST
#define EXIRegs ((volatile U32*)0xCC006800)
#else
volatile U32 EXIRegs[16] : 0xCC006800;    // EXI registers: 10 = channel 2 status, 13 = control, 14 = immediate data
#endif
static inline int Select(U32 dev)
{
    U32 v = EXIRegs[10];
    v &= 0x405;
    v |= 0x80 | (dev << 4);
    EXIRegs[10] = v;
    return 1;
}
static inline int Deselect(void)
{
    EXIRegs[10] = EXIRegs[10] & 0x405;
    return 1;
}
static inline int Sync(void)
{
    while (EXIRegs[13] & 1)
        ;
    return 1;
}
// Debugger link: reads the adapter's 32-bit status word into out (DBGReadStatus of OdemuExi2): select, write the 2-byte
// command 0x4000, read 4 bytes, deselect. Returns 1 when both transfers succeeded.
extern "C" int fn_801AA848(void* out)
{
    int fail = 0;
    PORT_TEMP0(U32, cmd);
    Select(4);
    cmd = 0x40000000;
    fail |= !fn_801AAB58(&cmd, 2, 1);
    fail |= !Sync();
    fail |= !fn_801AAB58(out, 4, 0);
    fail |= !Sync();
    fail |= !Deselect();
    return !fail;
}
