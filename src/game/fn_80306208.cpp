#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80406F6C;           // 2 pi
float acosf(float);                // acosf
float cosf(float);                // cosf
float sinf(float);                // sinf
}
struct Arc { F32 radius, amp; Vec3f center; S32 kind; F32 r, lo, hi; };           // 0x24 bytes
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline Vec3f Copy(const Vec3f& v) { return Vec3f(v.x, v.y, v.z); }
static inline float LenXZ(const Vec3f& d) { return sqrtf(d.x * d.x + d.z * d.z); }
static inline float Angle(const Vec3f& a, const Vec3f& b) { float k = (a * b).Ref().Sum(); if (k < -1.0f) k = -1.0f; if (k > 1.0f) k = 1.0f; return acosf(k); }
// Horizontal (xz) distance from the point (x, 0, z) to an arc: angle range lo .. hi measured from +x toward +z.
// Inside the range the nearest point is centre + radius * direction; outside it the original takes the unit-circle
// point (sin a, 0, cos a) of the nearer end angle, without centre or radius (kept as is).
extern "C" float fn_80306208(void*, Arc* arc, float x, float z)
{
    Vec3f c;
    Vec3f p(x, 0.0f, z);
    Vec3f d = p - Copy(arc->center);
    NormFast(d);
    c = Copy(arc->center) + d * arc->r;
    Vec3f az(0.0f, 0.0f, 1.0f);
    Vec3f ax(1.0f, 0.0f, 0.0f);
    float ang = Angle(ax, d);
    if ((az * d).Ref().Sum() < 0.0f) ang = lbl_80406F6C - ang;
    if (ang < arc->lo) ang += lbl_80406F6C;
    if (ang > arc->hi) {
        float over = ang - arc->hi;
        float under = ang - arc->lo - lbl_80406F6C;
        ang = arc->lo;
        if (over > under) ang = arc->hi;
        c.Set(sinf(ang), 0.0f, cosf(ang));
    }
    return LenXZ(p - c);
}
