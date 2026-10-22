// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x15c=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0x40000000,a1+0x160=0,a1+0x164=0x3f800000,a1+0xa0=0,a1+0x2c=0x41200000,a1+0x9c=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0xc0000000,a1+0x160=0,a1+0x164=0x3f800000,a1+0xa0=0,a1+0x2c=0x41200000,a1+0x9c=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0x40000000,a1+0x160=0x41200000,a1+0x164=0x3f800000,a1+0xa0=0,a1+0x2c=0x41200000,a1+0x9c=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0x40000000,a1+0x160=0x447a0000,a1+0x164=0x3f800000,a1+0xa0=0,a1+0x2c=0x41200000,a1+0x9c=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=1,a1+0x94=0xc0000000,a1+0x160=0xc47a0000,a1+0x164=0x3f800000,a1+0xa0=0,a1+0x2c=0x41200000,a1+0x9c=0x3f800000 PPC_ARGS=f1=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x15c=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern const F32 lbl_80406F68;           // pi
extern const F32 lbl_80406F6C;           // 2 pi
void fn_80184CE0(char*, float);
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
// Spin update of a wheel (w) over dt. On the ground (+0x15c): a spinning wheel (|speed +0x94| > 0.001) is driven
// by the torque (+0x160) minus drag (+0x164 * speed) and rolling resistance (+0xa0, against the spin), scaled by
// +0x2c; if that would stop or reverse it while the torque is within the hold limit (+0x9c) it stops dead, else
// the speed changes and is limited to +-200. A resting wheel starts only when the torque exceeds the hold limit.
// The spin angle (+0x98) advances and is wrapped, and the wheel's pose is rebuilt (fn_80184CE0).
extern "C" void fn_800ED734(char* w, float dt)
{
    if (F(S32, w, 0x15c) != 0) {
        float v = F(F32, w, 0x94);
        if (OLt(v, -0.001f) || !OLe(v, 0.001f)) {
            float torque = F(F32, w, 0x160);
            float a = torque - v * F(F32, w, 0x164);
            if (!OLt(v, 0.0f)) a = a - F(F32, w, 0xa0);
            else a = a + F(F32, w, 0xa0);
            a = a * (F(F32, w, 0x2c) * dt);
            bool stop;
            if (OLt(v, 0.0f)) stop = !OLe(a, v);
            else if (OLt(a, -v)) stop = true;
            else if (OGt(v, 0.0f)) stop = false;
            else stop = !OLe(a, v);
            if (stop) {
                float lim = F(F32, w, 0x9c);
                if (OLe(torque, -lim) || OGe(torque, lim)) stop = false;
            }
            if (stop) {
                F(F32, w, 0x94) = 0.0f;
            } else {
                float n = F(F32, w, 0x94) + a;
                F(F32, w, 0x94) = n;
                if (OGt(n, 200.0f)) F(F32, w, 0x94) = 200.0f;
                else if (!OGe(n, -200.0f)) F(F32, w, 0x94) = -200.0f;
            }
        } else {
            float lim = F(F32, w, 0x9c);
            float t = F(F32, w, 0x160);
            if (OLt(t, -lim) || !OLe(t, lim)) {
                if (!OLt(t, 0.0f)) t = t - F(F32, w, 0xa0);
                else t = t + F(F32, w, 0xa0);
                F(F32, w, 0x94) = (F(F32, w, 0x2c) * t) * dt;
            }
        }
    }
    float ang = F(F32, w, 0x94) * dt + F(F32, w, 0x98);
    F(F32, w, 0x98) = ang;
    ang = Wrap(ang);
    F(F32, w, 0x98) = ang;
    fn_80184CE0(w, ang);
}
