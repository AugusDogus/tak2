#include "port/types.h"
#include "math/vec.h"
extern "C" {
int fn_80237A84(float);
int Triangle__IsInsideFromEdgeSigns(int, int, int);
}
struct Segment { Vec3f a, b; };
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline float Dot(const Vec3f& u, const Vec3f& w) { return (u * w).Ref().Sum(); }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    SetCross(r, a, b);
    return r;
}
static inline Vec3f Normal(const Vec3f& a, const Vec3f& b, const Vec3f& c)
{
    Vec3f n = Cross(c - b, a - b);
    Self(n).Normalize();
    return n;
}
static inline bool HitPlane(const Segment* s, const Vec3f& a, const Vec3f& n, float* t, Vec3f* p)
{
    Vec3f d = s->b - s->a;
    float k = Dot(d.Ref(), n);
    if (__builtin_fabsf(k) < 1e-7f) return false;
    *t = Dot(a - s->a, n) / k;
    if (*t < 0.0f || *t > 1.0f) return false;
    *p = s->a + d.Ref() * *t;
    return true;
}
static inline int Side(float bx, float by, float x, float y, float ax, float ay)
{
    float ex = bx - ax, ey = by - ay, dx = x - bx, dy = y - by;
    return fn_80237A84(ex * dy - ey * dx);
}
static inline int InXZ(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& p)
{
    int s0 = Side(b.x, b.z, p.x, p.z, a.x, a.z);
    int s1 = Side(c.x, c.z, p.x, p.z, b.x, b.z);
    int s2 = Side(a.x, a.z, p.x, p.z, c.x, c.z);
    return Triangle__IsInsideFromEdgeSigns(s0, s1, s2);
}
// Segment against the triangle a, b, c (tested from above); keeps the hit if it is nearer than *best.
extern "C" void fn_802FAD08(const Segment* s, const Vec3f* a, const Vec3f* b, const Vec3f* c, Vec3f* out, F32* best)
{
    Vec3f n = Normal(*a, *b, *c);
    float t;
    Vec3f p;
    if (HitPlane(s, *a, n, &t, &p) && t < *best && InXZ(*a, *b, *c, p)) {
        *best = t;
        *out = p;
    }
}
