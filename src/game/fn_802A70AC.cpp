#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x38]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; S32 vc; char c[0xc]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; };
struct O { char a[0xf0]; GP(Sl) s[4]; char b[4]; U32 v104; char c[8]; U32 v110; };
extern "C" int AnimScript__OpSetLabel(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    unsigned char k = s->b8;
    s->b8 = k - 1;
    int v = s->v30[(signed char)k];
    o->s[i]->h0a = v;
    return 0;
}
