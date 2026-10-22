#include "port/types.h"
struct V3 { F32 x, y, z; };
struct O { char pad[0x24]; F32 yaw, pitch, lo, hi; };
struct G { char pad[0x40]; V3 p; };
extern "C" {
extern F32 lbl_80406F68;
extern GP(G) lbl_8040572C;
extern const F32 lbl_8037F230[];
extern const F32 lbl_8037F234[];
void fn_80217BAC(O*, V3*); // out a2=3
float fn_8018C24C(float, float);
float fn_8018CF54(float);
}
static inline float At2(float y, float x)
{
    float a;
    if (x == lbl_8037F230[0]) {
        if (y == lbl_8037F230[0])
            a = lbl_8037F230[0];
        else if (y > lbl_8037F230[0])
            a = lbl_80406F68 * lbl_8037F234[0];
        else
            a = -lbl_80406F68 * lbl_8037F234[0];
    } else
        a = fn_8018C24C(y, x);
    return a;
}
extern "C" void fn_8021765C(O* o)
{
    V3 v;
    fn_80217BAC(o, &v);
    V3 p = lbl_8040572C->p;
    V3 d;
    d.z = p.z - v.z;
    d.y = p.y - v.y;
    d.x = p.x - v.x;
    float t = At2(d.x, d.z);
    o->yaw = t;
    float len = fn_8018CF54(d.x * d.x + d.z * d.z);
    float u = At2(d.y, len);
    o->pitch = u;
    if (!(u >= o->lo))
        o->pitch = o->lo;
    if (!(o->pitch <= o->hi))
        o->pitch = o->hi;
}
