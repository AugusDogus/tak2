#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[0x14]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; GP(S32) v20; GP(S32) v24; char d[8]; GP(S32) v30; GP(char) v34; GP(S32) v38; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" { void fn_802B01AC(void* p, float f); }
extern "C" int AnimScript__OpSetSecondaryAnimRate(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    float f;
    if (s) {
        if (s->p1c->v38) *pc = *pc + 4;
        unsigned char k = s->b8;
        F32* t = (F32*)s->v30;
        s->b8 = k - 1;
        f = t[(signed char)k];
    } else {
        F32* p = (F32*)*pc;
        f = *p;
        *pc = (int)(p + 1);
    }
    fn_802B01AC((char*)o + 0x11c, f);
    return 0;
}
