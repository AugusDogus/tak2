#include "port/types.h"
#include "math/vec.h"
extern "C" Vec3f fn_80184004(const char* x, const Vec3f& v) {
    const Mtx33& m = *(const Mtx33*)(x + 0x478);
    return Vec3f(v.x * m.m[0] + v.y * m.m[1] + v.z * m.m[2],
                 v.x * m.m[3] + v.y * m.m[4] + v.z * m.m[5],
                 v.x * m.m[6] + v.y * m.m[7] + v.z * m.m[8]);
}
