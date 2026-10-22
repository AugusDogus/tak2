#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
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
// Returns 0 for the x plane, 1 for the z plane.
inline int ClipLow(const F32* lim, const V* p, const V& d, V* hit)
{
    float sx = (lim[0] - p->x) / d.x;
    float sz = (lim[1] - p->z) / d.z;
    if (sx > sz) {
        hit->Set(lim[0], d.y * sx + p->y, d.z * sx + p->z);
        return 0;
    }
    hit->Set(d.x * sz + p->x, d.y * sz + p->y, lim[1]);
    return 1;
}
// Nearer crossing of P->Q with the planes x = lim[2] and z = lim[3].
inline void ClipHigh(const F32* lim, const V* p, const V& d, V* end)
{
    float sx = (lim[2] - p->x) / d.x;
    float sz = (lim[3] - p->z) / d.z;
    if (sx < sz) end->Set(lim[2], d.y * sx + p->y, d.z * sx + p->z);
    else end->Set(d.x * sz + p->x, d.y * sz + p->y, lim[3]);
}
// Clip the segment P->Q to the rectangle lim (x0, z0, x1, z1): hit = entry through the low planes
// (0 if outside the other axis' range), end = exit through the high planes.
extern "C" int fn_801C74A0(const F32* lim, const V* p, const V* q, V* hit, V* end)
{
    V t = *q - *p;
    V d = t;
    bool in;
    if (!ClipLow(lim, p, d, hit)) in = InRange(hit->z, lim[1], lim[3]);
    else in = InRange(hit->x, lim[0], lim[2]);
    if (!in) return 0;
    ClipHigh(lim, p, d, end);
    return 1;
}
