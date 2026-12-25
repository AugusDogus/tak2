// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
struct V3 { F32 x, y, z; };
struct O {
    char pad[0x70]; V3 rate; char pad1[0x20c - 0x7c]; S32 actX, actY, actZ; S32 moving; char pad3[0x2a0 - 0x21c];
    V3 cur; V3 tgt; V3 v;
};
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
extern F32 lbl_80406F88;   // one degree
void fn_80205680(O*, float);   // f1 = the wrapped angle (PORT proto_asm 2026-10-06)
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
extern "C" void fn_80205D20(O* o, float ang, float spd, float x, float time)
{
    ang = WrapPi(ang);
    V3& cur = o->cur;
    if (cur.y != ang) {
        V3& v = o->v;
        v.y = x;
        o->moving = v.x != 0.0f || v.y != 0.0f || v.z != 0.0f;
        if (spd == 0.0f) {
            fn_80205680(o, ang);
        } else {
            float d = WrapPi(ang - cur.y);
            if (d < lbl_80406F88 + lbl_80406F88 - lbl_80406F68) d += lbl_80406F6C;
            V3& rate = o->rate;
            V3& tgt = o->tgt;
            if (time > 0.0f && __builtin_fabsf(d / spd) < time) spd = __builtin_fabsf(d / time);
            if (d < 0.0f) rate.y = -spd;
            else rate.y = spd;
            tgt.y = ang;
            o->actY = 1;
        }
    }
}
