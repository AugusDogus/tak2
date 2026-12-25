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
// Starts a ramp of channel z: target = a * scale (+0x2d8); records the state and the per-step delta.
extern "C" void fn_80206AC8(Obj* o, float a, float b, float c, int id)
{
    float t = a * o->scale.z;
    if (o->cur.z == t) return;
    o->target.z = t;
    V3& v = o->vel;
    v.z = c;
    o->moving = v.x != 0.0f || v.y != 0.0f || v.z != 0.0f;
    o->state = 1;
    o->delta.z = (t - o->cur.z) / b;
    o->ids[2] = id;
}
