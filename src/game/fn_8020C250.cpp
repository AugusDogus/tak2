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
    char pad0[0x34];
    Vec3f pos;
    Mtx33 rot;
    Vec3f vel;
    Vec3f spin;
};
// Velocity of the body at the world point p.
extern "C" Vec3f fn_8020C250(Body* o, const Vec3f& p)
{
    return o->vel + Cross(o->pos - p, o->spin * o->rot);
}
