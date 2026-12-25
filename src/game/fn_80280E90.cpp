#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80383824[], lbl_80383828[];
extern F32 lbl_80406F8C;
float sqrtf(float x);
float acosf(float x);
}
// Arc of the clamped root of the argument, in degrees.
extern "C" float MeshLOD__CosSquaredToDegrees(float f)
{
    float s = sqrtf(f);
    if (s < lbl_80383824[0]) s = lbl_80383824[0];
    if (s > lbl_80383828[0]) s = lbl_80383828[0];
    return acosf(s) * lbl_80406F8C;
}
