#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037ED94[];
extern F32 lbl_80406F88;
float sinf(float x);
float cosf(float x);
}
// Builds the quaternion (axis * sin, cos) of half the angle about the axis.
extern "C" int fn_8020F374(Vec3f* axis, F32* q, float angle)
{
    float h = angle * lbl_8037ED94[0];
    float s = sinf(h * lbl_80406F88);
    float c = cosf(h * lbl_80406F88);
    Vec3f v = *axis * s;
    *(Vec3f*)q = v;
    q[3] = c;
}
