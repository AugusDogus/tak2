// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
struct V3 { F32 x, y, z; };
static inline bool Inside(float x, float lo, float hi) { return x >= lo && x <= hi; }
// Like fn_801C7620 but the second hit is on the x = p[2] edge.
extern "C" int fn_801C7784(F32* p, V3* a, V3* b, V3* o1, V3* o2)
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
    o1->x = e.x * t + a->x;
    o1->y = e.y * t + a->y;
    if (Inside(o1->x, p[0], p[2])) {
        float u = (p[2] - a->x) / e.x;
        o2->x = p[2];
        o2->z = e.z * u + a->z;
        o2->y = e.y * u + a->y;
        return 1;
    }
    return 0;
}
