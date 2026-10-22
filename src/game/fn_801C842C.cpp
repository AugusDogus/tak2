#include "port/types.h"
struct V3 { F32 x, y, z; };
static inline bool Inside(float x, float lo, float hi) { return x >= lo && x <= hi; }
// o1 = a; o2 = hit on the plane z = p[3].
extern "C" int fn_801C842C(F32* p, V3* a, V3* b, V3* o1, V3* o2)
{
    V3 d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    V3 e;
    e.x = d.x;
    e.y = d.y;
    e.z = d.z;
    *o1 = *a;
    float u = (p[3] - a->z) / e.z;
    o2->z = p[3];
    o2->y = e.y * u + a->y;
    o2->x = e.x * u + a->x;
    return 1;
}
