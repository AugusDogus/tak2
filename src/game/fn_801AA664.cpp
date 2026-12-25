// ppcdiff-run: --sane PPC_POKE=0x80405F0C=5
// ppcdiff-run: --sane PPC_POKE=0x80405F0C=0 PPC_AFTER=fn_801AA848:a1+0=0
// ppcdiff-run: --sane PPC_POKE=0x80405F0C=0 PPC_AFTER=fn_801AA848:a1+0=1;fn_801AAAAC:a1+0=0x1f001234
// ppcdiff-run: --sane PPC_POKE=0x80405F0C=0 PPC_AFTER=fn_801AA848:a1+0=1;fn_801AAAAC:a1+0=0x12001234
// ppcdiff-run: --sane PPC_POKE=0x80405F0C=0 PPC_AFTER=fn_801AA848:a1+0=1;fn_801AAAAC:a1+0=0xff001234
// Library code built by Metrowerks: matches with mwcc GC/1.2.5n and cflags_base, never with ProDG.
#ifdef TAK2_HOST
#include "port/types.h"
#else
typedef unsigned char U8;
typedef int S32;
typedef unsigned int U32;
#define GFN(R, name, args) R (*name) args
#endif
extern "C" {
int OSDisableInterrupts(void);
void OSRestoreInterrupts(int);
int fn_801AA848(U8* buf);       // out a1=1   debugger EXI link: read the status word
int fn_801AAAAC(U8* buf);       // out a1=1   debugger EXI link: read the id word
extern U32 lbl_80405F08;        // debugger adapter id word
extern S32 lbl_80405F0C;        // debugger adapter present (its low 15 id bits)
extern U8 lbl_80405F14;         // adapter detected this call
}
// Probes the debugger adapter once (library code built by Metrowerks; Equivalent): with interrupts off, the status
// word's bit 0 says a device answers; its id word (top 3 bits dropped) must carry 0x1f in bits 24-28 to count as the
// SN adapter. Returns the present flag.
extern "C" int fn_801AA664(void)
{
    lbl_80405F14 = 0;
    if (lbl_80405F0C == 0) {
        int ie = OSDisableInterrupts();
        U32 w;
        fn_801AA848((U8*)&w);
        if (w & 1) {
            fn_801AAAAC((U8*)&w);
            w &= 0x1fffffff;
            U32 id = w;
            if ((id & 0x1f000000) == 0x1f000000) {
                lbl_80405F08 = id;
                lbl_80405F0C = id & 0x7fff;
                lbl_80405F14 = 1;
            }
        }
        OSRestoreInterrupts(ie);
    }
    return lbl_80405F0C;
}
