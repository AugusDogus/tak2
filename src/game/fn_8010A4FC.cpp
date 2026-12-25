#include "port/types.h"
#include "math/vec.h"
extern "C" float expf(float);     // exp
static inline void SetY(Vec3f& v, float k) { v.y = k; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
struct Player {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    char p40[0x64 - 0x40];
    Vec3f vel;                           // +0x64
    char p70[0x2d4 - 0x70];
    F32 gravity;                         // +0x2d4
    char p2d8[0x374 - 0x2d8];
    Vec3f airPos;                        // +0x374
    char p380[0x3a4 - 0x380];
    Vec3f airVel;                        // +0x3a4
};
struct AirDrag { char p0[8]; F32 lag; char pc[4]; F32 maxAccel; };
struct Config { char p0[0x12c]; GP(AirDrag) drag; };
struct Steer {
    GP(Player) o;
    char p4[0xf0 - 4];
    GP(Config) cfg;                      // +0xf0
    char pf4[0x15c - 0xf4];
    Vec3f goal;                          // +0x15c
    F32 scale;                           // +0x168
    F32 yaw;
    S32 active;                          // +0x170
};
// Can the falling player still reach the goal? True when the horizontal distance left after the fall (under air drag)
// is within the steering allowance: rate per second of undragged time, or slack beyond it.
extern "C" int fn_8010A4FC(Steer* s, Vec3f* goal, float minDrop, float rate, float slack)
{
    if (minDrop <= 0.0f || rate <= 0.0f || slack < 0.0f) return 0;
    float vy = s->o->vel.y;
    float h = s->o->pos.y - goal->y + 0.5f * vy * vy / s->o->gravity;
    if (h < minDrop) return 0;
    float t = (vy + sqrtf(2.0f * s->o->gravity * h)) / s->o->gravity;
    if (!(t >= 0.0f)) return 0;
    Vec3f d(goal->x - s->o->pos.x, 0.0f, goal->z - s->o->pos.z);
    float dist = d.Length();
    float along;
    if (!IsZero(dist, 1.0f)) {
        d *= 1.0f / dist;
        along = Dot(d, s->o->vel);
    } else {
        d.Set(s->o->vel.x, 0.0f, s->o->vel.z);
        float len = d.Length();
        along = len;
        if (IsZero(len, 1.0f)) return 1;
        d *= 1.0f / len;
    }
    float k = (1.0f - expf(-t / s->cfg->drag->lag)) * s->cfg->drag->lag;
    float den = t - k;
    float num = dist - along * k;
    if (!IsZero(den, num) && !(__builtin_fabsf(num / den) > rate)) return 1;
    return __builtin_fabsf(rate * den - num) <= slack;
}
