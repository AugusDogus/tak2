#include "port/types.h"
struct V { F32 x, y, z; };
struct Box { V lo, hi; };
struct P { F32 x, y, z, r; };
extern "C" int AABB__OverlapsSphereBounds(Box* b, P* p) {
    V mn;
    V mx;
    V* h = &b->hi;
    V* m = &mn;
    float r = p->r;
    mx.x = p->x + r;
    mx.y = p->y + r;
    mn.x = p->x - r;
    mn.y = p->y - r;
    mn.z = p->z - r;
    mx.z = p->z + r;
    if (b->hi.x < mn.x) return 0;
    if (b->lo.x > mx.x) return 0;
    if (h->z < m->z) return 0;
    if (b->lo.z > mx.z) return 0;
    if (h->y < m->y) return 0;
    return b->lo.y <= mx.y;
}
