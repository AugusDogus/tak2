// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0xb8=0,a1+0x78=0x3dcccccd,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x41200000,a1+0x6c=0x3f800000,a1+0x70=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=-0.5 PPC_POKE=a1+0xb8=0,a1+0x78=0x3dcccccd,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x41200000,a1+0x6c=0x3f800000,a1+0x70=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=-0.5 PPC_POKE=a1+0xb8=0,a1+0x78=0x3f800000,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x447a0000,a1+0x6c=0x3f800000,a1+0x70=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0xb8=0,a1+0x78=0xbf800000,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x447a0000,a1+0x6c=0x3f800000,a1+0x70=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=f1=0.05 PPC_POKE=a1+0xb8=0x40000000,a1+0x78=0x3dcccccd,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x41200000
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0xb8=0x40000000,a1+0x78=0x3dcccccd,0x804050A8=0x42b40000,0x804050AC=0x42b40000,0x804050B0=0x41200000
// ppcdiff-run: --sane PPC_ARGS=f1=2.5 PPC_POKE=a1+0xb8=0,a1+0x78=0x40400000,0x804050A8=0x41200000,0x804050AC=0x42b40000
// ppcdiff-run: --sane PPC_ARGS=f1=-2.5 PPC_POKE=a1+0xb8=0,a1+0x78=0xc0400000,0x804050A8=0x41200000,0x804050AC=0x42b40000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F88;                 // degrees -> radians
extern F32 lbl_80406F8C;                 // radians -> degrees
extern F32 lbl_804050A8, lbl_804050AC;   // lean limits in degrees (with / against the push)
extern F32 lbl_804050B0;                 // push strength
float fn_8018D25C(float);
float fn_8018D424(float);
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Player push on a seesaw-like prop (s): the input x (clamped to +-0.8, times 1.25) is ignored while the stall
// flag 0x40000000 of +0xb8 is set (the flag clears once the input drops under 0.1). Within the lean limits for
// the push direction (angle +0x78) the push +0xb0 / +0xb4 is x * strength along the lean; it is cancelled when it
// works against the motion (+0x6c, +0x70) by more than half the strength, and a counter-motion under -100 beyond
// 40 degrees of lean sets the stall flag.
extern "C" void fn_800B01E0(char* s, float x)
{
    if (OGt(x, 0.8f)) x = 0.8f;
    else if (!OGe(x, -0.8f)) x = -0.8f;
    U32 fl = F(U32, s, 0xb8);
    x = x * 1.25f;
    if (fl & 0x40000000) {
        if (!OGe(Fabs(x), 0.1f)) F(U32, s, 0xb8) = fl & ~0x40000000u;
        else x = 0.0f;
    }
    F(F32, s, 0xb4) = 0.0f;
    F(F32, s, 0xb0) = 0.0f;
    float deg = F(F32, s, 0x78) * lbl_80406F8C;
    float lo, hi;
    if (!OGe(x, 0.0f)) lo = lbl_804050AC; else lo = lbl_804050A8;
    lo = -lo;
    if (!OGe(x, 0.0f)) hi = lbl_804050A8; else hi = lbl_804050AC;
    if (OLt(deg, lo)) return;
    if (OGt(deg, hi)) return;
    float px = x * lbl_804050B0 * fn_8018D25C(F(F32, s, 0x78));
    float sn = fn_8018D424(F(F32, s, 0x78));
    float k = lbl_804050B0;
    F(F32, s, 0xb0) = px;
    float py = x * k * sn;
    F(F32, s, 0xb4) = py;
    float d = F(F32, s, 0xb0) * F(F32, s, 0x6c) + py * F(F32, s, 0x70);
    if (!OGe(d, k * -0.5f)) {
        F(F32, s, 0xb4) = 0.0f;
        F(F32, s, 0xb0) = 0.0f;
    }
    if (!OGe(d, -100.0f) && !OLe(Fabs(F(F32, s, 0x78)), lbl_80406F88 * 40.0f)) F(U32, s, 0xb8) |= 0x40000000;
}
