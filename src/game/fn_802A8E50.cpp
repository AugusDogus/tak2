#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
struct Defs { char a[0x38]; S32 v38; };
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct Thread {
    char a[8]; S8 n; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Defs) q; char d[0x10]; GP(F32) st; GP(U8) ty;
    F32* Top() { return &st[n]; }
    F32* Pop() { F32* q = &st[n]; n--; return q; }
    void SetType(int t) { ty[n] = t; }
};
struct O { char a[0xf0]; GP(Thread) s[4]; };
extern "C" int fn_802A8E50(O* o, int i, S32* pc)
{
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 4;
    int tb = s->ty[s->n];
    int ta = s->ty[s->n - 1];
    F32* b = s->Pop();
    F32* a = s->Top();
    if (tb == ta && tb == 1) {
        *(S32*)a = *(S32*)a - *(S32*)b;
        s->SetType(1);
    } else {
        if (tb != ta) {
            if (tb == 1)
                *b = (float)*(S32*)b;
            else
                *a = (float)*(S32*)a;
        }
        *a = *a - *b;
        s->SetType(2);
    }
    return 0;
}
