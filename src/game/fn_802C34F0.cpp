// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x30]; S32 v30; };
struct Q { char a[0x1c]; U32 v1c; F32 f20; F32 f24; F32 f28; S32 v2c; S32 v30; };
extern "C" { extern U32 lbl_80406FD8; }
static inline float Inline1(Q* q) { return q->f24; }
static inline unsigned Inline2(Q* q) { unsigned m = q->v1c; q->v30 = 0; return m; }
extern "C" void fn_802C34F0(char* o)
{
    Q* q = (Q*)(o + 0x5c);
    unsigned m = Inline2(q);
    m = lbl_80406FD8 & m;
    switch (m) { case 0x10: {
        float a = q->f24;
        float b = q->f28;
        q->f28 = a;
        q->f24 = b;
    } break; case 0x20: {
        float a = q->f20;
        float b = q->f28;
        q->f28 = a;
        q->f20 = b;
    } break; }
}
