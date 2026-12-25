#include "port/types.h"
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405B98;                // guard of the function-local static below
extern Vec3f lbl_803BF758;              // the static result vector
float fn_8018D25C(float);               // cosf
float fn_8018D424(float);               // sinf
}
struct Swing { char p0[0x6c]; Vec3f vel; char p78[0xac - 0x78]; F32 yaw; };
// Release velocity of the swing in world space (a tenth of it), as a static vector.
extern "C" Vec3f* fn_800AFD88(Swing* p)
{
    if (!lbl_80405B98) lbl_80405B98 = 1;
    const Vec3f& v = p->vel;
    float x = v.x;
    x *= fn_8018D25C(p->yaw);
    float y = v.y;
    float z = v.x;
    z *= -fn_8018D424(p->yaw);
    lbl_803BF758.Set(x, y, z);
    lbl_803BF758 *= 0.1f;
    return &lbl_803BF758;
}
