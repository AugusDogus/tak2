#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" { extern F32 lbl_80381730[]; }
// Returns the constant vector.
extern "C" Vec3f fn_80259E3C(void)
{
    float k = lbl_80381730[0];
    Vec3f v(k, k, k);
    return v;
}
