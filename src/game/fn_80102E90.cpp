// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct Rot33 { F32 m[9]; Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); } };
struct Obj { char pad[0x34]; Vec3f pos; Rot33 rot; };
struct Ovr { char pad[0x20]; Vec3f look, eye; char p38[0x9c]; GP(Obj) target; };
static inline void AddY(Vec3f& v, float k) { v.y += k; }
// Reset of a camera mode (c; target +0xd4): eye (+0x2c) at the target's position raised by 2 and 3 behind it
// (along the target's forward axis, matrix +0x40 row 2); look-at (+0x20) at the position raised by 1 and 1 ahead.
extern "C" void fn_80102E90(Ovr* c)
{
    c->eye = c->target->pos;
    c->look = c->eye;
    Vec3f f;
    f = c->target->rot.Fwd();
    AddY(c->eye, 2.0f);
    AddY(c->look, 1.0f);
    c->eye += f * -3.0f;
    c->look += f;
}
