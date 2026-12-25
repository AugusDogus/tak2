#include "port/types.h"
struct Cell { char pad[0x48]; U32 fl; char pad2[0xdc - 0x4c]; F32 f; };
struct B { char pad[0x10]; char sub[1]; };
struct O { char pad[0x4c]; char p4c[0x40]; GP(B) p8c; S32 p90; S32 w; S32 h; F32 scale; char pad2[0x374 - 0xa0]; S32 on; F32 inv; };
extern "C" {
Cell* fn_80308024(void*, int, int);
void fn_8020E6CC(char*, char*);
}
static inline float Clamp(float v, float lo, float hi) { if (!(v >= lo)) return lo; if (!(v <= hi)) return hi; return v; }
extern "C" void fn_802E14FC(O* o, float a, float f2)
{
    o->on = 1;
    a = a / o->scale;
    float k = a * a;
    for (int y = 0; y < o->h; y++)
        for (int x = 0; x < o->w; x++) {
            Cell* c = fn_80308024(o, x, y);
            if (c->fl & 1) continue; c->f = k;
        }
    o->inv = 1.0f - Clamp(f2, 0.0f, 1.0f);
    if (o->p8c) fn_8020E6CC(o->p8c->sub, o->p4c);
}
