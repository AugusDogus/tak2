#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F6C;           // 2 pi
extern const F32 lbl_80406F88;           // degrees to radians
float atan2f(float, float);         // atan2
}
struct Hud { char pad[0x84]; S32 on; };
extern "C" GP(Hud) gCameraMgr;
struct Model { char pad[0x104]; U32 flags; };
struct Obj { char pad[0x34]; Vec3f pos; char p40[0x40]; GP(Model) model; char p84[0x2e8]; F32 yaw; };
struct Ovr {
    char pad[0x10]; GP(Obj) player; char p14[0xc]; Vec3f look, eye; char p38[0x7c];
    S32 on; F32 time, sweep, left; char pc4[4]; Vec3f from;
};
static inline float WrapPi(float a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Fabs(float x) { return x < 0.0f ? -x : x; }
static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline void AddY(Vec3f& v, float k) { v.y += k; }
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
// Camera mode start: swing from the current eye (s+0x2c) around the player (s+0x10, aim point 0.5 above the origin).
// s+0xbc / +0xc0 = signed angle to sweep between the player's facing and the eye direction: taken the long way round
// (+-360 degrees) when the eye is within 90 degrees of straight ahead, otherwise the short way at half the duration
// (s+0xb8 = 4 -> 2). Marks the player's model (flag 0x20000) and remembers the start eye at s+0xc8.
extern "C" int fn_801039E4(Ovr* s)
{
    gCameraMgr->on = 0;
    s->on = 1;
    s->time = 4.0f;
    Vec3f aim = s->player->pos;
    AddY(aim, 0.5f);
    Vec3f d;
    d = aim - s->eye;
    NormFast(d);
    float ang = WrapPi(Yaw(d));
    float yaw = WrapPi(s->player->yaw);
    s->sweep = yaw - ang;
    s->sweep = WrapPi(s->sweep);
    if (!(Fabs(s->sweep) >= 90.0f * lbl_80406F88)) {
        if (!(s->sweep >= 0.0f)) s->sweep -= 360.0f * lbl_80406F88;
        else s->sweep += 360.0f * lbl_80406F88;
    } else {
        s->time *= 0.5f;
    }
    s->left = s->sweep;
    s->player->model->flags |= 0x20000;
    s->from = s->eye;
}
