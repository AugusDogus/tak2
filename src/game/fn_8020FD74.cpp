#include "port/types.h"
#include "math/vec.h"
struct Q { Vec3f v; F32 w; };
extern "C" {
extern const F32 lbl_8037EDBC[];
extern const F32 lbl_8037EDC0[];
extern const F32 lbl_8037EDC4[];
extern const F32 lbl_8037EDC8[];
float fn_8018BDD4(float);
float fn_8018D424(float);
}
// out a3=4
extern "C" void fn_8020FD74(Q* a, float t, Q* b, Q* out)
{
    Vec3f sq(a->v.x * a->v.x, a->v.y * a->v.y, a->v.z * a->v.z);
    float one = lbl_8037EDBC[0];
    float c = sq.x + sq.y + sq.z + a->w * b->w;
    float s0, s1;
    if (!(c + one <= lbl_8037EDC0[0])) {
        if (!(one - c <= lbl_8037EDC0[0])) {
            float cc = c;
            if (!(cc >= lbl_8037EDC4[0]))
                cc = lbl_8037EDC4[0];
            if (!(cc <= one))
                cc = one;
            float th = fn_8018BDD4(cc);
            float sn = fn_8018D424(th);
            s0 = fn_8018D424((one - t) * th) / sn;
            s1 = fn_8018D424(t * th) / sn;
        } else {
            s0 = one - t;
            s1 = t;
        }
        Vec3f x1(a->v.x * s0, a->v.y * s0, a->v.z * s0);
        Vec3f x2(b->v.x * s1, b->v.y * s1, b->v.z * s1);
        Vec3f r(x1.x + x2.x, x1.y + x2.y, x1.z + x2.z);
        out->v = r;
        out->w = s0 * a->w + s1 * b->w;
    } else {
        out->v.x = -a->v.y;
        out->v.y = a->v.x;
        out->v.z = -a->w;
        out->w = a->v.z;
        float k = lbl_8037EDC8[0];
        float p = fn_8018D424((one - t) * k);
        float q = fn_8018D424(t * k);
        Vec3f x1(a->v.x * p, a->v.y * p, a->v.z * p);
        Vec3f x2(out->v.x * q, out->v.y * q, out->v.z * q);
        Vec3f r(x1.x + x2.x, x1.y + x2.y, x1.z + x2.z);
        out->v = r;
    }
}
