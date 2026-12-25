#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct V3 { F32 x, y, z; };
struct O {
    char pad0[0x70];
    V3 rate;            // 0x70
    char pad1[0x20c - 0x7c];
    S32 turning[3];     // 0x20c, one flag per axis
    S32 moving;         // 0x218
    char pad2[0x2a0 - 0x21c];
    V3 cur, tgt, axis;  // 0x2a0, 0x2ac, 0x2b8
};
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
extern F32 lbl_80406F88;   // one degree
void fn_80205600(O*, float);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
extern "C" void fn_80205974(O* o, float ang, float spd, float x, float maxTime)
{
    ang = WrapPi(ang);
    if (o->cur.x != ang) {
        V3& v = o->axis;
        v.x = x;
        o->moving = v.x != 0.0f || v.y != 0.0f || v.z != 0.0f;
        if (spd == 0.0f) {
            fn_80205600(o, ang);
        } else {
            float d = WrapPi(ang - o->cur.x);
            if (d < lbl_80406F88 + lbl_80406F88 - lbl_80406F68) d += lbl_80406F6C;
            if (maxTime > 0.0f) {
                if (__builtin_fabsf(d / spd) < maxTime) spd = __builtin_fabsf(d / maxTime);
            }
            if (d < 0.0f) o->rate.x = -spd; else o->rate.x = spd;
            o->tgt.x = ang;
            o->turning[0] = 1;
        }
    }
}
