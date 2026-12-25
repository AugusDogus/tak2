#include "port/types.h"
#include "math/vec.h"

struct Box { Vec3f a, b, c; };
struct Plane { Vec3f n, p; };
struct Hull { Plane a0, a1, b0, b1, c0, c1; };

static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }

// Is point q inside the box centred at P with edge vectors a, b, c? Each axis must satisfy
// +-edge . (q - (P +- edge)) >= 0.
extern "C" int fn_8029596C(Box* box, Vec3f* P, Vec3f* q) {
    Hull h;
    Vec3f e;
    e = Vec3f(box->a.x, box->a.y, box->a.z);
    h.a0.p = *P + e;
    h.a0.n = Neg(e);
    h.a1.p = *P - e;
    h.a1.n = e;
    e = Vec3f(box->b.x, box->b.y, box->b.z);
    h.b0.p = *P + e;
    h.b0.n = Neg(e);
    h.b1.p = *P - e;
    h.b1.n = e;
    e = Vec3f(box->c.x, box->c.y, box->c.z);
    h.c0.p = *P + e;
    h.c0.n = Neg(e);
    h.c1.p = *P - e;
    h.c1.n = e;
    e = *q - h.a0.p;
    if (Dot(h.a0.n, e) < 0.0f) return 0;
    e = *q - h.a1.p;
    if (Dot(h.a1.n, e) < 0.0f) return 0;
    e = *q - h.b0.p;
    if (Dot(h.b0.n, e) < 0.0f) return 0;
    e = *q - h.b1.p;
    if (Dot(h.b1.n, e) < 0.0f) return 0;
    e = *q - h.c0.p;
    if (Dot(h.c0.n, e) < 0.0f) return 0;
    e = *q - h.c1.p;
    return Dot(h.c1.n, e) >= 0.0f;
}
