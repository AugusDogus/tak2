#include "port/types.h"
struct O { char pad[0x3d8]; S32 n; };
extern "C" void WaterCell__SetPhysicsHeight(O*, int, int, float);
// Splats weight w bilinearly over the four grid cells around p.
extern "C" void fn_802FC62C(O* o, F32* p, float w)
{
    float s = (float)o->n;
    float x = p[0] * s;
    float z = p[2] * s;
    int i = (int)x, j = (int)z;
    int i1 = i + 1, j1 = j + 1;
    float fx = x - (float)i;
    float fz = z - (float)j;
    WaterCell__SetPhysicsHeight(o, i, j, w * (1.0f - fx) * (1.0f - fz));
    WaterCell__SetPhysicsHeight(o, i1, j, w * fx * (1.0f - fz));
    WaterCell__SetPhysicsHeight(o, i, j1, w * (1.0f - fx) * fz);
    WaterCell__SetPhysicsHeight(o, i1, j1, w * fx * fz);
}
