// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92100000,0x92102824=0
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92100000,0x92102824=1,0x92102850=0,a1+0=0x92200000,0x92205bf8=0x92300000,0x923001b0=1
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92100000,0x92102824=1,0x92102850=0,a1+0x31c=0
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92100000,0x92102824=1,0x92102850=1
// ppcdiff-run: --sane PPC_POKE=a1+0xf0=0x92100000,0x92102824=0 PPC_FEWVALS=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern float lbl_803D527C[];             // game time
void fn_8012BB9C(char* s, S32 alt);
float fn_8018CF54(float);                // sqrt
}
static inline U32 Exp(float f)
{
    union { F32 f; U32 u; } v;
    v.f = f;
    return (v.u >> 23) & 0xff;
}
static inline bool Tiny(float a, float b)
{
    U32 e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
static inline float Fabs(float x)
{
    union { F32 f; U32 u; } v;
    v.f = x;
    v.u &= 0x7fffffff;
    return v.f;
}
static inline S32 Trunc(float f)
{
    if ((*(unsigned*)&f & 0x7fffffffu) > 0x7f800000u)
        return (S32)0x80000000;
    if (f >= 2147483648.0f)
        return 0x7fffffff;
    if (f <= -2147483648.0f)
        return (S32)0x80000000;
    return (S32)f;
}
// Launch the player (*s) towards the point s+0x2f4 (not while the component's charge +0xf0 is both enabled and
// active): unless the power meter is in mode 1 the launch effect is started (time stamp +0x2ec when +0x31c); the
// unit direction to the point, raised by 0.6, times 7 is added to the player's velocity (+0x64).
extern "C" void fn_8012B850(char* s)
{
    char* h = F(GP(char), s, 0xf0);
    if (F(S32, h, 0x2824) != 0 && F(S32, h, 0x2850) != 0) return;
    if (F(S32, F(GP(char), F(GP(char), s, 0), 0x5bf8), 0x1b0) != 1) {
        if (F(S32, s, 0x31c) != 0) F(F32, s, 0x2ec) = lbl_803D527C[0];
        fn_8012BB9C(s, 0);
    }
    char* pl = F(GP(char), s, 0);
    float dx = F(F32, s, 0x2f4) - F(F32, pl, 0x34);
    float dy = F(F32, s, 0x2f8) - F(F32, pl, 0x38);
    float dz = F(F32, s, 0x2fc) - F(F32, pl, 0x3c);
    float len = fn_8018CF54(dx * dx + dy * dy + dz * dz);
    if (!Tiny(len, 1.0f)) {
        float inv = 1.0f / len;
        dx *= inv; dy *= inv; dz *= inv;
    }
    dy += 0.6f;
    dx *= 7.0f; dy *= 7.0f; dz *= 7.0f;
    pl = F(GP(char), s, 0);
    float vx = F(F32, pl, 0x64) + dx, vy = F(F32, pl, 0x68) + dy, vz = F(F32, pl, 0x6c) + dz;
    F(F32, pl, 0x64) = vx;
    F(F32, pl, 0x6c) = vz;
    F(F32, pl, 0x68) = vy;
}
