// ppcdiff-plain: off the transfers wait for bit 0 of the EXI control register to clear, which only hardware does; the runs model it with PPC_MMIO_CLR
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=1
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RETSEQ=fn_801AAB58=0/1
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RETSEQ=fn_801AAB58=1/0
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=0
#include "port/types.h"
extern "C" int fn_801AAB58(U8* buf, int n, U32 write);     // in a1=1 out a1=1   immediate EXI transfer
// EXI channel 2 (the debugger adapter port): channel status register and control register.
#define EXI2_CSR (*(volatile U32*)0xCC006828)
#define EXI2_CR (*(volatile U32*)0xCC006834)
// Debugger EXI link: reads one 32-bit word into buf. The adapter is selected (CSR: keep the interrupt bits 0x405,
// clock 32 MHz / device 0 = 0xc0), the command 0x60000000 is written (2 bytes), the 4 data bytes are read, each
// transfer waited for, and the adapter deselected. Returns 1 when both transfers succeeded.
// (Library code built by Metrowerks: the prologue order and the cntlzw tests are not ProDG's; Equivalent.)
extern "C" int fn_801AAAAC(U8* buf)
{
    U32 cmd = 0x60000000;
    EXI2_CSR = (EXI2_CSR & 0x405) | 0xc0;
    int fail = fn_801AAB58((U8*)&cmd, 2, 1) == 0;
    while (EXI2_CR & 1) {}
    fail |= fn_801AAB58(buf, 4, 0) == 0;
    while (EXI2_CR & 1) {}
    EXI2_CSR = EXI2_CSR & 0x405;
    return fail == 0;
}
