// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0xb8=0,a1+0x78=0x3dcccccd,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x41200000,a1+0x6c=0x3f800000,a1+0x70=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=-0.5 PPC_POKE=a1+0xb8=0,a1+0x78=0x3dcccccd,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x41200000,a1+0x6c=0x3f800000,a1+0x70=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=-0.5 PPC_POKE=a1+0xb8=0,a1+0x78=0x3f800000,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x447a0000,a1+0x6c=0x3f800000,a1+0x70=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0xb8=0,a1+0x78=0xbf800000,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x447a0000,a1+0x6c=0x3f800000,a1+0x70=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=0.05 PPC_POKE=a1+0xb8=0x40000000,a1+0x78=0x3dcccccd,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x41200000
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0xb8=0x40000000,a1+0x78=0x3dcccccd,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x41200000
// ppcdiff-run: --sane PPC_ARGS=f1=2.5 PPC_POKE=a1+0xb8=0,a1+0x78=0x40400000,0x804050A8=0x41200000,0x804050AC=0x42b40000
// ppcdiff-run: --sane PPC_ARGS=f1=-2.5 PPC_POKE=a1+0xb8=0,a1+0x78=0xc0400000,0x804050A8=0x41200000,0x804050AC=0x42b40000
#include "port/types.h"
extern "C" {
extern F32 lbl_80406F88;                 // degrees -> radians
extern F32 lbl_80406F8C;                 // radians -> degrees
extern F32 lbl_804050A8, lbl_804050AC;   // lean limits in degrees (with / against the push)
extern F32 lbl_804050B0;                 // push strength
float fn_8018D25C(float);
float fn_8018D424(float);
}
struct Vec2 {
    F32 x, y;
    Vec2() {}
    Vec2(float ax, float ay) { x = ax; y = ay; }
    void Set(float ax, float ay) { x = ax; y = ay; }
    void Zero() { y = 0.0f; x = 0.0f; }
    float Dot(const Vec2& o) const { return x * o.x + y * o.y; }
};
struct Seesaw {
    char p0[0x6c];
    Vec2 vel;
    char p74[4];
    F32 angle;
    char p7c[0xb0 - 0x7c];
    Vec2 push;
    U32 flags;
};
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Player push on a seesaw-like prop (s): the input x (clamped to +-0.8, times 1.25) is ignored while the stall
// flag 0x40000000 of +0xb8 is set (the flag clears once the input drops under 0.1). Within the lean limits for
// the push direction (angle +0x78) the push +0xb0 / +0xb4 is x * strength along the lean; it is cancelled when it
// works against the motion (+0x6c, +0x70) by more than half the strength, and a counter-motion under -100 beyond
// 40 degrees of lean sets the stall flag.
extern "C" void fn_800B01E0(Seesaw* s, float x)
{
    if (x > 0.8f) x = 0.8f;
    else if (!(x >= -0.8f)) x = -0.8f;
    x *= 1.25f;
    if (s->flags & 0x40000000) {
        if (!(Fabs(x) >= 0.1f)) s->flags &= ~0x40000000;
        else x = 0.0f;
    }
    s->push.Zero();
    float deg = s->angle * lbl_80406F8C;
    float lo = -(!(x >= 0.0f) ? lbl_804050AC : lbl_804050A8);
    float hi = !(x >= 0.0f) ? lbl_804050A8 : lbl_804050AC;
    if (deg < lo || deg > hi) return;
    s->push.Set(x * lbl_804050B0 * fn_8018D25C(s->angle), x * lbl_804050B0 * fn_8018D424(s->angle));
    float d = s->push.Dot(s->vel);
    if (!(d >= lbl_804050B0 * -0.5f)) s->push.Zero();
    if (!(d >= -100.0f) && !(Fabs(s->angle) <= lbl_80406F88 * 40.0f)) s->flags |= 0x40000000;
}
