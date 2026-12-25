#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern GP(Vec3f) lbl_803A81F4[];
extern S32 lbl_803A81E4[];
extern S32 lbl_803A81D4[];
void fn_801BDA74(const Vec3f*, const Vec3f*, int);
void DebugDraw__Vector(const Vec3f*, const Vec3f*, int, float);
}
struct T24 { unsigned char b0, b1, b2; int Get() const { return b0 | (b1 << 8) | (b2 << 16); } };
struct Tri {
    char pad[8];
    Vec3f n;
    S32 i14, i18;
    T24 i1c;
    unsigned char set;
    Vec3f N() const { return n; }
    Vec3f& P0() { return lbl_803A81F4[set][i14]; }
    Vec3f& P1() { return lbl_803A81F4[set][i18]; }
    Vec3f& P2() { return lbl_803A81F4[set][i1c.Get()]; }
};
struct Hit { GP(Tri) tri; U32 flags; };
struct O { char pad[0x18]; Hit hits[0x200]; U32 count; };
// Debug drawing of the collected triangles: the three edges and the normal at the centre.
extern "C" void fn_802367E4(O* o)
{
    for (unsigned i = 0; i < o->count; i++) {
        Tri* t = o->hits[i].tri;
        unsigned fl = o->hits[i].flags;
        fn_801BDA74(&t->P0(), &t->P1(), lbl_803A81E4[(fl >> 2) & 3]);
        fn_801BDA74(&t->P1(), &t->P2(), lbl_803A81E4[(fl >> 4) & 3]);
        fn_801BDA74(&t->P2(), &t->P0(), lbl_803A81E4[(fl >> 6) & 3]);
        Vec3f mid = (t->P0() + t->P1() + t->P2()) * (1.0f / 3.0f);
        Vec3f n = t->N();
        DebugDraw__Vector(&mid, &n, lbl_803A81D4[fl & 3], 0.75f);
    }
}
