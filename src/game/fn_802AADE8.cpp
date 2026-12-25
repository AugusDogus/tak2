#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
struct Defs { char a[0x38]; S32 v38; };
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct Thread {
    char a[8]; S8 n; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Defs) q; char d[0x10]; GP(F32) st; GP(U8) ty;
};
struct O { char a[0xf0]; GP(Thread) s[4]; };
extern "C" int fn_802AADE8(O* o, int i, S32* pc)
{
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 4;
    int ta = s->ty[s->n];
    int tb = s->ty[s->n - 1];
    F32* a = &s->st[s->n];
    s->n--;
    F32* b = &s->st[s->n];
    if (ta == tb && ta == 1) {
        if (*(S32*)a > *(S32*)b) *(S32*)b = *(S32*)a;
        s->ty[s->n] = ta;
    } else {
        if (ta != tb) {
            if (ta == 1) *a = (float)*(S32*)a;
            else *b = (float)*(S32*)b;
        }
        if (*a > *b) *b = *a;
        s->ty[s->n] = 2;
    }
    return 0;
}
