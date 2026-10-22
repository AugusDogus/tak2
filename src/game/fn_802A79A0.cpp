#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[0x14]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; };
struct O { char a[0xf0]; GP(Sl) s[4]; char b[4]; U32 v104; char c[8]; U32 v110; };
struct V3 { F32 x, y, z; };
extern "C" { extern F32 lbl_803841CC[]; }
extern "C" int fn_802A79A0(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    unsigned char kk = s->b8;
    s->b8 = kk - 1;
    float tab = ((F32*)s->v30)[(signed char)kk];
    float k = lbl_803841CC[0];
    V3 v;
    V3* pv = &v;
    v.x = k;
    pv->z = k;
    pv->y = tab;
    return 0;
}
