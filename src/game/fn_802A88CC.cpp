#include "port/types.h"
struct Defs { char a[0x2c]; GP(S32) str; char b[8]; S32 v38; };
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct Thread {
    char a[8]; S8 n; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Defs) q; char d[0x10]; GP(F32) st; GP(U8) ty;
};
struct O { char a[0xf0]; GP(Thread) s[4]; };
extern "C" int fn_802A88CC(O* o, int i, GP(S32)* pc)
{
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 1;
    S32* p = *pc;
    int k = *p;
    *pc = p + 1;
    int v = s->q->str[k];
    s->n++;
    s->st[s->n] = *(float*)&v;
    s->ty[s->n] = 3;
    return 0;
}
