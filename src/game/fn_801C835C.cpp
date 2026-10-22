#include "port/types.h"
struct V3 { F32 x, y, z; };
static inline bool Inside(float x, float lo, float hi) { return x >= lo && x <= hi; }
// o1 = a; o2 = exit through the x = p[0] or z = p[3] edge.
extern "C" int fn_801C835C(F32* p, V3* a, V3* b, V3* o1, V3* o2)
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
    float u1 = (p[0] - a->x) / e.x;
    float u2 = (p[3] - a->z) / e.z;
    if (u1 > u2 || u1 == u2) {
        o2->z = p[3];
        o2->x = e.x * u2 + a->x;
        o2->y = e.y * u2 + a->y;
    } else {
        o2->z = e.z * u1 + a->z;
        o2->x = p[0];
        o2->y = e.y * u1 + a->y;
    }
    return 1;
}
