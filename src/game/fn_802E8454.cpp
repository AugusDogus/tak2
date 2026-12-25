#include "port/types.h"
struct O { char a[0x14c]; F32 f14c; char b[8]; F32 f158; F32 f15c; };
extern "C" float fn_8018CF54(float x);
extern "C" int fn_802E8454(int u, O* o, float t)
{
    if (o && o->f14c != 0.0f) {
    float s = fn_8018CF54(o->f14c);
    float p = t * s;
    o->f158 = p;
    o->f15c = 1.0f / (s - p);
    return 1;
    }
    return 0;
}
