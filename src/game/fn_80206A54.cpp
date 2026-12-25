// ppcdiff-run: PPC_ARGS=f3=0.0 PPC_POKE=a1+0x2f4=0,a1+0x2fc=0
// ppcdiff-run: PPC_ARGS=f3=0.0 PPC_POKE=a1+0x2f4=0,a1+0x2fc=0x3f800000
// ppcdiff-run: PPC_ARGS=f3=0.0 PPC_POKE=a1+0x2f4=0x3f800000
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
struct V3 { F32 x, y, z; };
struct Obj {
    char pad0[0x224];
    S32 state;        // 0x224
    S32 moving;       // 0x228
    S32 ids[3];       // 0x22c
    char pad238[0x2c4 - 0x238];
    V3 cur;           // 0x2c4
    V3 scale;         // 0x2d0
    V3 target;        // 0x2dc
    V3 delta;         // 0x2e8
    V3 vel;           // 0x2f4
};
// Starts a ramp of channel y: target = a * scale (+0x2d4); records the state and the per-step delta.
extern "C" void fn_80206A54(Obj* o, float a, float b, float c, int id)
{
    float t = a * o->scale.y;
    if (o->cur.y == t) return;
    o->target.y = t;
    V3& v = o->vel;
    v.y = c;
    o->moving = v.x != 0.0f || v.y != 0.0f || v.z != 0.0f;
    o->state = 1;
    o->delta.y = (t - o->cur.y) / b;
    o->ids[1] = id;
}
