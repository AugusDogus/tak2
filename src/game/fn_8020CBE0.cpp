#include "port/types.h"
extern "C" {
extern const F32 lbl_8037ECBC[];
extern const F32 lbl_8037ECC0[];
}
extern "C" int fn_8020CBE0(F32* m, F32* o)
{
    float t = m[3] * m[8] - m[6] * m[5];
    float c0 = m[4] * m[8] - m[7] * m[5];
    float c6 = m[3] * m[7] - m[6] * m[4];
    float det = m[0] * c0 - m[1] * t + m[2] * c6;
    if (det == lbl_8037ECBC[0])
        return 0;
    float c3 = m[6] * m[5] - m[3] * m[8];
    float c1 = m[7] * m[2] - m[1] * m[8];
    float c4 = m[0] * m[8] - m[6] * m[2];
    float c7 = m[6] * m[1] - m[0] * m[7];
    float c2 = m[1] * m[5] - m[4] * m[2];
    float c5 = m[3] * m[2] - m[0] * m[5];
    float c8 = m[0] * m[4] - m[3] * m[1];
    float k = lbl_8037ECC0[0] / det;
    o[8] = c8 * k;
    o[0] = c0 * k;
    o[1] = c1 * k;
    o[2] = c2 * k;
    o[3] = c3 * k;
    o[4] = c4 * k;
    o[5] = c5 * k;
    o[6] = c6 * k;
    o[7] = c7 * k;
    return 1;
}
