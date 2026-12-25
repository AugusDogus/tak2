// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
struct Q { char a[0x1c]; U32 v1c; F32 f20; F32 f24; F32 f28; S32 v2c; S32 v30; };
extern "C" { extern U32 lbl_80406FD8; }
extern "C" void fn_802C3C54(char* o)
{
    Q* q = (Q*)(o + 0x5c);
    unsigned mask = lbl_80406FD8;
    unsigned m = q->v1c;
    q->v30 = 1;
    unsigned t1 = m & mask; m = t1;
    q->v2c = 0;
    switch (m) { case 0x10: q->f28 = q->f24; break; case 0x20: q->f28 = q->f20; break; }
}
