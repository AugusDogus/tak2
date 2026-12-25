// ppcdiff-plain: off the transfers wait for bit 0 of the EXI control register and for the adapter's status word, which only hardware provides; the runs model them (PPC_MMIO_CLR, stubbed transfer results)
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=1,fn_801AA8F4=1 PPC_AFTER=fn_801AAB58:a1+0=0
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=1,fn_801AA8F4=1 PPC_AFTER=fn_801AAB58:a1+0=0 PPC_ARGS=a2=5
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=1 PPC_RETSEQ=fn_801AA8F4=0/0/1 PPC_AFTER=fn_801AAB58:a1+0=0 PPC_ARGS=a2=0x1000
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AA8F4=1 PPC_RETSEQ=fn_801AAB58=1/1/1/1/0/1/0/1/1/1/1/0/1/1 PPC_AFTER=fn_801AAB58:a1+0=0 PPC_ARGS=a2=0x40
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=1,fn_801AA8F4=1 PPC_AFTER=fn_801AAB58#2:a1+0=2;fn_801AAB58#4:a1+0=0;fn_801AAB58#6:a1+0=2;fn_801AAB58#8:a1+0=0;fn_801AAB58#11:a1+0=2;fn_801AAB58#13:a1+0=0 PPC_ARGS=a2=0x40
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
extern "C" {
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int);
extern U8 lbl_804055A8;                     // packet sequence number
int fn_801AA8F4(U32 addr, void* buf, int len);
}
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
static inline int ReadStatus(U32* out)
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
static inline int WriteMailbox(U32 value)
{
    U32 cmd = 0xc0000000;
    PORT_TEMP0(U32, w);
    U32 base = value;
    int fail = 0;
    Select(4);
    w = (base & 0x1fffffff) | cmd;
    fail |= !fn_801AAB58(&w, 4, 1);
    fail |= !Sync();
    fail |= !Deselect();
    return !fail;
}
// Sends a packet of len bytes to the debugger adapter (DBWrite of OdemuExi2), interrupts off: waits until the adapter
// is not busy (status bit 1), writes the data (rounded up to 4 bytes) into one of its two buffers (0x1c000 / 0x1d000,
// alternating with the sequence number), waits again, sends the header word (sequence, 0x1f, length), and waits until
// it is taken. Returns 0.
extern "C" int fn_801AA378(U8* buf, U32 len)
{
    U32 v;
    PORT_TEMP0(U32, status);
    int ie = OSDisableInterrupts();
    do {
        ReadStatus(&status);
    } while (status & 2);
    lbl_804055A8++;
    v = (lbl_804055A8 & 1) ? 0x1000 : 0;
    while (!fn_801AA8F4(v | 0x1c000, buf, (len + 3) & ~3))
        ;
    do {
        ReadStatus(&status);
    } while (status & 2);
    v = lbl_804055A8;
    while (!WriteMailbox(0x1f000000 | v << 16 | len))
        ;
    do {
        while (!ReadStatus(&status))
            ;
    } while (status & 2);
    OSRestoreInterrupts(ie);
    return 0;
}
