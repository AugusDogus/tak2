#include "port/types.h"
struct V { F32 x, y, z; };
struct A { char pad[0xd0]; V lo; V hi; };
extern "C" void fn_802416FC(void* u, A* a, V* o) {
    F32* hi = &a->hi.x;
    if (hi[0] > o->x) o->x = hi[0];
    float t = -a->lo.x;
    if (t > o->x) o->x = t;
    V* lo = &a->lo;
    if (hi[1] > o->y) o->y = hi[1];
    t = -lo->y;
    if (t > o->y) o->y = t;
    if (hi[2] > o->z) o->z = hi[2];
    t = -lo->z;
    if (t > o->z) o->z = t;
}
