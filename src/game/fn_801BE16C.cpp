#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_801BDA74(const Vec3f& a, const Vec3f& b, void* c);   // debug line
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
// Debug marker for a surface point: the normal n (length r) forwards in colour ca and backwards in
// colour cb, two tangent axes and a 2r square around p in colour cc.
extern "C" void fn_801BE16C(const Vec3f& p, const Vec3f& n, void* ca, void* cb, void* cc, float r)
{
    Vec3f u, nr, v;
    float l = fn_8018CF54(n.y * n.y + n.z * n.z);
    if (IsZero(l, 1.0f)) {
        l = 1.0f / fn_8018CF54(n.y * n.y + n.x * n.x);
        u.Set(n.y * l, -n.x * l, 0.0f);
        v = Cross(u, n);
    } else {
        l = 1.0f / l;
        v.Set(0.0f, -n.z * l, n.y * l);
        u = Cross(n, v);
    }
    u *= r;
    nr = n * r;
    v *= r;
    fn_801BDA74(p, p + nr, ca);
    fn_801BDA74(p, p - nr, cb);
    fn_801BDA74(p - u, p + u, cc);
    fn_801BDA74(p - v, p + v, cc);
    fn_801BDA74(p - v - u, p - v + u, cc);
    fn_801BDA74(p + v - u, p + v + u, cc);
    fn_801BDA74(p - v - u, p + v - u, cc);
    fn_801BDA74(p - v + u, p + v + u, cc);
}
