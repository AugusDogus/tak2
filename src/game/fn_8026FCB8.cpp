#include "port/types.h"
#include "math/vec.h"
extern "C" { extern F32 lbl_8038315C[]; }
extern "C" Vec3f fn_8026FCB8(Vec3f* p)
{
    Vec3f s = p[0] + p[1];
    return s * lbl_8038315C[0];
}
