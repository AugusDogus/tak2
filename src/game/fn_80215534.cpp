#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8037F024[];
float fn_8018CF54(float);
}
static inline Vec3f Cross(const Vec3f& p, const Vec3f& q)
{
    return Vec3f(p.y * q.z - q.y * p.z, p.z * q.x - q.z * p.x, p.x * q.y - q.x * p.y);
}
// out a1=9
extern "C" void fn_80215534(F32* out, Vec3f* a, Vec3f* b)
{
    Vec3f c0 = Cross(*b, *a);
    Vec3f C = c0;
    Vec3f d0 = Cross(*a, C);
    *b = d0;
    float one = lbl_8037F024[0];
    Vec3f sq(C.x * C.x, C.y * C.y, C.z * C.z);
    float inv = one / fn_8018CF54(sq.x + sq.y + sq.z);
    Vec3f n0(C.x * inv, C.y * inv, C.z * inv);
    C = n0;
    Vec3f sq2(b->x * b->x, b->y * b->y, b->z * b->z);
    float inv2 = one / fn_8018CF54(sq2.x + sq2.y + sq2.z);
    Vec3f n1(b->x * inv2, b->y * inv2, b->z * inv2);
    *b = n1;
    Vec3f sq3(a->x * a->x, a->y * a->y, a->z * a->z);
    float inv3 = one / fn_8018CF54(sq3.x + sq3.y + sq3.z);
    Vec3f n2(a->x * inv3, a->y * inv3, a->z * inv3);
    *a = n2;
    out[0] = C.x; out[1] = C.y; out[2] = C.z;
    out[3] = b->x; out[4] = b->y; out[5] = b->z;
    out[6] = a->x; out[7] = a->y; out[8] = a->z;
}
