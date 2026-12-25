// ppcdiff-plain: off the transfer waits for bit 0 of the EXI control register to clear, which only hardware does; the runs model it with PPC_MMIO_CLR (the bit reads as 0)
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=1,a3=1
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=2,a3=1
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=4,a3=1
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=4,a3=0
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=3,a3=0
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=1,a3=0
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=0,a3=1
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=0,a3=0
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=9,a3=1
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=9,a3=0
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=17,a3=1
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=17,a3=0
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a2=8,a3=2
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
#ifdef TAK2_HOST
#define EXIRegs ((volatile U32*)0xCC006800)
#else
volatile U32 EXIRegs[16] : 0xCC006800;    // EXI registers: 10 = channel 2 status, 13 = control, 14 = immediate data
#endif
static inline int Sync(void)
{
    while (EXIRegs[13] & 1)
        ;
    return 1;
}
// PowerPC shifts take the count modulo 64 and give 0 from 32 on; the host needs that spelled out for n > 4.
#ifdef TAK2_HOST
static inline U32 SLW(U32 v, U32 sh) { sh &= 0x3f; return sh > 31 ? 0 : v << sh; }
static inline U32 SRW(U32 v, U32 sh) { sh &= 0x3f; return sh > 31 ? 0 : v >> sh; }
#else
#define SLW(v, sh) ((v) << (sh))
#define SRW(v, sh) ((v) >> (sh))
#endif
// Immediate EXI transfer of n bytes with the debugger port (DBGEXIImm of OdemuExi2): a write packs the bytes
// big-endian into the data register, the transfer is started (length, direction, start bit) and waited for; a read
// then unpacks the data register. Returns 1.
extern "C" int fn_801AAB58(void* buf, int n, U32 write)
{
    U8* p;
    U32 w;
    long i;
    if (write) {
        p = (U8*)buf;
        w = 0;
        for (i = 0; i < n; i++) {
            U8* q = (U8*)buf + i;
            w |= SLW(*q, (3 - i) << 3);
        }
        EXIRegs[14] = w;
    }
    EXIRegs[13] = 1 | write << 2 | (n - 1) << 4;
    Sync();
    if (!write) {
        w = EXIRegs[14];
        p = (U8*)buf;
        for (i = 0; i < n; i++) {
            *p++ = (U8)SRW(w, (3 - i) << 3);
        }
    }
    return 1;
}
