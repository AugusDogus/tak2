#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct O { char pad[0x20]; F32 f20, f24; };
extern "C" {
extern F32 lbl_80406F88;
extern const F32 lbl_8038A1D8[];
float fn_8020CAB0(void);
float fn_802EB94C(O*, V3*, V3*); // out a3=3
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_802EAE90(O*, V3*, V3*, V3*, V3*);
}
static inline V3 Cross(const V3& a, const V3& b)
{
    return V3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
extern "C" void fn_802EABA0(O* o, V3* p, float t)
{
    float r = fn_8020CAB0();
    float ang = r * o->f24 + t;
    PORT_TEMP0(V3, n);   // passed by address to guest code (guest stack on the host)
    float h = p->x;
    float hh = fn_802EB94C(o, p, &n);
    PORT_TEMP(V3, q)(h, hh + o->f20, p->z);
    ang = ang * lbl_80406F88;
    float s = fn_8018D424(ang);
    float c = fn_8018D25C(ang);
    V3 d(s, lbl_8038A1D8[0], c);
    V3 w = Cross(n, d);
    PORT_TEMP(V3, w2)(w);
    PORT_TEMP(V3, u)(Cross(w2, n));
    fn_802EAE90(o, &q, &w2, &n, &u);
}
