#include "port/types.h"
struct O { char pad[8]; F32 x; char pad2[4]; F32 y; F32 r; };
extern "C" int fn_802C553C(O* o, float x1, float y1, float x2, float y2) {
    float dy = y2 - y1;
    float dx = x2 - x1;
    float ey = y1 - o->y;
    float ex = x1 - o->x;
    float c = ex * ex + ey * ey - o->r * o->r;
    float b = ex * dx + ey * dy;
    float a = dx * dx + dy * dy;
    float disc = b * b - a * c;
    if (!(disc >= 0.0f)) return 0;
    if (!(b < 0.0f)) return b * b <= disc;
    float s = a + b;
    int r = 0;
    if (s >= 0.0f || s * s <= disc) r = 1;
    return r;
}
