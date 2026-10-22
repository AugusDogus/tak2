#include "port/types.h"
struct V3 { F32 x, y, z; };
static inline bool Inside(float x, float lo, float hi) { return x >= lo && x <= hi; }
// Ray against the plane x = p[0] (no bounds test): o1 = hit, o2 = b.
extern "C" int fn_801C7F6C(F32* p, V3* a, V3* b, V3* o1, V3* o2)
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
    *o2 = *b;
    return 1;
}
