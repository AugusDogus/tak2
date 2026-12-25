#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037CDF0[];
extern F32 lbl_8037CDF4[];
void CActor_MarkForDeath(void* o, float f);
}
// When the horizontal distance between the position (+0x34) and the target (+0x544) exceeds the limit, calls CActor_MarkForDeath with the constant.
extern "C" void fn_801F9CA8(char* o)
{
    float k = lbl_8037CDF0[0];
    Vec3f a(k, k, k);
    Vec3f b(k, k, k);
    Vec3f c(k, k, k);
    a = PORT_F(Vec3f, o, 0x544);
    b = PORT_F(Vec3f, o, 0x34);
    Vec3f t = b - a;
    c = t;
    float l = sqrtf(c.x * c.x + c.z * c.z);
    if (l > lbl_8037CDF4[0]) CActor_MarkForDeath(o, k);
}
