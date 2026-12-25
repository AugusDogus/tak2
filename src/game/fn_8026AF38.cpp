#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8026AA14(Vec3f* a, Vec3f* b, Vec3f* c, float gain, float range);
float fn_8026ABB4(Vec3f* a, Vec3f* b, Vec3f* c, float gain, float range);
float fn_8026AD54(Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* d, float gain, float range);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline bool Zero(const Vec3f& v) { return __builtin_fabsf(LenSq(v)) < 0.0000001f; }
// Gain between two points moving with velocities b and d: picks the form for a source or listener at rest.
extern "C" float fn_8026AF38(Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* d, float gain, float range)
{
    bool still = Zero(*b);
    bool still2 = Zero(*d);
    if (still && still2) return gain;
    if (still) return fn_8026AA14(a, c, d, gain, range);
    if (still2) return fn_8026ABB4(a, b, c, gain, range);
    return fn_8026AD54(a, b, c, d, gain, range);
}
