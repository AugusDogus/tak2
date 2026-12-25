#include "port/types.h"
#include "math/vec.h"
struct Cam { char p0[0x28]; Vec3f pos; char p34[0x24]; Vec3f target;
    Vec3f Pos() const { return pos; } Vec3f Target() const { return target; } };
struct Cfg { char p0[8]; F32 dist; F32 height; };
// Offset camera point: position + unit(position - target) * the configured distance, raised by the configured height.
extern "C" Vec3f fn_80107F74(Cfg* c, Cam* o)
{
    Vec3f p = o->Pos();
    Vec3f d = p - o->Target();
    d.Normalize();
    d *= c->dist;
    Vec3f r = p + d;
    r.y += c->height;
    return r;
}
