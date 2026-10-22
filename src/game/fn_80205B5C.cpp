#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct V3 { F32 x, y, z; };
struct O { char pad[0x70]; V3 rate; char pad1[0x210 - 0x7c]; S32 act; char pad1b[4]; S32 moving; char pad3[0x2a0 - 0x21c]; V3 cur; V3 tgt; V3 v; };
extern "C" {
extern F32 lbl_8037DB98[];
extern F32 lbl_8037DB9C[];
extern const F32 lbl_8037DBA0[];
extern F32 lbl_80406F68;
extern F32 lbl_80406F6C;
extern F32 lbl_80406F88;
void fn_80205680(O*, float);   // f1 = the wrapped angle (PORT proto_asm 2026-10-06)
}
#define FIX(a) if ((a) > lbl_8037DB98[0] || !((a) >= lbl_8037DB9C[0])) (a) = lbl_8037DBA0[0]
static inline float WrapPi(float a)
{
    while (a < -lbl_80406F68)
        a += lbl_80406F6C;
    while (a > lbl_80406F68)
        a -= lbl_80406F6C;
    return a;
}
extern "C" void fn_80205B5C(O* o, float ang, float spd, float x)
{
    FIX(ang);
    V3* cp = &o->cur;
    float cur = cp->y;
    ang = WrapPi(ang);
    if (cur != ang) {
        V3* pv = &o->v;
        float z = lbl_8037DBA0[0];
        int mv = 0;
        pv->y = x;
        if (pv->x != z || x != z || pv->z != z)
            mv = 1;
        o->moving = mv;
        if (spd == lbl_8037DBA0[0]) {
            fn_80205680(o, ang);
        } else {
            float d = ang - cp->y;
            FIX(d);
            d = WrapPi(d);
            if (!(d >= lbl_80406F88 + lbl_80406F88 - lbl_80406F68))
                d += lbl_80406F6C;
            V3* rp = &o->rate;
            V3* tp = &o->tgt;
            rp->y = d / spd;
            tp->y = ang;
            o->act = rp->y != lbl_8037DBA0[0];
        }
    }
}
