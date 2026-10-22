#include "port/types.h"
struct V { F32 x, y, z; };
extern "C" void fn_802140F8(V* a, V* b, V* c, V* v, V* o) {
    V n = *v;
    V t;
    t.x = -n.x;
    t.y = -n.y;
    t.z = -n.z;
    n = t;
    V u = n;
    o->x = a->x * u.x + a->y * u.y + a->z * u.z;
    o->y = b->x * u.x + b->y * u.y + b->z * u.z;
    o->z = c->x * u.x + c->y * u.y + c->z * u.z;
}
