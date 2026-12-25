// ppcdiff-run: --sane PPC_ARGS=a2=0
// ppcdiff-run: --sane PPC_ARGS=a2=1
// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a2=0,f1=0.01 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_ARGS=a2=1,f1=0.01
// ppcdiff-run: --sane PPC_ARGS=a2=0,f1=-1.0 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_ARGS=a2=1,f1=0.01 PPC_POKE=a1+8=0x43960000,a1+0xc=0xc3960000,a1+0x10=0x44fa0000,a1+0x14=0xc3fa0000,a1+0x18=0x43fa0000,a1+0x1c=0x41200000
// ppcdiff-run: --sane PPC_ARGS=a2=1,f1=1.0 PPC_POKE=a1+8=0x42b40000,a1+0xc=0xc2b40000,a1+0x10=0,a1+0x14=0xc2b40000,a1+0x18=0x42b40000,a1+0x1c=0x41200000
#include "port/types.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
extern F32 lbl_80406F88;                 // degrees -> radians
extern F32 lbl_80406F8C;                 // radians -> degrees
}
struct Tracker {
    char pad0[8];
    F32 cur[3];                          // +0x8
    F32 to[3];                           // +0x14
};
// An angle outside +-1000 counts as 0, the rest is wrapped into [-pi, pi].
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float WrapDeg(float a) { return WrapPi(a * lbl_80406F88) * lbl_80406F8C; }
// Moves the three channel values towards their targets by at most 300 * dt each; with `angular` the values are angles
// in degrees and the shortest way round is taken.
extern "C" void fn_80178038(Tracker* s, int angular, float dt)
{
    float step = dt * 300.0f;
    float d = 0.0f;
    for (int i = 0; i <= 2; i++) {
        if (angular) {
            float from = WrapDeg(s->cur[i]);
            d = WrapDeg(WrapDeg(s->to[i]) - from);
        }
        else d = s->to[i] - s->cur[i];
        if (d >= -step && d <= step) s->cur[i] = s->to[i];
        else if (d < 0.0f) s->cur[i] -= step;
        else if (d > 0.0f) s->cur[i] += step;
    }
}
