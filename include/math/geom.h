#ifndef MATH_GEOM_H
#define MATH_GEOM_H

#include "math/mtx.h"
#include "game/check.h"

// Scalar and vector helpers, then the simple shapes.
//
// The helpers with the suffix N write a comparison as `!(a <= b)` instead of `a > b`. With -ffast-math both forms give the same code; they
// differ only for a NaN in a build without that option. Helpers that return b first are the same functions with swapped arguments.

extern "C" {
extern const F32 kPI, kTwoPI, kHalfPI, kQuarterPI, kTinyLengthSq, kSqrt2;
extern F32 kDegToRad, kRadToDeg;        // const where they are defined, but nine functions only match without it
extern const float kFloatMax;        // +infinity
extern const float kFloatMin;        // -infinity
float atan2f(float, float);
float acosf(float);
}
#define kPi kPI
#define kTwoPi kTwoPI
#define kHalfPi kHalfPI
#define kQuarterPi kQuarterPI
#define kTinyLengthSq kTinyLengthSq          // 1e-7: a segment is a point if the square of its length is below this
#define kRadPerDeg kDegToRad      // pi / 180
#define kDegPerRad kRadToDeg      // 180 / pi
#define kSqrt2 kSqrt2

// Scalars
inline float Abs(float f) { return __builtin_fabsf(f); }
inline float Min(float a, float b) { if (a < b) return a; return b; }
inline float Max(float a, float b) { if (a > b) return a; return b; }
inline float Max(float a, float b, float c) { return Max(a, Max(b, c)); }
inline float MinN(float a, float b) { if (!(a >= b)) return a; return b; }
inline float MaxN(float a, float b) { if (!(a <= b)) return a; return b; }
inline int Min(int a, int b) { if (a < b) return a; return b; }
inline int Max(int a, int b) { if (a > b) return a; return b; }
inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
inline float ClampN(float v, float lo, float hi) { if (!(v >= lo)) return lo; if (!(v <= hi)) return hi; return v; }
inline float Rad(float deg) { return deg * kRadPerDeg; }
// Moves v towards the goal by at most d.
inline void Approach(F32& v, float goal, float d)
{
    if (v > goal) {
        v -= d;
        if (v < goal) v = goal;
    } else if (v < goal) {
        v += d;
        if (v > goal) v = goal;
    }
}

// Angles in radians. WrapPi gives -pi..pi; a value that is far out of range becomes 0.
inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -kPi) a += kTwoPi;
    while (a > kPi) a -= kTwoPi;
    return a;
}
inline float WrapPiN(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -kPi) a += kTwoPi;
    while (a > kPi) a -= kTwoPi;
    return a;
}
// Without the range test.
inline float WrapPiLoop(float a)
{
    while (a < -kPi) a += kTwoPi;
    while (a > kPi) a -= kTwoPi;
    return a;
}
inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return kPi * 0.5f;
        return -kPi * 0.5f;
    }
    return atan2f(y, x);
}
inline float Atan2N(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return kPi * 0.5f;
        return -kPi * 0.5f;
    }
    return atan2f(y, x);
}
inline float ACos(float c)
{
    if (!(c >= -1.0f)) c = -1.0f;
    if (!(c <= 1.0f)) c = 1.0f;
    return acosf(c);
}

// Components. Reading or writing one through these goes by the address of the vector, `v.y` by its name.
inline float X(const Vec3f& v) { return v.x; }
inline float Y(const Vec3f& v) { return v.y; }
inline float X(const Vec2f& v) { return v.x; }
inline float Y(const Vec2f& v) { return v.y; }
inline float Z(const Vec3f& v) { return v.z; }
inline Vec3f& Self(Vec3f& v) { return v; }
inline void SetX(Vec3f& v, float x) { v.x = x; }
inline void SetY(Vec3f& v, float y) { v.y = y; }
inline void SetZ(Vec3f& v, float z) { v.z = z; }
inline void SetYZ(Vec3f& v, float y, float z) { v.x = 0.0f; v.y = y; v.z = z; }
inline void AddX(Vec3f& v, float d) { v.x += d; }
inline void AddY(Vec3f& v, float d) { v.y += d; }
inline void AddZ(Vec3f& v, float d) { v.z += d; }
inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }

