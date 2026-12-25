#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F88;                 // degrees to radians
extern F32 lbl_80406F8C;                 // radians to degrees
void MathUtil__OffsetPointXZByAngle(float, float, Vec3f*, Vec3f*);   // in a1=3 out a2=3   (direction of a heading in degrees)
float acosf(float);                // acos
float cosf(float);                // cos
float sinf(float);                // sin
}
struct Rot33 : Mtx33 {
    void SetEuler(const Vec3f& ang)
    {
        float a0 = ang.x;
        float s0 = sinf(a0), c0 = cosf(a0);
        float a1 = ang.y;
        float s1 = sinf(a1), c1 = cosf(a1);
        float a2 = ang.z;
        float s2 = sinf(a2), c2 = cosf(a2);
        m[0] = c1 * c2;
        m[1] = s2;
        m[2] = -s1 * c2;
        m[3] = -c0 * c1 * s2 + s0 * s1;
        m[4] = c0 * c2;
        m[5] = c0 * s1 * s2 + s0 * c1;
        m[6] = s0 * c1 * s2 + c0 * s1;
        m[7] = -s0 * c2;
        m[8] = -s0 * s1 * s2 + c0 * c1;
    }
};
struct Actor {
    char p0[0x40];
    Rot33 rot;                           // +0x40
    char p64[0x308];
    F32 yaw;                             // +0x36c
};
struct Rider {
    GP(Actor) owner;
    char p4[0x1bc];
    Vec3f normals[6];                    // +0x1c0
    U32 next, count;                     // +0x208
};
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float Clamp(float v)
{
    if (!(v >= -1.0f)) v = -1.0f;
    if (!(v <= 1.0f)) v = 1.0f;
    return v;
}
// Player state: align the body with the ground. The contact normals collected this frame (s+0x1c0, count s+0x20c) are
// averaged; pitch and roll are the normal's lean along and across the facing (yaw pl+0x36c), and the player's matrix
// (pl+0x40) is rebuilt from the three angles.
extern "C" void fn_8015A42C(Rider* s)
{
    Vec3f ang;
    PORT_TEMP0(Vec3f, zero);
    PORT_TEMP0(Vec3f, dir);
    Vec3f n;
    Zero(n);
    for (U32 i = 0; i < s->count; i++) n += s->normals[i];
    n *= 1.0f / (float)s->count;
    Zero(zero);
    float deg = s->owner->yaw * lbl_80406F8C;
    MathUtil__OffsetPointXZByAngle(deg, 1.0f, &zero, &dir);
    SetY(dir, 0.0f);
    ang.Set(dir.x, dir.y, dir.z);
    float pitch = 90.0f - acosf(Clamp(Dot(n, ang))) * lbl_80406F8C;
    MathUtil__OffsetPointXZByAngle(deg + 90.0f, 1.0f, &zero, &dir);
    SetY(dir, 0.0f);
    ang.Set(dir.x, dir.y, dir.z);
    float roll = acosf(Clamp(Dot(n, ang))) * lbl_80406F8C - 90.0f;
    ang.Set(pitch * lbl_80406F88, s->owner->yaw, roll * lbl_80406F88);
    s->owner->rot.SetEuler(ang);
}
