#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
struct Actor {
    U32 id; char pad4[0x34 - 4]; Vec3f pos;
    const Vec3f& Pos() const { return pos; }
};
struct Seek {
    Vec3f pos; F32 yaw; F32 pitch; F32 range; F32 best; F32 hyst; F32 yawCone; F32 pitchCone; GP(Actor) cur; GP(Actor) sticky;
};
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
float fn_8018C24C(float, float);   // atan2f
int fn_800D7A8C(Actor*, Actor*);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float Pitch(const Vec3f& v) { return Atan2(-v.y, fn_8018CF54(v.x * v.x + v.z * v.z)); }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Target selection: keep `a` when it is closer than the current best (with hysteresis against the
// current target) and inside the yaw and pitch cones.
extern "C" void fn_8007E458(Seek* s, Actor* a)
{
    Vec3f d = a->Pos() - s->pos;
    float dist2 = LenSq(d);
    float best = s->best;
    if (s->sticky && s->cur) {
        if (fn_800D7A8C(a, s->cur)) best = s->hyst;
        else if (fn_800D7A8C(s->cur, a)) return;
        else best = s->best;
    }
    if (!(dist2 < best)) return;
    float dy = WrapPi(s->yaw - Yaw(d));
    if (!(__builtin_fabsf(dy) < s->yawCone)) return;
    float dp = WrapPi(s->pitch - Pitch(d));
    if (!(__builtin_fabsf(dp) < s->pitchCone)) return;
    s->cur = a;
    s->best = dist2;
}
