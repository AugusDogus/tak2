#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
// Cross product as cofactors, see Fighter__FireWeaponSpread.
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
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline bool Normalize(Vec3f* v)
{
    float len = v->Length();
    if (IsZero(len, 1.0f)) return false;
    *v *= 1.0f / len;
    return true;
}
// v -= o; returns the result by value like the operators of math/vec.h.
static inline Vec3f Sub(Vec3f& v, const Vec3f& o) { Vec3f t = v - o; v = t; return t; }
// Fits a direction in the plane of a and b through n points: center = their mean, dir = the
// unit direction. Returns 0 (default direction), 1 (points on one line) or 3 (fitted).
extern "C" int fn_801C9088(unsigned n, const Vec3f* pts, const Vec3f* a, const Vec3f* b, Vec3f* center, Vec3f* dir)
{
    center->x = 0.0f; center->y = 0.0f; center->z = 0.0f;
    int r = 0;
    Vec3f side = Cross(*b, *a);
    if (!(Dot(side, side) >= 0.0001f)) {
        Vec3f m = Abs(*b);
        if (!(m.x >= m.y)) {
            if (!(m.x >= m.z)) side.Set(0.0f, b->z, -b->y);
            else side.Set(b->y, -b->x, 0.0f);
        } else {
            if (!(m.y >= m.z)) side.Set(-b->z, 0.0f, b->x);
            else side.Set(b->y, -b->x, 0.0f);
        }
    }
    *dir = Cross(side, *b);
    if (n) {
        unsigned i;
        for (i = 0; i < n; i++)
            *center += pts[i];
        *center *= 1.0f / (float)n;
        float d0 = Dot(*dir, *center);
        float s0 = Dot(side, *center);
        float ds = 0.0f, ss = 0.0f;
        for (i = 0; i < n; i++) {
            float d = Dot(*dir, pts[i]) - d0;
            float s = Dot(side, pts[i]) - s0;
            ds += d * s;
            ss += s * s;
        }
        if (!IsZero(ss, ds)) {
            Sub(*dir, side * (ds / ss));
            r = 3;
        } else {
            r = 1;
        }
    }
    if (!Normalize(dir)) {
        r = 0;
        Vec3f m = Abs(*b);
        if (!(m.x >= m.y)) {
            if (!(m.x >= m.z)) dir->Set(0.0f, b->z, -b->y);
            else dir->Set(b->y, -b->x, 0.0f);
        } else {
            if (!(m.y >= m.z)) dir->Set(-b->z, 0.0f, -b->x);
            else dir->Set(b->y, -b->x, 0.0f);
        }
        if (!Normalize(dir)) {
            *dir = *a;
            if (!Normalize(dir)) dir->Set(0.0f, 1.0f, 0.0f);
        }
    }
    return r;
}
