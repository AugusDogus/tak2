// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Clock { F32 dt; S32 ticks; F32 time; };
struct Pad { char pad0[8]; F32 steer; };
struct Mover {
    char pad0[0xa0];
    VS8(a) VS7(b) virtual void SetLean(float); virtual void SetTurn(float);   // vtable at +0xa0
};
struct Motion : Mover {
    char pada4[0xd0 - 0xa4];
    F32 turn;                // +0xd0
};
struct Rot33 : Mtx33 {
    Vec3f Row(int i) const { return Vec3f(m[i * 3], m[i * 3 + 1], m[i * 3 + 2]); }
};
struct Body {
    char pad0[0x40];
    Rot33 rot;               // +0x40
    Vec3f vel;               // +0x64
    char pad70[0x40c - 0x70];
};
struct Throne : Body, Motion {   // Motion at +0x40c
    char pad4e0[0x62c - 0x4e0];
    GP(Pad) pad;             // +0x62c
    char pad630[0x654 - 0x630];
    S32 active;              // +0x654
    char pad658[0x67c - 0x658];
    S32 resetting;           // +0x67c
    F32 resetTime;           // +0x680
    F32 f684, f688, f68c;
    S32 f690;
    F32 speed;               // +0x694
    F32 f698, f69c, f6a0;
    S32 f6a4;
    char pad6a8[0x6b4 - 0x6a8];
    F32 f6b4, f6b8, f6bc, f6c0, f6c4, f6c8, f6cc, f6d0, f6d4, f6d8;
};
extern "C" {
extern Clock lbl_803D5278;     // frame time
void fn_800F4164(Throne*);
void fn_800F42A4(Throne*);
int fn_800543DC(Pad*, int, int);
}
static inline float Clamp(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
static inline float Clamp1(float v, float lo, float hi)
{
    if (!(v >= lo)) v = lo;
    else if (!(v <= hi)) v = hi;
    return v;
}
static inline const Vec3f& Self(const Vec3f& v) { return v; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void Approach(F32& v, float to, float step)
{
    if (v > to) {
        v -= step;
        if (v < to) v = to;
    } else if (v < to) {
        v += step;
        if (v > to) v = to;
    }
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = Self(v).Length(); Self(v) *= 1.0f / l; return v; }

// Per-frame update of the glider-style steering block (tilt +0x694, flaps +0x688/+0x68c).
extern "C" void fn_800F3940(Throne* o)
{
    if (o->resetting) {
        o->resetTime += lbl_803D5278.dt;
        if (o->resetTime > 0.5f) fn_800F4164(o);
    }
    if (o->active) {
        Vec3f up(0.0f, 1.0f, 0.0f);
        Vec3f fwd, side;
        fwd = o->rot.Row(2);
        side = o->rot.Row(0);
        float d = -Dot(fwd, up);
        if (d > 0.0f) o->speed = (o->speed + d * o->f6c0) * o->f6c4;
        else o->speed = (o->speed + d * o->f6bc) * o->f6c4;
        o->speed = Clamp(o->speed, o->f6cc, o->f6d0);
        fn_800F42A4(o);
        if (o->pad && !o->f6a4) {
            Approach(o->f688, Clamp1(o->pad->steer * -0.5f + 0.5f, 0.1f, 1.0f), lbl_803D5278.dt * 2.0f);
            Approach(o->f68c, Clamp(Dot(side, Unit(o->vel)) * 30.0f, -1.0f, 1.0f) * 0.5f + 0.5f, lbl_803D5278.dt * 1.4f);
            o->f6b4 = o->pad->steer;
            if (o->f6b4 < 0.0f) o->f6b4 *= o->f6d4;
            else if (o->f6b4 > 0.0f) o->f6b4 *= o->f6d8;
            if (o->speed + o->f6b4 < 1.0f) o->f6b4 = 0.0f;
            if (fn_800543DC(o->pad, 0, 1)) o->f6a4 = 1;
        }
        o->f684 = o->speed;
        o->turn = o->speed + o->f6b4;
        o->SetTurn(o->turn);
        o->SetLean(o->speed + o->f6b4);
        o->f6b4 = 0.0f;
    }
}
