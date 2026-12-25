#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=2
struct Defs { char a[0x38]; S32 v38; };
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct Thread {
    char a[8]; S8 n; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Defs) q; char d[0x10]; GP(F32) st; GP(U8) ty;
    F32* Pop() { F32* q = &st[n]; n--; return q; }
    int Type() { return ty[n]; }
    void SetType(int t) { ty[n] = t; }
    void PushInt(int v) { n++; st[n] = *(float*)&v; ty[n] = 1; }
};
struct O { char a[0xf0]; GP(Thread) s[4]; };
extern "C" int fn_802A989C(O* o, int i, S32* pc)
{
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 4;

    int tb = s->Type();
    F32* b = s->Pop();
    int ta = s->Type();
    F32* a = s->Pop();

int r;
    if (tb == 1 && ta == 1) {

        int x = *(S32*)a;
        int y = *(S32*)b;


        if (x >= y) { r = 0; if (x > y) r = 1; }
        else r = -1;

    } else {
        if (tb == 1) *b = (float)*(S32*)b;
        if (ta == 1) *a = (float)*(S32*)a;

        if (!(*a >= *b)) r = -1;
        else { r = 0; if (!(*a <= *b)) r = 1; }

    }
 s->n++; s->st[s->n] = *(float*)&r; s->ty[s->n] = 1;
    return 0;
}
