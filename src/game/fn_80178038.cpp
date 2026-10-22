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
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F6C;           // 2 pi
extern const F32 lbl_80406F88;           // degrees to radians
extern const F32 lbl_80406F8C;           // radians to degrees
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
// Move the three channel values of a tracker (s+8..) towards their targets (s+0x14..) by at most 300 * dt each;
// with `angular` the values are angles in degrees and the shortest way round is taken.
extern "C" void fn_80178038(char* s, int angular, float dt)
{
    float step = dt * 300.0f;
    for (int i = 0; i <= 2; i++) {
        float cur = F(F32, s, 8 + i * 4);
        float d;
        if (angular != 0) {
            float a = Wrap(cur * lbl_80406F88) * lbl_80406F8C;
            float b = Wrap(F(F32, s, 0x14 + i * 4) * lbl_80406F88);
            d = Wrap((b * lbl_80406F8C - a) * lbl_80406F88) * lbl_80406F8C;
        } else {
            d = F(F32, s, 0x14 + i * 4) - cur;
        }
        float v;
        if (!OLt(d, -step) && !OGt(d, step)) v = F(F32, s, 0x14 + i * 4);
        else if (!OGe(d, 0.0f)) v = F(F32, s, 8 + i * 4) - step;
        else if (OLe(d, 0.0f)) continue;
        else v = F(F32, s, 8 + i * 4) + step;
        F(F32, s, 8 + i * 4) = v;
    }
}
