#include "port/types.h"
#include "math/vec.h"
static inline float Det2(float a, float b, float c, float d) { return a * b - c * d; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Det2(a.y, b.z, b.y, a.z), Det2(b.x, a.z, a.x, b.z), Det2(a.x, b.y, b.x, a.y));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
struct Body {
    U8 pad000[0x21c];
    Vec3f center; // 0x21c
    Mtx33 orient; // 0x228
    Vec3f vel;    // 0x24c
    Vec3f angVel; // 0x258 (body space)
};
// Velocity of the body at world point p.
extern "C" Vec3f fn_801B0D30(Body* o, const Vec3f& p)
{
    return o->vel + Cross(o->center - p, o->angVel * o->orient);
}
