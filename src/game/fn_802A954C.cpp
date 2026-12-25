#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=2
struct Defs { char a[0x38]; S32 v38; };
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct Thread {
    char a[8]; S8 n; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Defs) q; char d[0x10]; GP(F32) st; GP(U8) ty;
    void SetType(int t) { ty[n] = t; }
    void SetInt(int v) { ((S32*)st)[n] = v; }
};
struct O { char a[0xf0]; GP(Thread) s[4]; };
extern "C" int fn_802A954C(O* o, int i, S32* pc)
{
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 4;
    int tb = s->ty[s->n];
    int ta = s->ty[s->n - 1];
    F32* b = &s->st[s->n];
    F32* a = &s->st[s->n - 1];
    if (tb == 1) *b = (float)*(S32*)b;
    if (ta == 1) *a = (float)((S32*)s->st)[s->n - 1];
    s->n--;
    if (*b != 0.0f || *a != 0.0f) s->SetInt(1); else s->SetInt(0);
    s->SetType(1);
    return 0;
}
