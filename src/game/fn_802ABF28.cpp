#include "port/types.h"
struct O { char pad[4]; GP(U16) tbl; F32 scale; };
extern "C" float fn_802ABF28(O* o, unsigned t, int idx)
{
    U16* p = (U16*)((char*)o->tbl + idx * 4);
    float t0 = (float)p[0];
    float u = ((float)t - t0) / ((float)p[2] - t0);
    float s0 = (float)(int)(short)p[1] * o->scale;
    float s1 = (float)(int)(short)p[3];
    return u * (s1 * o->scale - s0) + s0;
}
