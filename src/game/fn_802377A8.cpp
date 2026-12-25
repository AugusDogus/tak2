#include "port/types.h"
#include "math/vec.h"
extern "C" GP(Vec3f) lbl_803A81F4[];
struct T24 { unsigned char b0, b1, b2; int Get() const { return b0 | (b1 << 8) | (b2 << 16); } };
struct T {
    char pad[8];
    Vec3f n;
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
extern "C" Vec3f fn_802377A8(O* o, int idx) { T* t = o->m->At(idx).t; Vec3f r = (t->P0() + t->P1() + t->P2()) * (1.0f / 3.0f); return r; }
