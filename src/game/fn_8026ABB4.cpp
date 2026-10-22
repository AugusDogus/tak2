#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" {
extern const F32 lbl_80381F08[];
float fn_8018CF54(float);
}
extern "C" float fn_8026ABB4(V3* a, V3* b, V3* c, float f30, float f31)
{
    V3 d;
    d.x = c->x - a->x;
    d.y = c->y - a->y;
    d.z = c->z - a->z;
    V3 q = d;
    V3 t;
    t.x = q.x * q.x;
    t.y = q.y * q.y;
    t.z = q.z * q.z;
    float len = fn_8018CF54(t.x + t.y + t.z);
    float k = lbl_80381F08[0] / len;
    V3 n;
    n.x = q.x * k;
    n.y = q.y * k;
    n.z = q.z * k;
    V3 p;
    p.x = n.x * b->x;
    p.y = n.y * b->y;
    p.z = n.z * b->z;
    float dot = p.x + p.y + p.z;
    if (__builtin_fabsf(dot) >= f31)
        return f30;
    return f30 * f31 / (f31 - dot);
}
