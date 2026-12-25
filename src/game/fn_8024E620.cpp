#include "port/types.h"
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
// Index of the box face nearest to the point: 0-2 the negative sides, 3-5 the positive ones.
extern "C" int fn_8024E620(int unused, Vec3f* p, Vec3f* half)
{
    Vec3f d = *p + *half;
    int best = 0;
    float m = X(d);
    if (Y(d) < m) { m = Y(d); best = 1; }
    if (Z(d) < m) { m = Z(d); best = 2; }
    d = *half - *p;
    if (X(d) < m) { m = X(d); best = 3; }
    if (Y(d) < m) { m = Y(d); best = 4; }
    if (Z(d) < m) best = 5;
    return best;
}
