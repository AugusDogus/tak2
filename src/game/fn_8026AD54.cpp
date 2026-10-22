#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" {
extern const F32 lbl_80381F10[];
float fn_8018CF54(float);
}
extern "C" float fn_8026AD54(V3* a, V3* b, V3* c, V3* d, float f30, float f31)
{
    V3 e;
    e.x = c->x - a->x;
    e.y = c->y - a->y;
    e.z = c->z - a->z;
    V3 q = e;
    V3 sq;
    sq.x = q.x * q.x;
    sq.y = q.y * q.y;
    sq.z = q.z * q.z;
    float len = fn_8018CF54(sq.x + sq.y + sq.z);
    float k = lbl_80381F10[0] / len;
    V3 n;
    n.x = q.x * k;
    n.z = q.z * k;
    n.y = q.y * k;
    V3 p1;
    p1.x = n.x * b->x;
    p1.y = n.y * b->y;
    p1.z = n.z * b->z;
    V3 p2;
    p2.x = n.x * d->x;
    p2.y = n.y * d->y;
    p2.z = n.z * d->z;
    float s1 = p1.x + p1.y + p1.z;
    float s2 = p2.x + p2.y + p2.z;
    float diff = s1 - s2;
    if (__builtin_fabsf(diff) >= f31)
        return f30;
    return f30 * (diff / f31 + lbl_80381F10[0]);
}
