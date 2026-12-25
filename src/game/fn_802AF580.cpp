// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
#include "math/vec.h"
struct Bone { char pad[0xd8]; GP(char) def; };
extern "C" {
Bone* Skeleton__GetBoneById(void*, int);
F32* fn_802AE24C(Bone*);
}
static inline Vec3f Transform(const F32* m, const Vec3f& v)
{
    float x = v.x, y = v.y, z = v.z;
    return Vec3f(x * m[0] + y * m[4] + z * m[8] + m[12], x * m[1] + y * m[5] + z * m[9] + m[13], x * m[2] + y * m[6] + z * m[10] + m[14]);
}
extern "C" void Skeleton__GetBoneModelOffsetPosition(void* skel, int id, Vec3f* out)
{
    Bone* b = Skeleton__GetBoneById(skel, id);
    if (b) {
        F32* m = fn_802AE24C(b);
        *out = Transform(m, *(Vec3f*)(b->def + 0xa0));
    }
}
