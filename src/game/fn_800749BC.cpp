#include "port/types.h"
struct V3 { F32 x, y, z; V3 operator=(const V3& o) { float a = o.x, b = o.y, c = o.z; x = a; y = b; z = c; return *this; } };
struct Src { F32 a, b; V3 p; V3 q; };
struct Obj { char pad[0x4c]; GP(Src) src; V3 p; V3 q; F32 a; F32 b; };
// Take position/direction and the two scalars from the definition record.
extern "C" void fn_800749BC(Obj* o, Src* s)
{
    o->a = s->a;
    o->b = s->b;
    o->p = s->p;
    o->q = s->q;
    o->src = s;
}
