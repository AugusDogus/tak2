#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
    V3 Set(float a, float b, float c) { x = a; y = b; z = c; return *this; }
};
struct Ob { U32 flags; V3 p; char pad2[0x24 - 0x10]; V3 q; };
struct M4 { F32 m[16];
    void Xf(V3& d, const V3& s) { V3 r; d.Set(s.x * m[0] + s.y * m[4] + s.z * m[8], s.x * m[1] + s.y * m[5] + s.z * m[9], s.x * m[2] + s.y * m[6] + s.z * m[10]); }
};
extern "C" {
extern S32 lbl_8040584C;
extern GP(Ob) lbl_803DAA34[];
extern M4 lbl_803D5FB8;
}
// Queue light o for this frame when it is on and point or directional; its vector goes to view space.
extern "C" void fn_802BA81C(Ob* o) {
    if (lbl_8040584C > 3) return;
    if ((o->flags & 1) && (o->flags & 6)) {
        lbl_803DAA34[lbl_8040584C] = o;
        lbl_803D5FB8.Xf(o->q, o->p);
        lbl_8040584C++;
    }
}
