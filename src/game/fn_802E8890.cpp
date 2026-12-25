#include "port/types.h"
#include "math/vec.h"
struct Mtx44 { F32 m[16]; };
inline Vec3f operator*(const Vec3f& v, const Mtx44& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
struct O { char pad[0x108]; GP(Vec3f) c; char pad2[0x14c - 0x10c]; F32 r; };
extern "C" int fn_802E8890(void* unused, Mtx44* M, O* o, F32* out) {
    if (o->r == 0.0f) {
        *out = 0.0f;
        return 1;
    }
    Vec3f p = *o->c * *M;
    *out = (p * p).Ref().Sum();
    return *out < o->r;
}
