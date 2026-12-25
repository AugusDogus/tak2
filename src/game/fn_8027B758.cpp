#include "port/types.h"
#include "math/vec.h"
static inline float Min(float a, float b) { if (b < a) return b; return a; }
static inline float Max(float a, float b) { if (b > a) return b; return a; }
static inline Vec3f Min(const Vec3f& a, const Vec3f& b) { return Vec3f(Min(a.x, b.x), Min(a.y, b.y), Min(a.z, b.z)); }
static inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
struct Obj { char pad0[0x28]; Vec3f lo, hi; };
// Grows a box by the bounds of the model, or copies them.
extern "C" void fn_8027B758(Obj* o, Vec3f* lo, Vec3f* hi, int grow)
{
    if (grow) {
        *lo = Min(o->lo, *lo);
        *hi = Max(o->hi, *hi);
    } else {
        *lo = o->lo;
        *hi = o->hi;
    }
}
