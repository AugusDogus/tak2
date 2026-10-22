// ppcdiff-plain: off the transfers wait for bit 0 of the EXI control register and for the adapter's status word, which only hardware provides; the runs model them (PPC_MMIO_CLR, stubbed transfer results)
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=1,fn_801AA8F4=1 PPC_AFTER=fn_801AAB58:a1+0=0
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=1,fn_801AA8F4=1 PPC_AFTER=fn_801AAB58:a1+0=0 PPC_ARGS=a2=5
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=1 PPC_RETSEQ=fn_801AA8F4=0/0/1 PPC_AFTER=fn_801AAB58:a1+0=0 PPC_ARGS=a2=0x1000
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AA8F4=1 PPC_RETSEQ=fn_801AAB58=1/1/1/1/0/1/0/1/1/1/1/0/1/1 PPC_AFTER=fn_801AAB58:a1+0=0 PPC_ARGS=a2=0x40
// ppcdiff-run: PPC_MMIO_CLR=0xCC006834:1 PPC_RET=fn_801AAB58=1,fn_801AA8F4=1 PPC_AFTER=fn_801AAB58#2:a1+0=2;fn_801AAB58#4:a1+0=0;fn_801AAB58#6:a1+0=2;fn_801AAB58#8:a1+0=0;fn_801AAB58#11:a1+0=2;fn_801AAB58#13:a1+0=0 PPC_ARGS=a2=0x40
#include "port/types.h"
// EXI channel 2 (the debugger adapter port): status/select register and control register.
#define EXI2_CSR (*(volatile U32*)0xCC006828)
#define EXI2_CR (*(volatile U32*)0xCC006834)
extern "C" {
extern U8 lbl_804055A8;                  // packet sequence number
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int);
int fn_801AA8F4(U32 addr, U8* buf, int len);
int fn_801AAB58(U8* buf, int n, U32 write);     // in a1=1 out a1=1
}
static inline void Select(void) { EXI2_CSR = (EXI2_CSR & 0x405) | 0xc0; }
static inline void Deselect(void) { EXI2_CSR = EXI2_CSR & 0x405; }
static inline void Wait(void)
{
    while (EXI2_CR & 1)
        ;
}
static inline void Put(U8* b, U32 w)
{
    b[0] = (U8)(w >> 24); b[1] = (U8)(w >> 16); b[2] = (U8)(w >> 8); b[3] = (U8)w;
}
// One status poll of the adapter: command 0x4000, then a 4-byte status read; returns whether a transfer failed.
static inline bool Poll(U8* status)
{
    PORT_TEMP0(U32, cmdw);
    U8* cmd = (U8*)&cmdw;
    Select();
    Put(cmd, 0x40000000);
    bool bad = fn_801AAB58(cmd, 2, 1) == 0;
    Wait();
    bool bad2 = fn_801AAB58(status, 4, 0) == 0;
    Wait();
    Deselect();
    return bad || bad2;
}
// Send a packet of len bytes to the debugger adapter (interrupts off): wait until the adapter is not busy (status
// bit 1), write the data (rounded up to 4 bytes) into one of its two buffers (0x1c000 / 0x1d000, alternating with
// the sequence number), wait again, send the header word (sequence, 0x1f, length), and wait until it is taken.
// Library code built by Metrowerks. Returns 0.
extern "C" int fn_801AA378(U8* buf, U32 len)
{
    PORT_TEMP0(U32, statw);
    PORT_TEMP0(U32, hdrw);
    U8* status = (U8*)&statw;
    U8* hdr = (U8*)&hdrw;
    int irq = OSDisableInterrupts();
    do {
        Poll(status);
    } while (status[3] & 2);
    lbl_804055A8 = (U8)(lbl_804055A8 + 1);
    U32 addr = (lbl_804055A8 & 1) ? 0x1000 : 0;
    addr |= 0x1c000;
    U32 alen = (len + 3) & ~3u;
    while (fn_801AA8F4(addr, buf, (int)alen) == 0)
        ;
    do {
        Poll(status);
    } while (status[3] & 2);
    U32 w = ((((U32)lbl_804055A8 << 16) | 0x1f000000 | len) & 0x1fffffff) | 0xc0000000;
    bool bad;
    do {
        Select();
        Put(hdr, w);
        bad = fn_801AAB58(hdr, 4, 1) == 0;
        Wait();
        Deselect();
    } while (bad);
    do {
        bad = Poll(status);
    } while (bad || (status[3] & 2));
    OSRestoreInterrupts(irq);
    return 0;
}
