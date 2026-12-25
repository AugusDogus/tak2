#include "port/types.h"
struct Defs { char a[0x20]; S32 base; char b[0x14]; S32 v38; };
struct Thread {
    char a[8]; S8 n; S8 b9; U16 h0a; U32 vc; S32 v10; S32 v14; S32 v18; GP(Defs) q; char d[0x10]; GP(U32) st; GP(U8) ty;
    unsigned Pop() { return st[n--]; }
};
struct O { char a[0xf0]; GP(Thread) s[4]; };
extern "C" int fn_802A6BF4(O* o, int i, S32* pc)
{
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 4;
    unsigned v = s->Pop();
    o->s[i]->v10 = (int)((float)v * 10.000001f);
    return 1;
}
