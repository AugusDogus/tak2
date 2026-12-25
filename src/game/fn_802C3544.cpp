#include "port/types.h"
#include "math/vec.h"
// Line shape (kind 1); only start and direction are filled here.
struct Line { S32 kind; char pad[0x10]; Vec3f start, dir; };
struct Ray {
    S32 type;
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    Vec3f At(float s) const { Vec3f r = start + dir * s; return r; }
    // The part of the ray between t0 and t1.
    int GetLine(Line* b) const
    {
        b->kind = 1;
        b->start = At(t0).Ref();
        b->kind = 1;
        b->dir = (dir * (t1 - t0)).Ref();
        return 1;
    }
};
struct O { char pad[0x5c]; Ray ray; };
extern "C" int fn_802C3544(O* o, Line* b) { return o->ray.GetLine(b); }
