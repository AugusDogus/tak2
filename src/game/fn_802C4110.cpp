#include "port/types.h"
struct V3 { F32 x, y, z; };
struct Ob { char pad[0x18]; V3 s; char pad2[4]; GP(F32) m; GP(F32) c; };
struct R { F32 x0, y0, x1, y1; };
extern "C" void fn_802C4110(R* out, Ob* o)
{
    F32* m = o->m;
    V3 s = o->s;
    float a = __builtin_fabsf(m[0]) * s.x + __builtin_fabsf(m[3]) * s.y + __builtin_fabsf(m[6]) * s.z;
    R r;
    r.x0 = o->c[0] - a;
    r.x1 = o->c[0] + a;
    m = o->m;
    float b = __builtin_fabsf(m[2]) * s.x + __builtin_fabsf(m[5]) * s.y + __builtin_fabsf(m[8]) * s.z;
    r.y0 = o->c[2] - b;
    r.y1 = o->c[2] + b;
    *out = r;
}
