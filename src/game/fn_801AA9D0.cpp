// ppcdiff-run: PPC_ARGFILL=1 PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=12
// ppcdiff-run: PPC_ARGFILL=1 PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=6 PPC_RETSEQ=fn_801AAB58=1/0/1
// ppcdiff-run: PPC_ARGFILL=1 PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=0 PPC_RET=fn_801AAB58=0
// ppcdiff-run: PPC_ARGFILL=1 PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=8 PPC_RET=fn_801AAB58=1
// ppcdiff-plain: off random lengths and MMIO busy bits never terminate; steered runs pin both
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
// Debugger link: reads len bytes (whole words) from device address addr into buf (DBGRead of OdemuExi2, command
// 0x20000000 | addr << 8). Returns 1 when every transfer succeeded.
extern "C" int fn_801AA9D0(U32 addr, void* buf, int len)
{
    int fail = 0;
    U32* p = (U32*)buf;
    PORT_TEMP0(U32, cmd);
    PORT_TEMP0(U32, w);
    Select(4);
    cmd = ((addr & 0x1fffc) << 8) | 0x20000000;
    fail |= !fn_801AAB58(&cmd, 4, 1);
    fail |= !Sync();
    while (len != 0) {
        fail |= !fn_801AAB58(&w, 4, 0);
        fail |= !Sync();
        *p++ = w;
        len -= 4;
        if (len < 0) len = 0;
    }
    fail |= !Deselect();
    return !fail;
}
