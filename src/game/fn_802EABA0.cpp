#include "port/types.h"
#include "math/vec.h"
struct O { char pad[0x20]; F32 f20, f24; };
extern "C" {
extern const F32 lbl_80406F88;
float fn_8020CAB0(void);
float fn_802EB94C(O*, Vec3f*, Vec3f*); // out a3=3
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_802EAE90(O*, Vec3f*, Vec3f*, Vec3f*, Vec3f*);
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
extern "C" void fn_802EABA0(O* o, Vec3f* p, float t)
{
    t += fn_8020CAB0() * o->f24;
    PORT_TEMP0(Vec3f, n);   // passed by address to guest code (guest stack on the host)
    float x = p->x;
    PORT_TEMP(Vec3f, q)(x, fn_802EB94C(o, p, &n) + o->f20, p->z);
    t *= lbl_80406F88;
    Vec3f d(fn_8018D424(t), 0.0f, fn_8018D25C(t));
    PORT_TEMP(Vec3f, w)(Cross(n, d));
    PORT_TEMP(Vec3f, u)(Cross(w, n));
    fn_802EAE90(o, &q, &w, &n, &u);
}
