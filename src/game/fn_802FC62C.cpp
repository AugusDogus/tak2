#include "port/types.h"
struct O { char pad[0x3d8]; S32 n; };
extern "C" {
extern const F32 lbl_8038A850[];
void fn_802FC788(float, O*, int, int);
}
extern "C" void fn_802FC62C(O* o, F32* p, float w)
{
    float s = (float)o->n;
    float x = p[0] * s;
    float z = p[2] * s;
    int i = (int)x;
    int j = (int)z;
    float one = lbl_8038A850[0];
    float fx = x - (float)i;
    float fz = z - (float)j;
    float ax = w * (one - fx);
    float bz = one - fz;
    fn_802FC788(ax * bz, o, i, j);
    float bx = w * fx;
    fn_802FC788(bx * bz, o, i + 1, j);
    fn_802FC788(ax * fz, o, i, j + 1);
    fn_802FC788(bx * fz, o, i + 1, j + 1);
}
