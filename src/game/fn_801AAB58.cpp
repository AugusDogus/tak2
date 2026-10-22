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
#include "port/types.h"
// EXI channel 2 (the debugger adapter port): control register and immediate data register.
#define EXI2_CR (*(volatile U32*)0xCC006834)
#define EXI2_DATA (*(volatile U32*)0xCC006838)
// PowerPC slw / srw: the shift count is taken modulo 64, counts of 32 and more give 0.
static inline U32 Slw(U32 x, int sh)
{
    sh &= 0x3f;
    return sh > 31 ? 0 : x << sh;
}
static inline U32 Srw(U32 x, int sh)
{
    sh &= 0x3f;
    return sh > 31 ? 0 : x >> sh;
}
// Immediate EXI transfer of n bytes (1..4) on the debugger port: a write (write != 0) packs the bytes big-endian
// into the data register first; the transfer is started (length, direction, start bit) and waited for; a read then
// unpacks the data register into buf. Always returns 1. (Library code: built by Metrowerks, loops unrolled by 8.)
extern "C" int fn_801AAB58(U8* buf, int n, U32 write)
{
    if (write != 0) {
        U32 w = 0;
        for (int i = 0; i < n; i++)
            w |= Slw(buf[i], (3 - i) * 8);
        EXI2_DATA = w;
    }
    EXI2_CR = ((U32)(n - 1) << 4) | (write << 2) | 1;
    while (EXI2_CR & 1)
        ;
    if (write == 0) {
        U32 w = EXI2_DATA;
        for (int i = 0; i < n; i++)
            buf[i] = (U8)Srw(w, (3 - i) * 8);
    }
    return 1;
}
