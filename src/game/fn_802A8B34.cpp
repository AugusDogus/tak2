#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[8]; S32 v2c; S32 v30; S32 v34; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0xc]; GP(char) v2c; GP(F32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" { F32* fn_802AB4B0(Sl* s, int idx); }
extern "C" int AnimScript__OpPushVariable(O* o, int i, GP(S32)* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = (S32*)((char*)*pc + 4);
    S32* p = *pc;
    int idx = *p;
    *pc = p + 1;
    F32* r = fn_802AB4B0(s, idx);
    s->b8 = s->b8 + 1;
    s->v30[(signed char)s->b8] = *r;
    char fl = s->v2c[idx];
    s->v34[(signed char)s->b8] = fl;
    return 0;
}
