#include "port/types.h"
#include "math/vec.h"
static inline float Det2(float a, float b, float c, float d) { return a * b - c * d; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Det2(a.y, b.z, b.y, a.z), Det2(b.x, a.z, a.x, b.z), Det2(a.x, b.y, b.x, a.y));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }

// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000
struct Body {
    U8 pad000[0x40];
    Mtx33 orient; // 0x40
    U8 pad064[0xc];
    Vec3f angVel; // 0x70 (body space)
    U8 pad07c[0x3f0];
    Vec3f center; // 0x46c
    U8 pad478[0x24];
    Vec3f vel;    // 0x49c
};
// Velocity of the rigid body at world point p: linear velocity plus (centre - p) x the world angular velocity (body-space
// angVel through the orientation).
extern "C" Vec3f fn_801840DC(Body* b, const Vec3f& p)
{
    return b->vel + Cross(b->center - p, b->angVel * b->orient);
}
