// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
struct V3 { F32 x, y, z; };
static inline bool Inside(float x, float lo, float hi) { return x >= lo && x <= hi; }
// Ray against the plane x = p[0] bounded by z in [p[1], p[3]]: o1 = hit; when inside, o2 = hit on the z = p[3] edge.
extern "C" int fn_801C80A4(F32* p, V3* a, V3* b, V3* o1, V3* o2)
{
    V3 d;
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    V3 e;
    e.x = d.x;
    e.y = d.y;
    e.z = d.z;
    o1->x = p[0];
    float t = (p[0] - a->x) / e.x;
    o1->z = e.z * t + a->z;
    o1->y = e.y * t + a->y;
    if (Inside(o1->z, p[1], p[3])) {
        float u = (p[3] - a->z) / e.z;
        o2->z = p[3];
        o2->y = e.y * u + a->y;
        o2->x = e.x * u + a->x;
        return 1;
    }
    return 0;
}
