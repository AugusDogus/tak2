#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8020CAB0(void);
float fn_802F149C(float, float, float, float, Vec3f*, int);
void fn_802F12E4(const Vec3f&, const Vec3f&, char*);
}
struct V2 { F32 x, y; V2() {} V2(float a, float b) { x = a; y = b; } void Set(float a, float b) { x = a; y = b; } };
struct M4 { F32 m[16]; void SetPos(const Vec3f& p) { m[12] = p.x; m[13] = p.y; m[14] = p.z; } };
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f RandUp() { Vec3f d; Self(d).Set(fn_8020CAB0(), 0.0f, fn_8020CAB0()); NormFast(Self(d)); return d; }
extern "C" void fn_802F0490(Vec3f* c, float rad, float h, M4* o, int a)
{
    V2 u;
    do {
        float x = fn_8020CAB0(), y = fn_8020CAB0();
        u.x = x; u.y = y;
    } while (u.x * u.x + u.y * u.y > 1.0f);
    Vec3f p; Vec3f& rp = p;
    Vec3f t;
    rp.x = u.x * rad + c->x;
    rp.z = u.y * rad + c->z;
    float g = fn_802F149C(rp.x, rp.z, c->y, 0.5f, &t, a);
    float hh = rad * 0.1f;
    rp.y = (1.0f - (u.x * u.x + u.y * u.y)) * hh + (g + h);
    Vec3f n = RandUp(); fn_802F12E4(t, n, (char*)o);
    o->SetPos(p);
}
