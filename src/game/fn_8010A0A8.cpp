#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
float atan2f(float, float);         // atan2
float expf(float);                // exp
}
struct Clock { F32 dt; F32 rest[3]; };
extern "C" Clock lbl_803D5278;
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Y(const Vec3f& v) { return v.y; }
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
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
// Air steering toward the landing goal: from the remaining fall time, the horizontal distance and the air drag, finds
// the heading and the (limited) acceleration that lands on the goal. Returns 0 without time or direction.
extern "C" int fn_8010A0A8(Steer* s, F32* yaw, F32* accel)
{
    float vy = s->o->airVel.y;
    float disc = vy * vy + 2.0f * s->o->gravity * (s->o->airPos.y - Y(s->goal));
    if (disc < 0.0f) return 0;
    float t = (vy + sqrtf(disc)) / s->o->gravity;
    if (t <= 2.0f * lbl_803D5278.dt) return 0;
    if (!(t > 20.0f * lbl_803D5278.dt)) s->active = 0;
    Vec3f d = s->goal - s->o->airPos;
    SetY(d, 0.0f);
    float dist = d.Length();
    float along;
    if (!IsZero(dist, 1.0f)) {
        d *= 1.0f / dist;
        along = Dot(d, s->o->airVel);
    } else {
        d = s->o->vel;
        SetY(d, 0.0f);
        float len = d.Length();
        along = len;
        if (IsZero(len, 1.0f)) return 0;
        d *= 1.0f / len;
    }
    float k = (1.0f - expf(-t / s->cfg->drag->lag)) * s->cfg->drag->lag;
    float den = t - k;
    float num = dist - along * k;
    if (IsZero(den, num)) return 0;
    *accel = num / den;
    float lim = s->scale * s->cfg->drag->maxAccel;
    if (*accel > lim) *accel = lim;
    else if (!(*accel >= -lim)) *accel = -lim;
    *yaw = Yaw(d);
    return 1;
}
