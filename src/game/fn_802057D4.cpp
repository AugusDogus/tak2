#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct V3 { F32 x, y, z; };
struct O { char pad[0x70]; F32 rate; char pad1[0x20c - 0x74]; S32 act; char pad2[0x218 - 0x210]; S32 moving; char pad3[0x2a0 - 0x21c]; F32 cur; char pad4[0x2ac - 0x2a4]; F32 tgt; char pad5[0x2b8 - 0x2b0]; V3 v; };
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
extern "C" void fn_802057D4(O* o, float ang, float spd, float x)
{
    ang = WrapPi(ang);
    if (o->cur != ang) {
        V3& v = o->v;
        v.x = x;
        o->moving = v.x != 0.0f || v.y != 0.0f || v.z != 0.0f;
        if (spd == 0.0f) {
            fn_80205600(o, ang);
        } else {
            float d = WrapPi(ang - o->cur);
            if (d < lbl_80406F88 + lbl_80406F88 - lbl_80406F68) d += lbl_80406F6C;
            o->act = 1;
            o->tgt = ang;
            o->rate = d / spd;
        }
    }
}
