#include "port/types.h"
struct Key { U16 t; S16 v; };
struct Track { U16 n; U16 cur; GP(Key) k; F32 scale; };
extern "C" float fn_802ABF28(Track* o, unsigned t, int i)
{
    Key* k = o->k;
    float u = ((float)t - (float)k[i].t) / ((float)k[i + 1].t - (float)k[i].t);
    float a = (float)k[i].v * o->scale;
    float b = (float)k[i + 1].v * o->scale;
    return u * (b - a) + a;
}
