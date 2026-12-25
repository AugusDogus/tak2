#include "port/types.h"
#include "math/vec.h"
struct Q { Vec3f v; F32 w; };
// Normalizes the quaternion; returns 0 when its length is about zero.
extern "C" int fn_8020F15C(Q* q) {
    float len = fn_8018CF54((q->v * q->v).Ref().Sum() + q->w * q->w);
    if (len < 0.001f && len > -0.001f) return 0;
    len = 1.0f / len;
    q->v *= len;
    q->w *= len;
    return 1;
}
