#include "port/types.h"
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
struct Bounds {
    S32 kind;
    char pad4[0x2c - 4];
    Vec3f lo, hi;
    void Set(const Vec3f& c, const Vec3f& e) { lo = c - e; hi = c + e; }
};
struct Box { char pad0[0x10]; Vec3f ext; char pad1c[4]; GP(Mtx33) rot; GP(Vec3f) pos; };
struct Shape { char pad0[4]; GP(Box) box; };
struct Body { char pad0[0x5c]; GP(Shape) shape; };
extern "C" float fabsf(float);
// Axis-aligned bounds of the body's oriented box.
extern "C" int fn_8020C478(Body* o, Bounds* out)
{
    Shape* s = o->shape;
    out->kind = 2;
    Box* b = s->box;
    Vec3f e;
    e.x = X(b->ext) * fabsf(b->rot->m[0]) + Y(b->ext) * fabsf(b->rot->m[3]) + Z(b->ext) * fabsf(b->rot->m[6]);
    e.y = X(b->ext) * fabsf(b->rot->m[1]) + Y(b->ext) * fabsf(b->rot->m[4]) + Z(b->ext) * fabsf(b->rot->m[7]);
    e.z = X(b->ext) * fabsf(b->rot->m[2]) + Y(b->ext) * fabsf(b->rot->m[5]) + Z(b->ext) * fabsf(b->rot->m[8]);
    out->Set(*b->pos, e);
    return 1;
}
