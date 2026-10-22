// ppcdiff-plain: off the entry count is random; the explicit runs set it
// ppcdiff-run: --sane PPC_POKE=a1+0x174=3,a1+0x170=0x92100000 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x174=4,a1+0x170=0x92100000,a1+0=0x92200000,0x92200034=0,0x92200038=0,0x9220003c=0,0x9220036c=0x3f000000,0x92100000=0x3f800000,0x92100004=0,0x92100008=0x40000000,0x92100020=0x40000000,0x92100024=0,0x92100028=0x3f800000,0x92100040=0x40400000,0x92100044=0x3f800000,0x92100048=0x40400000,0x92100060=0x41f00000 PPC_RETF=fn_800F647C=20.0
// ppcdiff-run: --sane PPC_POKE=a1+0x174=4,a1+0x170=0x92100000,a1+0=0x92200000,0x92200034=0,0x92200038=0,0x9220003c=0,0x9220036c=0x44fa0000,0x92100000=0x3f800000,0x92100004=0,0x92100008=0x40000000,0x92100020=0x40000000,0x92100024=0,0x92100028=0x3f800000,0x92100040=0x40400000,0x92100044=0x3f800000,0x92100048=0x40400000
// ppcdiff-run: --sane PPC_POKE=a1+0x174=4,a1+0x170=0x92100000,a1+0=0x92200000,0x92200034=0,0x92200038=0,0x9220003c=0,0x9220036c=0xc0e00000,0x92100000=0x3f800000,0x92100004=0,0x92100008=0x40000000,0x92100020=0x40000000,0x92100024=0,0x92100028=0x3f800000,0x92100040=0x40400000,0x92100044=0x3f800000,0x92100048=0x40400000
// ppcdiff-run: --sane PPC_POKE=a1+0x174=4,a1+0x170=0x92100000,a1+0=0x92200000,0x92200034=0,0x92200038=0,0x9220003c=0,0x9220036c=0x40e00000,0x92100000=0x3f800000,0x92100004=0,0x92100008=0x40000000,0x92100020=0x40000000,0x92100024=0,0x92100028=0x3f800000,0x92100040=0x40400000,0x92100044=0x3f800000,0x92100048=0x40400000
// ppcdiff-run: --sane PPC_POKE=a1+0x174=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F6C;           // 2 pi
extern const F32 lbl_80406F74;           // pi / 4
extern const F32 lbl_80406F88;           // degrees to radians
void fn_800F647C(void*, F32*, float, float);   // in a1=3 out a2=1   (heading in degrees from a point to (x, z))
}
static inline float Fabs(float x) { union { F32 f; U32 u; } v; v.f = x; v.u &= 0x7fffffff; return v.f; }
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// An angle outside +-1000 (or NaN) counts as 0; the rest is wrapped into [-pi, pi].
static inline float Wrap(float a)
{
    if (OGt(a, 1000.0f) || !OGe(a, -1000.0f)) a = 0.0f;
    if (!OGe(a, -lbl_80406F68)) {
        do a += lbl_80406F6C; while (OLt(a, -lbl_80406F68));
    }
    if (!OLe(a, lbl_80406F68)) {
        do a -= lbl_80406F6C; while (OGt(a, lbl_80406F68));
    }
    return a;
}
// Pick the best target point for the player (*s) among the +0x174 entries (0x20 bytes each) at +0x170: only those
// closer than 15 and within 45 degrees of the player's heading (+0x36c) count; the one with the smallest squared
// distance + angle wins. Returns its index or -1.
extern "C" int fn_80160494(char* s)
{
    float h = F(F32, F(GP(char), s, 0), 0x36c);
    S32 n = F(S32, s, 0x174);
    h = Wrap(h);
    float best = 3.38999991291338e+38f;
    int idx = -1;
    for (S32 i = 0; i < n; i++) {
        char* e = F(GP(char), s, 0x170) + i * 0x20;
        char* pl = F(GP(char), s, 0);
        float dx = F(F32, e, 0) - F(F32, pl, 0x34);
        float dy = F(F32, e, 4) - F(F32, pl, 0x38);
        float dz = F(F32, e, 8) - F(F32, pl, 0x3c);
        float d2 = Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz);
        if (OGe(d2, 225.0f)) continue;
        PORT_TEMP0(F32, ang);
        fn_800F647C(pl + 0x34, &ang, F(F32, e, 0), F(F32, e, 8));
        ang = ang * lbl_80406F88;
        float a = Fabs(Wrap(ang - h));
        if (OGe(a, lbl_80406F74)) continue;
        float score = d2 + a;
        if (idx < 0 || !OGe(score, best)) {
            best = score;
            idx = i;
        }
    }
    return idx;
}
