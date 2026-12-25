#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405B98;                // guard of the function-local static below
extern Vec3f lbl_803BF758;              // the static result vector
float cosf(float);               // cosf
float sinf(float);               // sinf
}
struct Swing { char p0[0x6c]; Vec3f vel; char p78[0xac - 0x78]; F32 yaw; };
// Release velocity of the swing in world space (a tenth of it), as a static vector.
extern "C" Vec3f* fn_800AFD88(Swing* p)
{
    if (!lbl_80405B98) lbl_80405B98 = 1;
    const Vec3f& v = p->vel;
    float x = v.x;
    x *= cosf(p->yaw);
    float y = v.y;
    float z = v.x;
    z *= -sinf(p->yaw);
    lbl_803BF758.Set(x, y, z);
    lbl_803BF758 *= 0.1f;
    return &lbl_803BF758;
}
