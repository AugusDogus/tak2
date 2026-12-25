// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct Rect {
    F32 x1, y1, x2, y2;
} Rect;

void Rect__ExpandToSquare(Rect *r) {
    float x2 = r->x2;
    float x1 = r->x1;
    float y2 = r->y2;
    float y1 = r->y1;
    float w = x2 - x1;
    float h = y2 - y1;
    float d;
    float  d_b;

    if (!(w <= h)) {
        d = (w - h) * 0.5f;
        r->y1 = y1 - d;
        r->y2 = y2 + d;
        return;
    }
    if (w >= h) {
        return;
    }
    d_b = (h - w) * 0.5f;
    r->x1 = x1 - d_b;
    r->x2 = x2 + d_b;
}
}
