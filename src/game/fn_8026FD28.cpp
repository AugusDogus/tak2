#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
inline float Min(float a, float b) { if (!(b >= a)) return b; return a; }
inline float Max(float a, float b) { if (!(b <= a)) return b; return a; }
inline Vec3f Min(const Vec3f& a, const Vec3f& b) { return Vec3f(Min(a.x, b.x), Min(a.y, b.y), Min(a.z, b.z)); }
inline Vec3f Max(const Vec3f& a, const Vec3f& b) { return Vec3f(Max(a.x, b.x), Max(a.y, b.y), Max(a.z, b.z)); }
struct Box {
    Vec3f lo, hi;
    const Vec3f& Lo() const { return lo; }
    const Vec3f& Hi() const { return hi; }
};
// Overlap test of two boxes; writes the common box when out is given.
extern "C" int fn_8026FD28(Box* a, Box* b, Box* out)
{
    if (a->Hi().x < b->Lo().x || a->Lo().x > b->Hi().x || a->Hi().z < b->Lo().z || a->Lo().z > b->Hi().z ||
        a->Hi().y < b->Lo().y || !(a->Lo().y <= b->Hi().y))
        return 0;
    if (out) {
        out->lo = Max(b->lo, a->lo).Ref();
        out->hi = Min(b->hi, a->hi).Ref();
    }
    return 1;
}
