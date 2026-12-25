#include "port/types.h"
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
struct Body {
    U8 pad000[0x40];
    Mtx33 rot;        // 0x40
    Vec3f linVel;     // 0x64 velocity of the object's origin
    Vec3f rotVel;     // 0x70 angular velocity in object space
    U8 pad07c[0x1ec - 0x7c];
    Vec3f offset;     // 0x1ec centre of mass in object space
    Mtx33 toObject;   // 0x1f8
    U8 pad21c[0x24c - 0x21c];
    Vec3f vel;        // 0x24c
    Vec3f angVel;     // 0x258 (body space)
};
// Set the body's velocities and derive the object's from them.
extern "C" void fn_801B1D18(Body* o, const Vec3f& v, const Vec3f& w)
{
    o->vel = v;
    o->angVel = w;
    o->rotVel = o->angVel * o->toObject;
    o->linVel = o->vel - Cross(o->rotVel, o->offset) * o->rot;
}
