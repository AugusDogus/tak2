#include "port/types.h"
extern "C" { float fn_8018CF54(float x); extern const F32 lbl_80382A9C[]; extern const F32 lbl_80382AA0[]; extern const F32 lbl_80382AA4[]; }
struct V { F32 x, y, z; };
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" float fn_8026B8F0(V* v, float s) {
    float t;
    if (__builtin_fabsf(v->x) < lbl_80382A9C[0] && __builtin_fabsf(v->z) < lbl_80382A9C[0]) t = lbl_80382AA0[0];
    else {
        float x = v->x;
        t = x / fn_8018CF54(x * x + v->z * v->z);
    }
    return Clamp(t * s, lbl_80382AA4[0], lbl_80382AA0[0]);
}
