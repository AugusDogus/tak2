#include "port/types.h"
#include "math/vec.h"
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// Negates in place and returns the result by value.
static inline Vec3f Negate(Vec3f& v) { v = -v; return v; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
// Translation part of a view matrix: the negated position in the frame of the three axes.
extern "C" void fn_802140F8(Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* v, Vec3f* o) {
    Vec3f n = *v;
    Negate(n);
    o->x = Dot(*a, n);
    o->y = Dot(*b, n);
    o->z = Dot(*c, n);
}
