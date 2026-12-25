#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0x28]; F32 f; char b[0x8c]; S32 p; S32 q; char c[0x8]; };
struct S { char a[0xc]; GP(Ent) tab; char b[0x2e0]; S32 t[0x70]; char c[0xe4]; S32 s1; S32 s2; };
extern "C" {
extern S gParticleSystem;
int fn_8028D120(int a, S32* o1, S32* o2);
int dblGetItem(int a, int b);
unsigned fn_8028E9B0(int, int, int, int, int, int, float, float, float, float, float, int, int, int, int, int, int, int);
}
extern "C" unsigned fn_8028DAB4(int a, int b, int c, int d, int e, int f, int g, float x, float y)
{
    S* s = &gParticleSystem;
    int z = 0;
    int old1 = s->s1;
    int old2 = s->s2;
    s->s1 = z;
    s->s2 = z;
    int o1;
    int o2;
    if (fn_8028D120(a, &o1, &o2)) {
        int tv = dblGetItem(s->t[o1], o2);
        unsigned h = fn_8028E9B0(o1, b, c, d, e, 0, 0.0f, x, y, 1.0f, 0.01f, tv, -1, old1, old2, 0, 0, 0);
        if (h) {
            Ent* t = &s->tab[h >> 16];
            t->p = f;
            t->q = g;
            t->f = 0.0f;
            return h;
        }
    }
    return 0;
}
