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
    Vec3f N() const { return n; }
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
extern "C" void DebugDraw__Vector(Vec3f*, Vec3f*, int, float); static inline void Dr(const Vec3f& p, const Vec3f& q, int a) { DebugDraw__Vector((Vec3f*)&p, (Vec3f*)&q, a, 0.75f); }
// Draws the normal of every triangle from its centre.
extern "C" void fn_802374D4(O* o, int a)
{
    if (o->m) {
        for (int i = 0, n = o->m->n; i < n; i++) {
            T* t = o->m->At(i).t;
            Vec3f c;
            c = (t->P0() + t->P1() + t->P2()) * (1.0f / 3.0f);
            Vec3f d = t->N();
            DebugDraw__Vector(&c, &d, a, 0.75f);
        }
    }
}
