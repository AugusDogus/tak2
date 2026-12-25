// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=1 PPC_RETSEQ=fn_80319104=5,fn_801AE11C=0/7,fn_80319968=0 PPC_AFTER=fn_80319104:a3+0=0x2000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=1 PPC_RETSEQ=fn_80319104=5,fn_801AE11C=0/7,fn_80319968=0xfffffffa PPC_AFTER=fn_80319104:a3+0=0x2000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=1 PPC_RETSEQ=fn_80319104=5,fn_801AE11C=0/7,fn_80319968=3 PPC_AFTER=fn_80319104:a3+0=0x2000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=1 PPC_RETSEQ=fn_80319104=5,fn_801AE11C=0 PPC_AFTER=fn_80319104:a3+0=0x1000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=1 PPC_RETSEQ=fn_80319104=0xffffffff/5,fn_801AE11C=4
// ppcdiff-run: PPC_POKE=a1+0=0
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_801AE11C=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
struct Card { S32 on; char pad4[0x50]; GP(char) work[6]; S32 stat[2]; };
extern "C" {
int fn_80319104(int, S32*, S32*);             // CARDProbeEx
int fn_801AE11C(Card*, int);                  // map a card error to a status
int fn_80319968(int, char*, int);
int fn_80318FAC(int);
}
extern "C" int fn_801AD048(Card* o, int chan)
{
    if (!o->on) return 12;
    PORT_TEMP0(S32, size);
    PORT_TEMP0(S32, sector);
    int r;
    do {
        r = fn_80319104(chan, &size, &sector);
    } while (r == -1);
    int s = fn_801AE11C(o, r);
    if (s) {
        o->stat[chan] = s;
        return s;
    }
    if (sector != 0x2000) {
        o->stat[chan] = 8;
        return 8;
    }
    r = fn_80319968(chan, o->work[chan], 0);
    if (r == 0 || r == -6) {
        r = fn_80318FAC(chan);
        s = fn_801AE11C(o, r);
        o->stat[chan] = s;
        return s;
    }
    s = fn_801AE11C(o, r);
    o->stat[chan] = s;
    return s;
}
