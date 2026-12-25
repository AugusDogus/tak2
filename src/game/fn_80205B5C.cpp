#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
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
void fn_80205680(O*, float);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
extern "C" void fn_80205B5C(O* o, float ang, float spd, float x)
{
    ang = WrapPi(ang);
    V3& cur = o->cur;
    if (cur.y != ang) {
        V3& v = o->axis;
        v.y = x;
        o->moving = v.x != 0.0f || v.y != 0.0f || v.z != 0.0f;
        if (spd == 0.0f) {
            fn_80205680(o, ang);
        } else {
            float d = WrapPi(ang - cur.y);
            if (d < lbl_80406F88 + lbl_80406F88 - lbl_80406F68) d += lbl_80406F6C;
            V3& rate = o->rate;
            V3& tgt = o->tgt;
            rate.y = d / spd;
            tgt.y = ang;
            o->turning[1] = rate.y != 0.0f;
        }
    }
}
