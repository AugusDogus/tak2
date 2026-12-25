// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_FEWVALS=5
// ppcdiff-run: --sane PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
struct Contact { char p0[8]; F32 radius, dist2; Vec3f p10; S32 hasAxis; F32 f20; Vec3f axis; Vec3f dir; Vec3f pos; };
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; Vec3f& q = r; q.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a)); return r; }
// Edge test of the sphere/triangle query: 0 when the centre lies on the inner side of the edge a-b (normal n), else 1
// with the point of the segment closest to the centre in out.
extern "C" int fn_80108C38(Contact* c, Vec3f* n, Vec3f* a, Vec3f* b, Vec3f* out)
{
    Vec3f e = *b - *a;
    Vec3f s = Cross(e, *n);
    Vec3f d = c->pos - *a;
    if (!(Dot(d, s) >= 0.0f)) return 0;
    float u = Dot(d, e);
    if (!(u > 0.0f)) {
        *out = *a;
    } else {
        d = *b - c->pos;
        float v = Dot(d, e);
        if (!(v > 0.0f)) *out = *b;
        else *out = *a + e * (u / (u + v));
    }
    return 1;
}
