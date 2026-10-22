#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" { extern float lbl_80383CE8[]; }

static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }

// Is point q inside the box centred at P with edge vectors a, b, c (box+0, +0xc, +0x18)? Each axis must satisfy
// +-edge . (q - (P +- edge)) >= 0.
extern "C" int fn_8029596C(char* box, Vec3f* P, Vec3f* q) {
    Vec3f na, pa, ea, ma, nb, pb, eb, mb, nc, pc, ec, mc, e;
    e = Vec3f(F(float, box, 0), F(float, box, 4), F(float, box, 8));
    pa = *P + e;
    na = Neg(e);
    ma = *P - e;
    ea = e;
    e = Vec3f(F(float, box, 0xc), F(float, box, 0x10), F(float, box, 0x14));
    pb = *P + e;
    nb = Neg(e);
    mb = *P - e;
    eb = e;
    e = Vec3f(F(float, box, 0x18), F(float, box, 0x1c), F(float, box, 0x20));
    pc = *P + e;
    nc = Neg(e);
    mc = *P - e;
    ec = e;
    e = *q - pa;
    if (Dot(na, e) < lbl_80383CE8[0]) return 0;
    e = *q - ma;
    if (Dot(ea, e) < lbl_80383CE8[0]) return 0;
    e = *q - pb;
    if (Dot(nb, e) < lbl_80383CE8[0]) return 0;
    e = *q - mb;
    if (Dot(eb, e) < lbl_80383CE8[0]) return 0;
    e = *q - pc;
    if (Dot(nc, e) < lbl_80383CE8[0]) return 0;
    e = *q - mc;
    return Dot(ec, e) >= lbl_80383CE8[0];
}
