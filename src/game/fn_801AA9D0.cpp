#include "port/types.h"
// EXI channel 2 registers (0xCC006828 status/select, 0xCC006834 control; bit 0 = transfer busy).
#define EXI_SR (*(volatile U32*)0xCC006828)
#define EXI_CR (*(volatile U32*)0xCC006834)
extern "C" {
int fn_801AAB58(void*, int, int);             // immediate EXI transfer (buffer, length, write)  // in a1=1
}

// ppcdiff-run: PPC_ARGFILL=1 PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=12
// ppcdiff-run: PPC_ARGFILL=1 PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=6 PPC_RETSEQ=fn_801AAB58=1/0/1
// ppcdiff-run: PPC_ARGFILL=1 PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=0 PPC_RET=fn_801AAB58=0
// ppcdiff-run: PPC_ARGFILL=1 PPC_MMIO_CLR=0xCC006834:1 PPC_ARGS=a1=0x1234,a2=0x92000000,a3=8 PPC_RET=fn_801AAB58=1
// ppcdiff-plain: off random lengths and MMIO busy bits never terminate; steered runs pin both
// Debugger link: read `len` bytes from device address addr into data (command 0x20000000 | addr << 8). 1 when every
// transfer succeeded.
extern "C" int fn_801AA9D0(U32 addr, U32* data, int len) {
    struct Buf { U32 w; U32 cmd; };           // the read word sits below the command word, as in the original frame
    PORT_TEMP0(Buf, t);
    t.cmd = ((addr << 8) & 0x01FFFC00) | 0x20000000;
    EXI_SR = (EXI_SR & 0x405) | 0xC0;
    int err = fn_801AAB58(&t.cmd, 4, 1) == 0;
    while (EXI_CR & 1) {}
    while (len != 0) {
        err |= fn_801AAB58(&t.w, 4, 0) == 0;
        while (EXI_CR & 1) {}
        *data++ = t.w;
        len -= 4;
        if (len < 0) len = 0;
    }
    EXI_SR = EXI_SR & 0x405;
    return err == 0;
}
