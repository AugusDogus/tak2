#include "port/types.h"
struct V3 { F32 x, y, z; };
// Ray (a -> b) against the plane z = p[1]: o1 = hit point; o2 = b. Always reports a hit.
extern "C" int fn_801C76F4(F32* p, V3* a, V3* b, V3* o1, V3* o2)
{
    V3 d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    V3 e;
    e.x = d.x;
    e.y = d.y;
    e.z = d.z;
    float t = (p[1] - a->z) / e.z;
    o1->z = p[1];
    o1->y = e.y * t + a->y;
    o1->x = e.x * t + a->x;
    *o2 = *b;
    return 1;
}
