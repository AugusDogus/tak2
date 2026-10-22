// ppcdiff-run: PPC_POKE=a1+0=0x41426300,a2+0=0x61626400
// ppcdiff-run: PPC_POKE=a1+0=0x41424300,a2+0=0x61626300
// ppcdiff-run: PPC_POKE=a1+0=0x41424300 PPC_ARGS=a2=0
// ppcdiff-run: PPC_POKE=a2+0=0x41424300 PPC_ARGS=a1=0
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern unsigned char lbl_803780A5[]; }
extern "C" int fn_802D64E0(char* a, char* b)
{
    if (a == b) return 0;
    if (a) {
        if (!b) return *a;
    } else {
        if (b) return -*b;
        return 0;
    }
    if (b == 0) return 0;
    int i = 0;
    for (;;) {
        int ca = (signed char)a[i];
        int oa = ca;
        if (lbl_803780A5[ca] & 1) ca += 0x20;
        int cb = (signed char)b[i];
        int ob = cb;
        if (lbl_803780A5[cb] & 1) cb += 0x20;
        if (ca != cb) return (signed char)b[i] - oa;
        if (oa == 0) return 0;
        i++;
    }
}
