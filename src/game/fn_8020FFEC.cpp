#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8018D424(float);   // sinf
float fn_8018D25C(float);   // cosf
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b) {
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) {
    Vec3f r;
    SetCross(r, a, b);
    return r;
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Rotates v about the unit axis by the angle (Rodrigues' formula).
extern "C" Vec3f fn_8020FFEC(float ang, const Vec3f& v, const Vec3f& axis)
{
    float s = fn_8018D424(ang);
    float c = fn_8018D25C(ang);
    return v * c + axis * (1.0f - c) * Dot(axis, v) + Cross(axis, v) * s;
}