// Vector arithmetic
inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
inline Vec3f operator+(const Vec3f& v, float s) { return Vec3f(v.x + s, v.y + s, v.z + s); }
inline Vec3f operator-(const Vec3f& v, float s) { return Vec3f(v.x - s, v.y - s, v.z - s); }
inline Vec3f operator*(float s, const Vec3f& v) { return Vec3f(v.x * s, v.y * s, v.z * s); }
inline Vec3f operator/(const Vec3f& v, float s) { return v * (1.0f / s); }
inline Vec3f operator+=(Vec3f& v, float s) { v = v + s; return v; }
inline Vec3f operator-=(Vec3f& v, float s) { v = v - s; return v; }
inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
inline Vec3f operator/=(Vec3f& v, float s) { return v *= 1.0f / s; }
inline Vec2f operator*(const Vec2f& v, float s) { Vec2f r; r.x = v.x * s; r.y = v.y * s; return r; }
inline void Negate(Vec3f& v) { v = -v; }
inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
inline Vec3f Min(const Vec3f& a, const Vec3f& b) { return Vec3f(Min(a.x, b.x), Min(a.y, b.y), Min(a.z, b.z)); }
inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
inline Vec3f MinN(const Vec3f& a, const Vec3f& b) { return Vec3f(MinN(a.x, b.x), MinN(a.y, b.y), MinN(a.z, b.z)); }
inline Vec3f MaxN(const Vec3f& a, const Vec3f& b) { return Vec3f(MaxN(a.x, b.x), MaxN(a.y, b.y), MaxN(a.z, b.z)); }
inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
inline float DistSq(const Vec3f& a, const Vec3f& b) { return LenSq((a - b).Ref()); }
inline float LenSqXZ(const Vec3f& v) { return v.x * v.x + v.z * v.z; }
inline float LenXZ(const Vec3f& v) { return sqrtf(v.x * v.x + v.z * v.z); }
inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
// Normalize leaves a vector without length unchanged and returns false; NormFast does not test.
inline bool Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return false;
    v *= 1.0f / l;
    return true;
}
inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
inline Vec3f Unit(const Vec3f& v) { Vec3f r = v; NormFast(Self(r)); return r; }
inline Vec3f Reflect(const Vec3f& n, const Vec3f& v) { return n * (2.0f * Dot(n, v)) - v; }
// Heading of a direction: 0 along +z, pi / 2 along +x.
inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
inline float YawN(const Vec3f& v) { return Atan2N(v.x, v.z); }

// Axis-aligned box (descriptive name).
struct Aabb {
    Vec3f lo;
    Vec3f hi;       // 0x0C

    // References, not values: every call forms the address again, as the original does.
    const Vec3f& Lo() const { return lo; }
    const Vec3f& Hi() const { return hi; }
    void Set(const Vec3f& a, const Vec3f& b) { lo = a; hi = b; }
    void SetAround(const Vec3f& c, const Vec3f& e) { lo = c - e; hi = c + e; }
    void Add(const Vec3f& p) { lo = MinN(lo, p).Ref(); hi = MaxN(hi, p).Ref(); }
    void Grow(float r)
    {
        if (r != 0.0f) {
            lo.x -= r; lo.y -= r; lo.z -= r;
            hi.x += r; hi.y += r; hi.z += r;
        }
    }
    // The corners of the box moved by p.
    void At(const Vec3f& p, Vec3f& a, Vec3f& b) const { a = p + lo; b = p + hi; }
    bool Contains(const Vec3f& p) const
    {
        return !(p.x < Lo().x) && !(p.x > Hi().x) && !(p.y < Lo().y) && !(p.y > Hi().y) && !(p.z < Lo().z) && p.z <= Hi().z;
    }
    bool Overlaps(const Aabb& o) const
    {
        return !(Lo().x > o.Hi().x) && !(Hi().x < o.Lo().x) && !(Lo().y > o.Hi().y) && !(Hi().y < o.Lo().y) &&
               !(Lo().z > o.Hi().z) && Hi().z >= o.Lo().z;
    }
};
SIZE_CHECK(Aabb, 0x18);
OFFSET_CHECK(Aabb, hi, 0xC);

// Rectangle on the ground plane (descriptive name).
struct RectXZ {
    F32 minX, minZ, maxX, maxZ;

    RectXZ() {}
    RectXZ(float x0, float z0, float x1, float z1)
    {
        minX = x0;
        minZ = z0;
        maxX = x1;
        maxZ = z1;
    }
    void Set(float x0, float z0, float x1, float z1)
    {
        minX = x0;
        minZ = z0;
        maxX = x1;
        maxZ = z1;
    }
    float Width() const { return maxX - minX; }
    float Depth() const { return maxZ - minZ; }
    bool Overlaps(const RectXZ* r) const { return maxX >= r->minX && minX <= r->maxX && minZ <= r->maxZ && maxZ >= r->minZ; }
    bool Contains(const RectXZ& r) const { return r.minX >= minX && r.maxX <= maxX && r.minZ >= minZ && r.maxZ <= maxZ; }
};
SIZE_CHECK(RectXZ, 0x10);

// Sphere (descriptive name).
struct Sphere {
    Vec3f center;
    F32 radius;     // 0x0C
};
SIZE_CHECK(Sphere, 0x10);

// Plane: a point p is on it when Dot(n, p) + d is 0 (descriptive name).
struct Plane {
    Vec3f n;
    F32 d;          // 0x0C

    float Dist(const Vec3f& p) const { return (p * n).Ref().Sum() + d; }
};
SIZE_CHECK(Plane, 0x10);

// Line segment between two points (descriptive name).
struct Segment {
    Vec3f a;
    Vec3f b;        // 0x0C

    Segment() {}
    Segment(const Vec3f& p, const Vec3f& q) : a(p), b(q) {}
    void Set(const Vec3f& p, const Vec3f& q) { a = p; b = q; }
    // Point of the segment that is nearest to p.
    Vec3f Closest(const Vec3f& p) const
    {
        Vec3f d = b - a;
        float len = d.Ref().Length();
        if (len == 0.0f) return a;
        Vec3f n = d.Ref() * (1.0f / len);
        Vec3f w = p - a;
        float t = Dot(w, n);
        if (!(t >= 0.0f)) w = a;
        else if (!(t <= len)) w = b;
        else w = a + n * t;
        return w;
    }
    float DistSq(const Vec3f& p) const { return LenSq((p - Closest(p)).Ref()); }
};
SIZE_CHECK(Segment, 0x18);

#endif
