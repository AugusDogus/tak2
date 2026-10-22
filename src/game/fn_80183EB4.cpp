#include "port/types.h"
#include "math/vec.h"
static inline Vec3f Xform(const Mtx33& m, const Vec3f& v) {
    return Vec3f(v.x * m.m[0] + v.y * m.m[1] + v.z * m.m[2],
                 v.x * m.m[3] + v.y * m.m[4] + v.z * m.m[5],
                 v.x * m.m[6] + v.y * m.m[7] + v.z * m.m[8]);
}
extern "C" Vec3f fn_80183EB4(const char* x, const Vec3f& v) {
    return Xform(*(const Mtx33*)(x + 0x478), v - *(const Vec3f*)(x + 0x46c));
}
