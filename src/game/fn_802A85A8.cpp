#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[0x14]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; char b[4]; U32 v104; char c[0x1c]; U32 v124; };
extern "C" int fn_802A85A8(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    Sl* t = o->s[i];
    int one = 1;
    unsigned char b = s->b8;
    int v = t->v14;
    b = b + 1;
    s->b8 = b;
    s->v34[(signed char)b] = one;
    s->v30[s->b8] = v;
    return 0;
}
