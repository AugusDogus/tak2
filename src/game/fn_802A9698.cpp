#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
struct Defs { char a[0x38]; S32 v38; };
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct Thread {
    char a[8]; S8 n; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Defs) q; char d[0x10]; GP(F32) st; GP(U8) ty;
    F32* Top() { return &st[n]; }
    void SetType(int t) { ty[n] = t; }
};
struct O { char a[0xf0]; GP(Thread) s[4]; };
extern "C" int fn_802A9698(O* o, int i, S32* pc)
{
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 4;
    F32* p = s->Top();
    if (s->ty[s->n] == 1) *p = (float)*(S32*)p;
    if (*p == 0.0f) *(S32*)&s->st[s->n] = 1;
    else *(S32*)&s->st[s->n] = 0;
    s->SetType(1);
    return 0;
}
