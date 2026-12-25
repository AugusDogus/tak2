#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[8]; S32 v2c; S32 v30; S32 v34; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" int AnimScript__OpLoadIndirectFloat(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    int fl = 2;
    int idx = s->b8;
    F32* ptr = (F32*)s->v30[idx];
    s->v34[idx] = fl;
    ((F32*)s->v30)[s->b8] = *ptr;
    return 0;
}
