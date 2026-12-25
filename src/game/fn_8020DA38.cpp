#include "port/types.h"
#include "math/vec.h"
static inline float Det2(float a, float b, float c, float d) { return a * d - c * b; }
static inline float Det3(float m0, float m1, float m2, float m3, float m4, float m5, float m6, float m7, float m8)
{
    return m0 * Det2(m4, m5, m7, m8) - m1 * Det2(m3, m5, m6, m8) + m2 * Det2(m3, m4, m6, m7);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
struct M33 {
    F32 m[3][3];
    float Det() const { return Det3(m[0][0], m[0][1], m[0][2], m[1][0], m[1][1], m[1][2], m[2][0], m[2][1], m[2][2]); }
    Vec3f Row(int i) const
    {
        switch (i) {
        case 0:
        default: return Vec3f(m[0][0], m[0][1], m[0][2]);
        case 1: return Vec3f(m[1][0], m[1][1], m[1][2]);
        case 2: return Vec3f(m[2][0], m[2][1], m[2][2]);
        }
    }
    void SetRows(const Vec3f& a, const Vec3f& b, const Vec3f& c)
    {
        m[0][0] = a.x; m[0][1] = a.y; m[0][2] = a.z;
        m[1][0] = b.x; m[1][1] = b.y; m[1][2] = b.z;
        m[2][0] = c.x; m[2][1] = c.y; m[2][2] = c.z;
    }
};
// Takes the matrix by value, so the caller does not see the result.
static inline void Negate(M33 r)
{
    r.m[0][0] = -r.m[0][0]; r.m[0][1] = -r.m[0][1]; r.m[0][2] = -r.m[0][2];
    r.m[1][0] = -r.m[1][0]; r.m[1][1] = -r.m[1][1]; r.m[1][2] = -r.m[1][2];
    r.m[2][0] = -r.m[2][0]; r.m[2][1] = -r.m[2][1]; r.m[2][2] = -r.m[2][2];
}
static inline Vec3f operator/=(Vec3f& v, float s) { return v *= 1.0f / s; }
// Splits a matrix into a rotation (rot), the scale of its rows (sx, sy, sz) and the shears (hxy, hxz, hyz) by Gram-Schmidt.
// Returns 0 when it is singular. For a mirrored matrix the scales change sign; the negated rotation is computed but not used.
extern "C" int fn_8020DA38(const M33* m, M33* rot, F32* sx, F32* sy, F32* sz, F32* hxy, F32* hxz, F32* hyz)
{
    float det = m->Det();
    if (!(det >= 0.000001f) && !(det <= -0.000001f)) return 0;
    Vec3f a, b, c;
    a = m->Row(0); b = m->Row(1); c = m->Row(2);
    *sx = a.Length();
    a /= *sx;
    *hxy = Dot(a, b);
    b -= a * *hxy;
    *sy = b.Length();
    det = 1.0f / *sy;
    b *= det;
    *hxy *= det;
    *hxz = Dot(a, c);
    *hyz = Dot(b, c);
    c -= a * *hxz + b * *hyz;
    *sz = c.Length();
    det = 1.0f / *sz;
    c *= det;
    *hxz *= det;
    *hyz *= det;
    rot->SetRows(a, b, c);
    if (!(rot->Det() >= 0.0f)) {
        Negate(*rot);
        *sx = -*sx;
        *sy = -*sy;
        *sz = -*sz;
    }
    return 1;
}
