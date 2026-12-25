// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_FEWVALS=5
// ppcdiff-run: --sane PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"

struct Query {
    U8 pad0[0xb8];
    S32 owner;                      // +0xb8
    U8 padbc[0x220 - 0xbc];
    Vec3f pos;                      // +0x220
};

static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }

static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }

// Edge test of the sphere/triangle query: with the triangle normal n and the edge a->b, returns 0 when the sphere
// centre lies on the inner side of the edge (dot with edge x n >= 0 fails); otherwise writes the point of
// the edge segment closest to the centre (a, b, or the projection in between) to out and returns 1.
extern "C" int fn_800FA0CC(Query* s, const Vec3f* n, const Vec3f* a, const Vec3f* b, Vec3f* out)
{
    Vec3f e = *b - *a;
    Vec3f c = Cross(e, *n);
    Vec3f d = s->pos - *a;
    if (!(Dot(d, c) >= 0.0f)) return 0;
    float u = Dot(d, e);
    if (!(u > 0.0f)) {
        *out = *a;
    } else {
        d = *b - s->pos;
        float v = Dot(d, e);
        if (!(v > 0.0f)) {
            *out = *b;
        } else {
            *out = *a + e * (u / (u + v));
        }
    }
    return 1;
}
