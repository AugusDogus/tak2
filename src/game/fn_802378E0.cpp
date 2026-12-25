// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct { F32 minX, minY, minZ, maxX, maxY, maxZ; } Aabb;
typedef struct { F32 l, t, r, b; } Rect;
static inline void RectSet(Rect *r, float l, float t, float rr, float b) {
    r->l = l;
    r->t = t;
    r->r = rr;
    r->b = b;
}
}
// Copies the fields of the record in a different order.
extern "C" void Rect__SetFromAabbXZ(Rect *r, Aabb *a) {
    RectSet(r, a->minX, a->minZ, a->maxX, a->maxZ);
}
