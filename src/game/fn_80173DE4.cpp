#include "port/types.h"
#include "math/vec.h"
extern "C" float fn_8018BDD4(float);     // acosf
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    Self(r).Set(a.y * b.z - b.y * a.z, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y);
    return r;
}
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = Self(v).Length(); Self(v) *= 1.0f / l; return v; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float Clamp(float v, float lo, float hi)
{
    if (!(v >= lo)) v = lo;
    if (!(v <= hi)) v = hi;
    return v;
}
struct Rot33 {
    F32 m[9];
    void SetRow(int k, const Vec3f& v) { m[k * 3] = v.x; m[k * 3 + 1] = v.y; m[k * 3 + 2] = v.z; }
};
struct Player { char pad[0x40]; Rot33 rot; char pad64[0x36c - 0x64]; F32 yaw; };
struct Ride { GP(Player) player; };

// Build the player's orientation from a forward vector and an up hint: yaw (+0x36c) from the flattened forward,
// rows of the +0x40 matrix = forward, side x forward, forward x up, normalised.
extern "C" void fn_80173DE4(Ride* s, Vec3f dir, Vec3f up)
{
    Vec3f flat, axis, side;
    NormFast(dir);
    NormFast(up);
    flat = dir;
    Self(flat).y = 0.0f;
    NormFast(flat);
    axis.Set(1.0f, 0.0f, 0.0f);
    s->player->yaw = fn_8018BDD4(Clamp(Dot(flat, axis), -1.0f, 1.0f));
    if (!(Self(flat).z < 0.0f)) s->player->yaw = -s->player->yaw;
    s->player->rot.SetRow(0, dir);
    side = Unit(Cross(dir, up));
    s->player->rot.SetRow(1, Unit(Cross(side, dir)));
    s->player->rot.SetRow(2, side);
}
