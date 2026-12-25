#include "port/types.h"
#include "math/vec.h"
extern "C" {
int fn_80237A84(float);
int Triangle__IsInsideFromEdgeSigns(int, int, int);
}
struct Segment { Vec3f a, b; };
struct Hit { Vec3f p; Vec3f n; S32 pad; F32 t; };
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
static inline int InXY(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& p)
{
    int s0 = Side(b.x, b.y, p.x, p.y, a.x, a.y);
    int s1 = Side(c.x, c.y, p.x, p.y, b.x, b.y);
    int s2 = Side(a.x, a.y, p.x, p.y, c.x, c.y);
    return Triangle__IsInsideFromEdgeSigns(s0, s1, s2);
}
// Segment against the triangle a, b, c (tested from above); keeps the hit if it is nearer than out->t.
extern "C" int fn_802E3E90(void* unused, const Segment* s, const Vec3f* a, const Vec3f* b, const Vec3f* c, Hit* out)
{
    Vec3f n = Normal(*a, *b, *c);
    float t;
    Vec3f p;
    if (HitPlane(s, *a, n, &t, &p) && t < out->t && InXY(*a, *b, *c, p)) {
        out->p = p;
        out->n = n;
        out->t = t;
        return 1;
    }
    return 0;
}
