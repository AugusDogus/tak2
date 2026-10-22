#include "port/types.h"
// Vector with a user copy constructor (the original copies d through a stack temporary).
struct V {
    F32 x, y, z;
    V() {}
    V(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    V(const V& o) { x = o.x; y = o.y; z = o.z; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    V operator-(const V& o) const { V r(x - o.x, y - o.y, z - o.z); return r; }
};
// Clip the segment P->Q against the planes x = lim[0] and z = lim[1]: the nearer crossing (by the
// segment parameter) is written to hit, Q to end. Always 1.
extern "C" int fn_801C71D0(const F32* lim, const V* p, const V* q, V* hit, V* end)
{
    V t = *q - *p;
    V d = t;
    float sz = (lim[1] - p->z) / d.z;
    float sx = (lim[0] - p->x) / d.x;
    if (sx > sz) {
        hit->Set(lim[0], d.y * sx + p->y, d.z * sx + p->z);
    } else {
        hit->Set(d.x * sz + p->x, d.y * sz + p->y, lim[1]);
    }
    *end = *q;
    return 1;
}
