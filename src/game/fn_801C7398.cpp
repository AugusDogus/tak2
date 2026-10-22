#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// Vector with a user copy constructor (the original copies d through a stack temporary).
struct V {
    F32 x, y, z;
    V() {}
    V(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    V(const V& o) { x = o.x; y = o.y; z = o.z; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    V operator-(const V& o) const { V r(x - o.x, y - o.y, z - o.z); return r; }
};
inline bool InRange(float v, float lo, float hi) { return v >= lo && v <= hi; }
// Nearer crossing of P->Q (direction d) with the planes x = lim[0] and z = lim[1].
inline void ClipLow(const F32* lim, const V* p, const V& d, V* hit)
{
    float sx = (lim[0] - p->x) / d.x;
    float sz = (lim[1] - p->z) / d.z;
    if (sx > sz) hit->Set(lim[0], d.y * sx + p->y, d.z * sx + p->z);
    else hit->Set(d.x * sz + p->x, d.y * sz + p->y, lim[1]);
}
// Segment P->Q leaving the rectangle lim (x0, z0, x1, z1) through z = z1: end = the exit point,
// 0 if it is outside [x0, x1]; otherwise hit = the entry crossing of x = x0 / z = z0.
extern "C" int fn_801C7398(const F32* lim, const V* p, const V* q, V* hit, V* end)
{
    V t = *q - *p;
    V d = t;
    float s = (lim[3] - p->z) / d.z;
    end->Set(d.x * s + p->x, d.y * s + p->y, lim[3]);
    if (!InRange(end->x, lim[0], lim[2])) return 0;
    ClipLow(lim, p, d, hit);
    return 1;
}
