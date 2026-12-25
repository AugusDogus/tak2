#include "port/types.h"
#include "math/vec.h"
extern "C" float fabsf(float);
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
struct Aabb { Vec3f lo, hi; };
struct Bounds { S32 kind; char pad4[0x28]; Aabb box; };
// Oriented box: half size hi, rotation and centre owned by the object.
struct Shape {
    S32 kind;
    Vec3f lo, hi;
    F32 radius;
    GP(Mtx33) rot;
    GP(Vec3f) pos;
    // World bounds.
    int GetBounds(Bounds* b) const
    {
        b->kind = 2;
        Vec3f e;
        e.x = X(hi) * fabsf(rot->m[0]) + Y(hi) * fabsf(rot->m[3]) + Z(hi) * fabsf(rot->m[6]);
        e.y = X(hi) * fabsf(rot->m[1]) + Y(hi) * fabsf(rot->m[4]) + Z(hi) * fabsf(rot->m[7]);
        e.z = X(hi) * fabsf(rot->m[2]) + Y(hi) * fabsf(rot->m[5]) + Z(hi) * fabsf(rot->m[8]);
        const Vec3f& c = *pos;
        b->box.lo = c - e.Ref();
        b->box.hi = c + e.Ref();
        return 1;
    }
};
struct Obj { char pad0[0x138]; Shape shape; };
extern "C" int fn_802524F4(Obj* o, Bounds* out) { return o->shape.GetBounds(out); }
