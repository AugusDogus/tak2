#include "port/types.h"
struct R { F32 x0, y0, x1, y1; };
extern "C" const float lbl_80384B18[];
extern "C" int SpatialGrid__IsBoundsInCell(R* a, R* b) {
    int r = 0;
    float areaB = (b->x1 - b->x0) * (b->y1 - b->y0);
    float areaA = (a->x1 - a->x0) * (a->y1 - a->y0) * lbl_80384B18[0];
    if (!(areaB < areaA)) { r = 1; }
    else {
        int in = 0;
        if (!(b->x1 < a->x0)) if (!(b->x0 > a->x1)) if (!(b->y0 > a->y1)) in = b->y1 >= a->y0;
        if (!in) r = 1;
    }
    return r;
}
