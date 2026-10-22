#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct V3 { F32 x, y, z; };
struct O { char pad[0x70]; V3 rate; char pad1[0x214 - 0x7c]; S32 act; S32 moving; char pad3[0x2a0 - 0x21c]; V3 cur; V3 tgt; V3 v; };
extern "C" {
extern F32 lbl_8037DBBC[];
extern F32 lbl_8037DBC0[];
extern const F32 lbl_8037DBC4[];
extern F32 lbl_80406F68;
extern F32 lbl_80406F6C;
extern F32 lbl_80406F88;
void fn_80205704(O*, float);   // f1 = the wrapped angle (PORT proto_asm 2026-10-06)
}
#define FIX(a) if ((a) > lbl_8037DBBC[0] || !((a) >= lbl_8037DBC0[0])) (a) = lbl_8037DBC4[0]
static inline float WrapPi(float a)
{
    while (a < -lbl_80406F68)
        a += lbl_80406F6C;
    while (a > lbl_80406F68)
        a -= lbl_80406F6C;
    return a;
}
extern "C" void fn_802060C4(O* o, float ang, float spd, float x, float spd2)
{
    FIX(ang);
    V3* cp = &o->cur;
    float cur = cp->z;
    ang = WrapPi(ang);
    if (cur != ang) {
        V3* pv = &o->v;
        float z = lbl_8037DBC4[0];
        int mv = 0;
        pv->z = x;
        if (pv->x != z || pv->y != z || x != z)
            mv = 1;
        o->moving = mv;
        if (spd == lbl_8037DBC4[0]) {
            fn_80205704(o, ang);
        } else {
            float d = ang - cp->z;
            FIX(d);
            d = WrapPi(d);
            if (!(d >= lbl_80406F88 + lbl_80406F88 - lbl_80406F68))
                d += lbl_80406F6C;
            V3* rp = &o->rate;
            V3* tp = &o->tgt;
            if (spd2 > lbl_8037DBC4[0]) {
                float t = __builtin_fabsf(d / spd);
                if (!(t >= spd2))
                    spd = __builtin_fabsf(d / spd2);
            }
            if (!(d >= lbl_8037DBC4[0]))
                rp->z = -spd;
            else
                rp->z = spd;
            tp->z = ang;
            o->act = 1;
        }
    }
}
