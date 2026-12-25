#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F88;                 // degrees to radians
extern F32 lbl_80406F8C;                 // radians to degrees
void MathUtil__OffsetPointXZByAngle(float, float, Vec3f*, Vec3f*);   // in a1=3 out a2=3   (direction of a heading in degrees)
float acosf(float);                // acos
float cosf(float);                // cos
}
struct Ride {
    char pad0[0x998];
    U32 slopeFlags;                      // +0x998  1 = across negative, 2 = along negative
    char pad99c[0x9f4 - 0x99c];
    F32 across, along;                   // +0x9f4 degrees
};
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline float ACos(float d)
{
    if (!(d >= -1.0f)) d = -1.0f;
    if (!(d <= 1.0f)) d = 1.0f;
    return acosf(d);
}
// Board ride: slope of the ground (normal n) under a board heading `yaw`, in degrees across and along the heading. The
// cosines are computed but not used.
extern "C" void fn_80175EEC(Ride* s, Vec3f* n, float yaw)
{
    Vec3f side, fwd;
    PORT_TEMP0(Vec3f, zero);
    PORT_TEMP0(Vec3f, dir);
    float deg = yaw * lbl_80406F8C;
    Zero(zero);
    MathUtil__OffsetPointXZByAngle(deg + 90.0f, 1.0f, &zero, &dir);
    SetY(dir, 0.0f);
    side.Set(dir.x, dir.y, dir.z);
    NormFast(side);
    MathUtil__OffsetPointXZByAngle(deg, 1.0f, &zero, &dir);
    SetY(dir, 0.0f);
    fwd.Set(dir.x, dir.y, dir.z);
    NormFast(fwd);
    float dSide = Dot(side, *n);
    float dFwd = Dot(fwd, *n);
    float a = ACos(dSide) * lbl_80406F8C;
    if (!(a <= 90.0f)) a = 180.0f - a;
    a = 90.0f - a;
    float b = ACos(dFwd) * lbl_80406F8C;
    if (!(b <= 90.0f)) b = 180.0f - b;
    b = 90.0f - b;
    if (!(dSide >= 0.0f)) {
        a = -a;
        s->slopeFlags |= 1;
        cosf(a * lbl_80406F88);
    } else {
        s->slopeFlags &= ~1;
        cosf(a * lbl_80406F88);
    }
    if (!(dFwd >= 0.0f)) {
        b = -b;
        s->slopeFlags |= 2;
        cosf(b * lbl_80406F88);
    } else {
        s->slopeFlags &= ~2;
        cosf(b * lbl_80406F88);
    }
    s->across = a;
    s->along = b;
}
