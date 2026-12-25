#include "port/types.h"
struct Corners { char pad[0xf0]; F32 c[8]; };
// Widget::SetCorners: four (x, y) corners.
extern "C" void Sphere__SetClipQuad(Corners* w, float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3)
{
    w->c[0] = x0;
    w->c[1] = y0;
    w->c[2] = x1;
    w->c[3] = y1;
    w->c[4] = x2;
    w->c[5] = y2;
    w->c[6] = x3;
    w->c[7] = y3;
}
