#include "port/types.h"
extern "C" float lbl_80406398;
struct V { F32 x, y, z; };
struct O { char pad[0x24]; F32 s; };
extern "C" void fn_802F6154(O* o, V* a, V* b, V* r, V* q) {
    float g = lbl_80406398;
    float s = o->s;
    r->x = a->x + b->z * s; r->y = a->y + g; r->z = a->z - b->x * s;
    float t = o->s;
    q->z = a->z + b->x * t; q->x = a->x - b->z * t; q->y = a->y + g;
}
