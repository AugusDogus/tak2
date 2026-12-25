// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=f1=0.016,f2=0.5,f3=1.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000,a1+0x27f0=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=f1=0.016,f2=3.0,f3=1.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0xc0400000,a1+0x27e8=0x3f800000,a1+0x27f0=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=f1=0.0,f2=0.5,f3=1.0,f4=0.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=0.016,f2=5000.0,f3=1.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=0.016,f2=-5000.0,f3=1.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=1.0,f3=900.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=1.0,f3=-900.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000
#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_80406F68;             // pi
extern "C" F32 lbl_80406F6C;             // 2 pi
struct V3 {
    F32 x, y, z;
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
// An angle limited to +-1000 (else 0) and wrapped into -pi..pi.
static inline float WrapPi(float t)
{
    if (t > 1000.0f || !(t >= -1000.0f)) t = 0.0f;
    while (t < -lbl_80406F68) t += lbl_80406F6C;
    while (t > lbl_80406F68) t -= lbl_80406F6C;
    return t;
}
struct Pl { char p0[0x70]; V3 vel; char p7c[0x36c - 0x7c]; F32 yaw; void SetYaw(float t) { yaw = t; } };
struct State { GP(Pl) pl; char p4[0x27e8 - 4]; F32 stiff, goal, goalRate; };
// Implicit spring step of the player's heading (s; owner at +0) towards the target heading +0x27ec: with
// t = +0x27e8 * dt, stiffness k, damping ratio z2 and the current turn rate `rate`, the new rate
// ((2 * z2 * +0x27f0 * t + rate * k) * k + error * t * +0x27e8) / (t^2 + 2 * z2 * k * t + k^2) goes to the owner's
// angular velocity y (+0x74; x and z cleared, all three when the quotient would overflow), and the owner's
// heading +0x36c becomes cur + rate * t, wrapped.
extern "C" void fn_801325F0(State* s, float dt, float cur, float rate, float k, float z2)
{
    float e = s->goal - cur;
    e = WrapPi(e);
    float t = s->stiff * dt;
    float den = k * k + 2.0f * z2 * k * t + t * t;
    float num = (2.0f * z2 * s->goalRate * t + rate * k) * k + e * t * s->stiff;
    if (IsZero(den, num))
        s->pl->vel.Zero();
    else
        s->pl->vel.Set(0.0f, num / den, 0.0f);
    s->pl->SetYaw(WrapPi(s->pl->vel.y * t + cur));
}
