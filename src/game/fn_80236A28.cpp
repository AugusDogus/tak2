#include "port/types.h"
#include "math/vec.h"
extern "C" GP(Vec3f) lbl_803A81F4[];
struct T24 { unsigned char b0, b1, b2; int Get() const { return b0 | (b1 << 8) | (b2 << 16); } };
struct T {
    char pad[8];
    Vec3f n;
    S32 i14, i18;
    T24 i1c;
    unsigned char set;
    Vec3f N() const { return n; }
    Vec3f& P0() { return lbl_803A81F4[set][i14]; }
    Vec3f& P1() { return lbl_803A81F4[set][i18]; }
    Vec3f& P2() { return lbl_803A81F4[set][i1c.Get()]; }
};
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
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
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// True when p, a point in the plane of the triangle, is inside it (signed areas of the sub-triangles).
extern "C" int fn_80236A28(T* t, Vec3f* p)
{
    Vec3f& a = t->P0(); Vec3f& b = t->P1(); Vec3f& c = t->P2();
    Vec3f ap = *p - a;
    Vec3f ab = b - a;
    Vec3f n = t->N();
    float d1 = Dot(n, Cross(ab, ap));
    if (d1 < 0.0f) return 0;
    Vec3f ac = c - a;
    float d2 = Dot(n, Cross(ap, ac));
    return d2 >= 0.0f && d1 + d2 <= Dot(n, Cross(ab, ac));
}
