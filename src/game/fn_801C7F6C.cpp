#include "port/types.h"
struct V3 { F32 x, y, z; };
static inline bool Inside(float x, float lo, float hi) { return x >= lo && x <= hi; }
// Ray against the plane x = p[0] (no bounds test): o1 = hit, o2 = b.
static inline int Inline1(V3& e, V3& d) { e.x = d.x; e.y = d.y; e.z = d.z; int t2 = 0; return t2; }
static inline void Inline2(V3& d, V3* b, V3* a, V3& e, F32* p, V3* o1) { float t3 = a->y; d.y = b->y - t3; float t1 = a->z; d.z = b->z - t1; int t2 = Inline1(e, d); float t = (p[t2] - a->x) / e.x; o1->x = p[t2]; o1->y = e.y * t + t3; o1->z = e.z * t + t1;  }
extern "C" int fn_801C7F6C(F32* p, V3* a, V3* b, V3* o1, V3* o2)
{
    V3 e; V3 d;
    d.x = b->x - a->x;
    Inline2(d, b, a, e, p, o1);
    *o2 = *b;
    return 1;
}
