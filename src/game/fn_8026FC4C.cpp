#include "port/types.h"
struct V { F32 x, y, z; };
struct B { V mn; V mx; };
extern "C" int AABB__ContainsPoint(B* b, V* p) {
    int r = 0;
    if (!(p->x < b->mn.x)) if (!(p->y < b->mn.y)) if (!(p->z < b->mn.z)) {
        V* mx = &b->mx;
        if (!(p->x > mx->x)) if (!(p->y > mx->y)) r = p->z <= mx->z;
    }
    return r;
}
