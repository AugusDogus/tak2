#include "port/types.h"
struct O { GP(F32) v; F32 n; };
extern "C" {
int MemFree(void*);
F32* MemAlloc(int, int);
int fn_802F3DB4(void*); // out a1=0x3000
float PerlinNoise__TileableNoise1(void*, float, float);
}
extern "C" void fn_802EA668(O* o, float range, int n)
{
    char state[0x3838];
    if (o->v)
        MemFree(o->v);
    o->v = MemAlloc(n * 4, 8);
    fn_802F3DB4(state);
    o->n = n - 1;
    float step = range / o->n;
    float x = 0.0f;
    float mx = -1.0f;
    float mn = 1.0f;
    int i;
    for (i = 0; i < n; i++) {
        o->v[i] = PerlinNoise__TileableNoise1(state, x, range);
        if (o->v[i] > mx)
            mx = o->v[i];
        if (o->v[i] < mn)
            mn = o->v[i];
        x += step;
    }
    float d = mx - mn;
    float mid = d * 0.5f + mn;
    float k = 2.0f / d;
    for (i = 0; i < n; i++)
        o->v[i] = (o->v[i] - mid) * k;
}
