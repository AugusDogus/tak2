#include "port/types.h"
#include "math/vec.h"
struct Rec { Vec3f p; Vec3f d; F32 f18; char pad[0x24 - 0x1c]; F32 len; F32 t; char pad2[0x30 - 0x2c]; };
struct O { char pad[0x34]; GP(Rec) recs; S32 cap; S32 cur; F32 ft; };
extern "C" void fn_802A3FD0(O*, Rec*, Rec*);
extern "C" void fn_802A3DD8(O* o, float dt, Vec3f* p)
{
    Rec* prev = &o->recs[o->cur];
    o->cur++;
    if (o->cur >= o->cap) o->cur = 0;
    Rec* r = &o->recs[o->cur];
    r->p = (p[0] + p[1]) * 0.5f;
    r->d = p[0] - r->p;
    r->len = r->d.Length();
    if (r->len != 0.0f) r->d *= 1.0f / r->len;
    r->t = o->ft + dt;
    r->f18 = 3.39e38f;
    fn_802A3FD0(o, prev, r);

}
