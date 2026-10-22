#include "port/types.h"
struct V3 { F32 x, y, z; };
static inline bool Inside(float x, float lo, float hi) { return x >= lo && x <= hi; }
// o1 = a; o2 = hit on the plane x = p[2].
extern "C" int fn_801C82C0(F32* p, V3* a, V3* b, V3* o1, V3* o2)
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
    float u = (p[2] - a->x) / e.x;
    o2->x = p[2];
    o2->z = e.z * u + a->z;
    o2->y = e.y * u + a->y;
    return 1;
}
