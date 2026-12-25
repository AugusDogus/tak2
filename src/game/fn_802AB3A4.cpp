#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x14]; U32 cnt; char b[8]; S32 v20; char b2[4]; GP(char) tab; char c[0xc]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x8]; GP(S32) v28; GP(S32) v2c; GP(S32) v30; GP(char) v34; GP(S32) v38; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" int AnimScript__OpSetLabelHigh(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    unsigned char k = s->b8;
    s->b8 = k - 1;
    int v = s->v30[(signed char)k];
    Sl* t = o->s[i];
    t->h0a = *((unsigned char*)t + 0xb) + (v & ~0xff);
    return 0;
}
