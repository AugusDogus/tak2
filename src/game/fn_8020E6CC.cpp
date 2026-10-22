#include "port/types.h"
extern "C" {
extern const float lbl_8037ED28[], lbl_8037ED2C[];
}
static inline int Tiny(float x, float one)
{
    union { float f; int i; } u, k;
    u.f = x;
    k.f = one;
    unsigned e = ((unsigned)u.i >> 23) & 0xff;
    if (e != 0)
        return !((unsigned)(e + 0x7f) > (((unsigned)k.i >> 23) & 0xff));
    return 1;
}
// out a2=16
extern "C" int fn_8020E6CC(const F32* m, F32* out)
{
    float p[9];
    p[0] = m[0]; p[1] = m[1]; p[2] = m[2];
    p[3] = m[4]; p[4] = m[5]; p[5] = m[6];
    p[6] = m[8]; p[7] = m[9]; p[8] = m[10];
    float m1 = p[3] * p[8] - p[6] * p[5];
    float m0 = p[4] * p[8] - p[7] * p[5];
    float m2 = p[3] * p[7] - p[6] * p[4];
    float det = p[2] * m2 + (p[0] * m0 - p[1] * m1);
    if (Tiny(det, lbl_8037ED28[0]))
        return 0;
    float id = lbl_8037ED28[0] / det;
    out[0] = (p[4] * p[8] - p[7] * p[5]) * id;
    out[1] = (p[7] * p[2] - p[1] * p[8]) * id;
    out[2] = (p[1] * p[5] - p[4] * p[2]) * id;
    out[4] = (p[6] * p[5] - p[3] * p[8]) * id;
    out[5] = (p[0] * p[8] - p[6] * p[2]) * id;
    out[6] = (p[3] * p[2] - p[0] * p[5]) * id;
    out[8] = (p[3] * p[7] - p[6] * p[4]) * id;
    out[9] = (p[6] * p[1] - p[0] * p[7]) * id;
    out[10] = (p[0] * p[4] - p[3] * p[1]) * id;
    float z = lbl_8037ED2C[0];
    out[3] = z;
    out[7] = z;
    out[11] = z;
    float c1 = m[8] * m[14] - m[10] * m[12];
    float c2 = m[4] * m[14] - m[6] * m[12];
    float c3 = m[9] * m[14] - m[10] * m[13];
    float c4 = m[5] * m[14] - m[6] * m[13];
    float c5 = m[4] * m[13] - m[5] * m[12];
    float c6 = m[8] * m[13] - m[9] * m[12];
    out[12] = -id * (m[6] * c6 + (m[4] * c3 - m[5] * c1));
    out[13] = id * (m[2] * c6 + (m[0] * c3 - m[1] * c1));
    out[14] = -id * (m[2] * c5 + (m[0] * c4 - m[1] * c2));
    out[15] = lbl_8037ED28[0];
    return 1;
}
