#include "port/types.h"
struct V3 { F32 x, y, z; };
// Reflect point v in the plane (n = p[0..2], offset p[3]): out = v - n * 2 * (n . v + p[3]).
static inline float Inline1(V3& t) { return t.x + t.y + t.z; }
extern "C" void fn_801C98DC(F32* p, V3* v, V3* out)
{
    V3 t;
    t.x = p[0] * v->x;
    t.y = p[1] * v->y;
    t.z = p[2] * v->z;
    float d = Inline1(t) + p[3];
    d = d + d;
    V3 q;
    q.x = p[0] * d;
    q.y = p[1] * d;
    q.z = p[2] * d;
    t.x = v->x - q.x;
    t.y = v->y - q.y;
    t.z = v->z - q.z;
    *out = t;
}
