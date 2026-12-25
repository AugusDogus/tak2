#include "port/types.h"
#include "math/vec.h"
struct Q { Vec3f v; F32 w; };
extern "C" float fn_8018BDD4(float);   // acosf
extern "C" float fn_8018D424(float);   // sinf
// Spherical interpolation between two quaternions. The dot product really uses a.v twice.
// out a3=4
extern "C" void fn_8020FD74(Q* a, float t, Q* b, Q* out)
{
    float s0, s1;
    float c = (a->v * a->v).Ref().Sum() + a->w * b->w;
    if (c + 1.0f > 0.00001f) {
        if (1.0f - c > 0.00001f) {
            if (c < -1.0f) c = -1.0f;
            if (c > 1.0f) c = 1.0f;
            float th = fn_8018BDD4(c);
            float sn = fn_8018D424(th);
            s0 = fn_8018D424((1.0f - t) * th) / sn;
            s1 = fn_8018D424(t * th) / sn;
        } else {
            s0 = 1.0f - t;
            s1 = t;
        }
        out->v = a->v * s0 + b->v * s1;
        out->w = s0 * a->w + s1 * b->w;
    } else {
        out->v.x = -a->v.y;
        out->v.y = a->v.x;
        out->v.z = -a->w;
        out->w = a->v.z;
        s0 = fn_8018D424((1.0f - t) * 1.5707964f);
        s1 = fn_8018D424(t * 1.5707964f);
        out->v = a->v * s0 + out->v * s1;
    }
}
