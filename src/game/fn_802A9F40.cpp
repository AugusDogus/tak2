// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[0x14]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; GP(char) v34; GP(S32) v38; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" int fn_802A9F40(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    unsigned char k = s->b8;
    s->b8 = k - 1;
    S32* t = s->v30;
    int target = t[(signed char)k];
    int k1 = k - 1;
    s->b8 = k1 - 1;
    int cond = t[(signed char)k1];
    if (cond == -1) {
        s->b9 = s->b9 + 1;
        s->v38[(signed char)s->b9] = *pc;
        Sl* t2 = o->s[i];
        int r = t2 ? t2->p1c->v20 + target : target;
        *pc = r;
    }
    return 0;
}
