#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F88;           // degrees to radians
extern F32 lbl_80406F8C;           // radians to degrees
void MathUtil__OffsetPointXZByAngle(float, float, Vec3f*, Vec3f*);   // in a1=3 out a2=3   (direction of a heading in degrees)
float acosf(float);                // acos
float cosf(float);                // cos
float sinf(float);                // sin
}
struct M33 {
    F32 m[9];
    void SetEuler(const Vec3f& a)
    {
        float x = a.x;
        float sa = sinf(x), ca = cosf(x);
        float y = a.y;
        float sb = sinf(y), cb = cosf(y);
        float z = a.z;
        float sc = sinf(z), cc = cosf(z);
        m[0] = cb * cc;
        m[1] = sc;
        m[2] = -sb * cc;
        m[3] = -ca * cb * sc + sa * sb;
        m[4] = ca * cc;
        m[5] = ca * sb * sc + sa * cb;
        m[6] = sa * cb * sc + ca * sb;
        m[7] = -sa * cc;
        m[8] = -sa * sb * sc + ca * cb;
    }
};
struct Player {
    char pad0[0x40];
    M33 rot;                             // +0x40
    char pad64[0x36c - 0x64];
    F32 heading;                         // +0x36c
};
struct Ride {
    GP(Player) player;
    char pad4[0x954 - 4];
    S32 grounded;                        // +0x954
    char pad958[0x9d0 - 0x958];
    F32 pitch, roll;                     // +0x9d0 degrees
};
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float ACos(float d)
{
    if (!(d >= -1.0f)) d = -1.0f;
    if (!(d <= 1.0f)) d = 1.0f;
    return acosf(d);
}
// Board ride: tilt the rider to the ground normal n. On the ground pitch and roll (degrees) come from the normal's lean
// along and across the heading; with `smooth` the pitch moves at most 30 degrees per second. The rider's matrix is
// rebuilt from pitch, heading and roll.
extern "C" void fn_801757F4(Ride* s, Vec3f* n, float heading, float dt, int smooth)
{
    Vec3f a;
    float pitch, roll;
    if (s->grounded) {
        PORT_TEMP0(Vec3f, zero);
        PORT_TEMP0(Vec3f, dir);
        Zero(zero);
        float yaw = s->player->heading * lbl_80406F8C;
        MathUtil__OffsetPointXZByAngle(yaw, 1.0f, &zero, &dir);
        SetY(dir, 0.0f);
        a.Set(dir.x, dir.y, dir.z);
        pitch = 90.0f - ACos(Dot(*n, a)) * lbl_80406F8C;
        MathUtil__OffsetPointXZByAngle(yaw + 90.0f, 1.0f, &zero, &dir);
        SetY(dir, 0.0f);
        a.Set(dir.x, dir.y, dir.z);
        roll = ACos(Dot(*n, a)) * lbl_80406F8C - 90.0f;
    } else {
        pitch = s->pitch;
        roll = s->roll;
    }
    float diff = s->pitch - pitch;
    if (smooth && !(__builtin_fabsf(diff) <= dt * 30.0f)) {
        if (!(diff >= 0.0f)) pitch = dt * 30.0f;
        else pitch = dt * -30.0f;
        if (!(__builtin_fabsf(pitch) <= __builtin_fabsf(diff))) pitch = diff;
        s->pitch += pitch;
    } else {
        s->pitch = pitch;
    }
    s->roll = roll;
    a.Set(s->pitch * lbl_80406F88, s->player->heading, s->roll * lbl_80406F88);
    s->player->rot.SetEuler(a);
}
