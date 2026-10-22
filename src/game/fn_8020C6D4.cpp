#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const float lbl_8037EC98[], lbl_8037EC9C[];
float fn_8018CF54(float);
}
static inline float Len(const Vec3f& v)
{
    Vec3f sq(v.x * v.x, v.y * v.y, v.z * v.z);
    return fn_8018CF54(sq.x + sq.y + sq.z);
}
// out a4=16
extern "C" void fn_8020C6D4(Vec3f* eye, Vec3f* tgt, Vec3f* up, F32* m)
{
    Vec3f d0(eye->x - tgt->x, eye->y - tgt->y, eye->z - tgt->z);
    Vec3f d = d0;
    float one = lbl_8037EC98[0];
    float inv = one / Len(d);
    Vec3f zn(d.x * inv, d.y * inv, d.z * inv);
    Vec3f z = zn;
    Vec3f pr(up->x * z.x, up->y * z.y, up->z * z.z);
    float dot = pr.x + pr.y + pr.z;
    Vec3f s(z.x * dot, z.y * dot, z.z * dot);
    Vec3f yv(up->x - s.x, up->y - s.y, up->z - s.z);
    Vec3f y1 = yv;
    float inv2 = one / Len(y1);
    Vec3f yn(y1.x * inv2, y1.y * inv2, y1.z * inv2);
    Vec3f y = yn;
    Vec3f xv(y.y * z.z - z.y * y.z, z.x * y.z - y.x * z.z, y.x * z.y - y.y * z.x);
    Vec3f x = xv;
    m[0] = x.x;
    m[4] = x.y;
    m[8] = x.z;
    m[1] = y.x;
    m[5] = y.y;
    m[9] = y.z;
    m[2] = z.x;
    m[6] = z.y;
    m[10] = z.z;
    float zero = lbl_8037EC9C[0];
    m[12] = -(x.x * eye->x) - x.y * eye->y - x.z * eye->z;
    m[13] = -(y.x * eye->x) - y.y * eye->y - y.z * eye->z;
    m[3] = zero;
    m[14] = -(z.x * eye->x) - z.y * eye->y - z.z * eye->z;
    m[7] = zero;
    m[15] = one;
    m[11] = zero;
}
