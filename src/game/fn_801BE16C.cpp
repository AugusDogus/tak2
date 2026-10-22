#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8037A214[];       // 1.0
extern const F32 lbl_8037A218[];       // 0.0
float fn_8018CF54(float);                // sqrtf
void fn_801BDA74(void*, void*, void*);   // debug line; in a1=3 a2=3
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    return Vec3f(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

// Debug marker for a surface point: the normal n (length r) forwards in colour a and backwards in
// colour b, two tangent axes and a 2r square around p in colour c.
extern "C" void fn_801BE16C(Vec3f* p, Vec3f* n, void* ca, void* cb, void* cc, float r)
{
    Vec3f u, v;
    float l = fn_8018CF54(n->y * n->y + n->z * n->z);
    if (IsZero(l, lbl_8037A214[0])) {
        float inv = lbl_8037A214[0] / fn_8018CF54(n->x * n->x + n->y * n->y);
        u = Vec3f(n->y * inv, -n->x * inv, lbl_8037A218[0]);
        v = Cross(u, *n);
    } else {
        float inv = lbl_8037A214[0] / l;
        v = Vec3f(lbl_8037A218[0], -n->z * inv, n->y * inv);
        u = Cross(*n, v);
    }
    u = u * r;
    Vec3f nr = *n * r;
    v = v * r;
    Vec3f a;
    Vec3f b;
    a = *p + nr;
    fn_801BDA74(p, &a, ca);
    a = *p - nr;
    fn_801BDA74(p, &a, cb);
    a = *p - u;
    b = *p + u;
    fn_801BDA74(&a, &b, cc);
    a = *p - v;
    b = *p + v;
    fn_801BDA74(&a, &b, cc);
    Vec3f e = *p - v;
    a = e - u;
    Vec3f c = e + u;
    fn_801BDA74(&a, &c, cc);
    e = *p + v;
    a = e - u;
    c = e + u;
    fn_801BDA74(&a, &c, cc);
    e = *p - v;
    Vec3f f = *p + v;
    a = e - u;
    c = f - u;
    fn_801BDA74(&a, &c, cc);
    e = *p - v;
    f = *p + v;
    a = e + u;
    c = f + u;
    fn_801BDA74(&a, &c, cc);
}
