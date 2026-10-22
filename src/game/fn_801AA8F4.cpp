#include "port/types.h"
// EXI channel 2 registers (0xCC006828 status/select, 0xCC006834 control; bit 0 = transfer busy).
#define EXI_SR (*(volatile U32*)0xCC006828)
#define EXI_CR (*(volatile U32*)0xCC006834)
extern "C" {
int fn_801AAB58(void*, int, int);             // immediate EXI transfer (buffer, length, write)  // in a1=1
}

// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=12
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=6 PPC_RETSEQ=fn_801AAB58=1/0/1
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=0 PPC_RET=fn_801AAB58=0
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=8 PPC_RET=fn_801AAB58=1
// ppcdiff-plain: off random lengths and MMIO busy bits never terminate; steered runs pin both
// Debugger link: write `len` bytes from data to device address addr (command 0xA0000000 | addr << 8). 1 when every
// transfer succeeded.
extern "C" int fn_801AA8F4(U32 addr, U32* data, int len) {
    PORT_TEMP0(U32, cmd);
    cmd = ((addr << 8) & 0x01FFFC00) | 0xA0000000;
    EXI_SR = (EXI_SR & 0x405) | 0xC0;
    int err = fn_801AAB58(&cmd, 4, 1) == 0;
    while (EXI_CR & 1) {}
    while (len != 0) {
        PORT_TEMP0(U32, w);
        w = *data++;
        err |= fn_801AAB58(&w, 4, 1) == 0;
        while (EXI_CR & 1) {}
        len -= 4;
        if (len < 0) len = 0;
    }
    EXI_SR = EXI_SR & 0x405;
    return err == 0;
}
