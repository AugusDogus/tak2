#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0x28]; F32 f; char b[0x8c]; S32 p; S32 q; char c[0x8]; };
struct S { char a[0xc]; GP(Ent) tab; char b[0x2e0]; S32 t[0x70]; char c[0xe4]; S32 s1; S32 s2; };
extern "C" {
extern S lbl_803D62B4;
extern F32 lbl_80383AC8[], lbl_80383ACC[], lbl_80383AD0[];
int fn_8028D120(int a, S32* o1, S32* o2);
int fn_80275B34(int a, int b);
unsigned fn_8028E9B0(int a, int b, int c, int d, int e, int f, int g, int h, float x, float y, float z, float w, float v, int i, int j, int k, int l, int m);
}
extern "C" unsigned fn_8028DAB4(int a, int b, int c, int d, int e, int f, int g, float x, float y)
{
    S* s = &lbl_803D62B4;
    int z = 0;
    int old1 = s->s1;
    int old2 = s->s2;
    s->s1 = z;
    s->s2 = z;
    int o1;
    int o2;
    if (fn_8028D120(a, &o1, &o2)) {
        int tv = fn_80275B34(s->t[o1], o2);
        unsigned h = fn_8028E9B0(o1, b, c, d, e, 0, tv, -1, lbl_80383AC8[0], x, y, lbl_80383ACC[0], lbl_80383AD0[0], old1, old2, z, z, z);
        if (h) {
            Ent* t = &s->tab[h >> 16];
            t->f = lbl_80383AC8[0];
            t->p = f;
            t->q = g;
            return h;
        }
    }
    return 0;
}
