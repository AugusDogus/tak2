#include "port/types.h"
struct Rect4 { F32 a, b, c, d; char pad[0x10]; };
struct W { char pad[0x78]; Rect4 r[4]; };
// Set rectangle i (0..3).
extern "C" void Sphere__SetCornerColor(W* w, int i, float a, float b, float c, float d)
{
    i &= 3;
    w->r[i].a = a;
    w->r[i].b = b;
    w->r[i].c = c;
    w->r[i].d = d;
}
