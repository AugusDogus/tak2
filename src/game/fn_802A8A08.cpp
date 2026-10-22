#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[8]; S32 v2c; S32 v30; S32 v34; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0xc]; GP(char) v2c; GP(F32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" int fn_802A8A08(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    unsigned char k = s->b8;
    s->b8 = k - 1;
    F32* t = s->v30;
    int n = ((S32*)t)[(signed char)k];
    int d = (signed char)(k - 1);
    float f13 = t[d];
    int d2 = d - n;
    float f0 = t[d2];
    t[d] = f0;
    t[d2] = f13;
    char* fl = s->v34;
    int b = s->b8;
    int b2 = b - n;
    char x = fl[b];
    char y = fl[b2];
    fl[b] = y;
    fl[b2] = x;
    return 0;
}
