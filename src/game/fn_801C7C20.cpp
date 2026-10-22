#include "port/types.h"
struct V3 { F32 x, y, z; };
static inline bool Inside(float x, float lo, float hi) { return x >= lo && x <= hi; }
// Ray a -> b entering the rect x in [p[0], p[2]] (far x edge p[2]) / z in [p[1], p[3]] through the nearer of the x = p[2] and z = p[1] edges: o1 = entry point, o2 = b.
extern "C" int fn_801C7C20(F32* p, V3* a, V3* b, V3* o1, V3* o2)
{
    V3 d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    V3 e;
    e.x = d.x;
    e.y = d.y;
    e.z = d.z;
    float uz = (p[1] - a->z) / e.z;
    float ux = (p[2] - a->x) / e.x;
    if (ux < uz || ux == uz) {
        o1->z = p[1];
        o1->y = e.y * uz + a->y;
        o1->x = e.x * uz + a->x;
    } else {
        o1->x = p[2];
        o1->z = e.z * ux + a->z;
        o1->y = e.y * ux + a->y;
    }
    *o2 = *b;
    return 1;
}
