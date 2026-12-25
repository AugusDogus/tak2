#include "port/types.h"
#include "math/vec.h"
static inline float Det2(float a, float b, float c, float d) { return a * b - c * d; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Det2(a.y, b.z, b.y, a.z), -Det2(a.x, b.z, b.x, a.z), Det2(a.x, b.y, b.x, a.y));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
struct Body {
    char pad000[0x40];
    Mtx33 rot;                           // +0x40
    Vec3f vel;                           // +0x64
    Vec3f angVel;                        // +0x70
    char pad07c[0x1ec - 0x7c];
    Vec3f arm;                           // +0x1ec
    Mtx33 orient;                        // +0x1f8
    char pad21c[0x24c - 0x21c];
    Vec3f bodyVel;                       // +0x24c
    Vec3f bodyAngVel;                    // +0x258
};
extern "C" int fn_801B1874(Body*, Vec3f*, Vec3f*);
// Read the simulated velocities and convert them to the ones of the object's origin.
extern "C" void fn_801B16AC(Body* o)
{
    if (fn_801B1874(o, &o->bodyVel, &o->bodyAngVel)) {
        o->angVel = o->bodyAngVel * o->orient;
        o->vel = o->bodyVel - Cross(o->angVel, o->arm) * o->rot;
    }
}
