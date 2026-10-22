#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x14c]; F32 f14c; char b[8]; F32 f158; F32 f15c; };
extern "C" {
extern F32 lbl_8038A168[], lbl_8038A16C[];
float fn_8018CF54(float x);
}
extern "C" int fn_802E8454(int u, O* o, float t)
{
    if (!o) return 0;
    float k = lbl_8038A168[0];
    float v = o->f14c;
    if (v == k) return 0;
    float s = fn_8018CF54(v);
    float p = t * s;
    float d = s - p;
    o->f158 = p;
    o->f15c = lbl_8038A16C[0] / d;
    return 1;
}
