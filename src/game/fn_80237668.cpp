#include "port/types.h"
#include "math/vec.h"
extern "C" GP(Vec3f) lbl_803A81F4[];
struct T24 { unsigned char b0, b1, b2; int Get() const { return b0 | (b1 << 8) | (b2 << 16); } };
struct T {
    char pad[0x14];
    S32 i14, i18;
    T24 i1c;
    unsigned char set;
    Vec3f& P0() { return lbl_803A81F4[set][i14]; }
    Vec3f& P1() { return lbl_803A81F4[set][i18]; }
    Vec3f& P2() { return lbl_803A81F4[set][i1c.Get()]; }
};
struct E { GP(T) t; char pad[0x48]; };
struct M {
    char pad[0x18];
    S32 n;
    char pad2[4];
    GP(E) e;
    E& At(int i) { return e[i]; }
};
struct O { char pad[0xc]; GP(M) m; };
// Centre of triangle idx.
extern "C" int fn_80237668(O* o, int idx, Vec3f* out)
{
    if (!o->m || idx < 0 || idx >= o->m->n) return 0;
    T* t = o->m->At(idx).t;
    *out = (t->P0() + t->P1() + t->P2()) * (1.0f / 3.0f);
    return 1;
}
