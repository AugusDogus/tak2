// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
int Matrix__InvertOrthonormal(F32 *m, F32 *o) {
    float zero = 0.0f;
    o[0] = m[0];
    o[1] = m[4];
    o[2] = m[8];
    o[3] = zero;
    o[4] = m[1];
    o[5] = m[5];
    o[6] = m[9];
    o[7] = zero;
    o[8] = m[2];
    o[9] = m[6];
    o[10] = m[10];
    o[11] = zero;
    o[12] = (-m[12] * m[0]) - (m[13] * m[1]) - (m[14] * m[2]);
    o[13] = (-m[12] * m[4]) - (m[13] * m[5]) - (m[14] * m[6]);
    o[14] = (-m[12] * m[8]) - (m[13] * m[9]) - (m[14] * m[10]);
    o[15] = 1.0f;
    return 1;
}
}
