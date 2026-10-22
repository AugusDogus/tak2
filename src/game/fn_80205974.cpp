#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct V3 { F32 x, y, z; };
struct O { char pad[0x70]; F32 rate; char pad1[0x20c - 0x74]; S32 act; char pad2[0x218 - 0x210]; S32 moving; char pad3[0x2a0 - 0x21c]; F32 cur; char pad4[0x2ac - 0x2a4]; F32 tgt; char pad5[0x2b8 - 0x2b0]; V3 v; };
extern "C" {
extern F32 lbl_8037DB8C[];
extern F32 lbl_8037DB90[];
extern const F32 lbl_8037DB94[];
extern F32 lbl_80406F68;
extern F32 lbl_80406F6C;
extern F32 lbl_80406F88;
void fn_80205600(O*, float);   // f1 = the wrapped angle (PORT proto_asm 2026-10-06)
}
#define FIX(a) if ((a) > lbl_8037DB8C[0] || !((a) >= lbl_8037DB90[0])) (a) = lbl_8037DB94[0]
static inline float WrapPi(float a)
{
    while (a < -lbl_80406F68)
        a += lbl_80406F6C;
    while (a > lbl_80406F68)
        a -= lbl_80406F6C;
    return a;
}
extern "C" void fn_80205974(O* o, float ang, float spd, float x, float spd2)
{
    FIX(ang);
    float cur = o->cur;
    ang = WrapPi(ang);
    if (cur != ang) {
        V3* pv = &o->v;
        float z = lbl_8037DB94[0];
        int mv = 0;
        pv->x = x;
        if (x != z || pv->y != z || pv->z != z)
            mv = 1;
        o->moving = mv;
        if (spd == lbl_8037DB94[0]) {
            fn_80205600(o, ang);
        } else {
            float d = ang - o->cur;
            FIX(d);
            d = WrapPi(d);
            if (!(d >= lbl_80406F88 + lbl_80406F88 - lbl_80406F68))
                d += lbl_80406F6C;
            if (spd2 > lbl_8037DB94[0]) {
                float t = __builtin_fabsf(d / spd);
                if (!(t >= spd2))
                    spd = __builtin_fabsf(d / spd2);
            }
            if (!(d >= lbl_8037DB94[0]))
                o->rate = -spd;
            else
                o->rate = spd;
            o->tgt = ang;
            o->act = 1;
        }
    }
}
