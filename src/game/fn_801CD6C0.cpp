#include "port/types.h"
#include "math/vec.h"
struct Mtx44 {
    F32 m[16];
};
inline Vec3f operator*(const Vec3f& v, const Mtx44& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
inline float Z(const Vec3f& v) { return v.z; }
struct Lod { S32 f0; S32 preset; F32 f8[6]; F32 sq[6]; };
// Which distance band the point p (transformed by e) falls in: the preset band when set, else 5 behind the plane at sq[0], else the first threshold its squared length is below (4 when none).
extern "C" int fn_801CD6C0(Lod* o, const Vec3f& p, const Mtx44& e)
{
    if (o->preset != -1) return o->preset;
    Vec3f v = p * e;
    if (!(-Z(v) >= o->sq[0])) return 5;
    float sq = LenSq(v);
    F32* th = &o->sq[1];
    for (int i = 0; i < 4; i++) {
        if (sq < *th++) return i;
    }
    return 4;
}
