#include "port/types.h"
struct Rect4 { F32 a, b, c, d; char pad[0x10]; };
struct W { char pad[0x78]; Rect4 r[4]; };
// Set rectangle i (0..3) from 0..255 components.
extern "C" void Sphere__SetCornerColorRGBA8(W* w, int i, int a, int b, int c, int d)
{
    i &= 3;
    w->r[i].a = (float)a * 0.003921568859f;   // 0x3b808081 (1/255)
    w->r[i].b = (float)b * 0.003921568859f;
    w->r[i].c = (float)c * 0.003921568859f;
    w->r[i].d = (float)d * 0.003921568859f;
}
