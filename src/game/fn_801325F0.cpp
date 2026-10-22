// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=f1=0.016,f2=0.5,f3=1.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000,a1+0x27f0=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=f1=0.016,f2=3.0,f3=1.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0xc0400000,a1+0x27e8=0x3f800000,a1+0x27f0=0x3f000000
// ppcdiff-run: --sane PPC_ARGS=f1=0.0,f2=0.5,f3=1.0,f4=0.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=0.016,f2=5000.0,f3=1.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=0.016,f2=-5000.0,f3=1.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=1.0,f3=900.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=1.0,f2=1.0,f3=-900.0,f4=2.0,f5=0.7 PPC_POKE=a1+0x27ec=0x40800000,a1+0x27e8=0x3f800000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
}
static inline U32 Exp(float f)
{
    union { F32 f; U32 u; } v;
    v.f = f;
    return (v.u >> 23) & 0xff;
}
// The quotient b / a would overflow (or a is zero / denormal): compared by the float exponents, as the original does.
static inline bool Tiny(float a, float b)
{
    U32 e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
// An angle limited to +-1000 (else 0) and wrapped into -pi..pi.
static inline float Wrap(float a)
{
    if (OGt(a, 1000.0f) || !OGe(a, -1000.0f)) a = 0.0f;
    float pi = lbl_80406F68;
    if (!OGe(a, -pi)) {
        do a += lbl_80406F6C; while (OLt(a, -pi));
    }
    if (!OLe(a, pi)) {
        do a -= lbl_80406F6C; while (OGt(a, pi));
    }
    return a;
}
// Implicit spring step of the player's heading (s; owner at +0) towards the target heading +0x27ec: with
// t = +0x27e8 * dt, stiffness k, damping ratio z2 and the current turn rate `rate`, the new rate
// ((2 * z2 * +0x27f0 * t + rate * k) * k + error * t * +0x27e8) / (t^2 + 2 * z2 * k * t + k^2) goes to the owner's
// angular velocity y (+0x74; x and z cleared, all three when the quotient would overflow), and the owner's
// heading +0x36c becomes cur + rate * t, wrapped.
extern "C" void fn_801325F0(char* s, float dt, float cur, float rate, float k, float z2)
{
    float e = Wrap(F(F32, s, 0x27ec) - cur);
    float w = F(F32, s, 0x27e8);
    float two = z2 + z2;
    float t = w * dt;
    float den = t * t + (two * k * t + k * k);
    float num = (two * F(F32, s, 0x27f0) * t + rate * k) * k + e * t * w;
    char* own = F(GP(char), s, 0);
    if (Tiny(den, num)) {
        F(F32, own, 0x70) = 0.0f;
        F(F32, own, 0x78) = 0.0f;
        F(F32, own, 0x74) = 0.0f;
    } else {
        F(F32, own, 0x70) = 0.0f;
        F(F32, own, 0x78) = 0.0f;
        F(F32, own, 0x74) = num / den;
    }
    own = F(GP(char), s, 0);
    F(F32, own, 0x36c) = Wrap(F(F32, own, 0x74) * t + cur);
}
