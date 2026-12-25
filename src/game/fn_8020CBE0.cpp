#include "port/types.h"
static inline float Det2(float a, float b, float c, float d) { return a * d - c * b; }
static inline float Det3(float m0, float m1, float m2, float m3, float m4, float m5, float m6, float m7, float m8)
{
    return m0 * Det2(m4, m5, m7, m8) - m1 * Det2(m3, m5, m6, m8) + m2 * Det2(m3, m4, m6, m7);
}
static inline void Div(F32* d, float det)
{
    float k = 1.0f / det;
    d[0] *= k; d[1] *= k; d[2] *= k;
    d[3] *= k; d[4] *= k; d[5] *= k;
    d[6] *= k; d[7] *= k; d[8] *= k;
}
// Writes the inverse of the 3x3 matrix s to d; returns 0 (d untouched) when s is singular.
extern "C" int fn_8020CBE0(F32* s, F32* d)
{
    float det = Det3(s[0], s[1], s[2], s[3], s[4], s[5], s[6], s[7], s[8]);
    if (det == 0.0f) return 0;
    d[0] = Det2(s[4], s[5], s[7], s[8]);
    d[3] = -Det2(s[3], s[5], s[6], s[8]);
    d[6] = Det2(s[3], s[4], s[6], s[7]);
    d[1] = -Det2(s[1], s[2], s[7], s[8]);
    d[4] = Det2(s[0], s[2], s[6], s[8]);
    d[7] = -Det2(s[0], s[1], s[6], s[7]);
    d[2] = Det2(s[1], s[2], s[4], s[5]);
    d[5] = -Det2(s[0], s[2], s[3], s[5]);
    d[8] = Det2(s[0], s[1], s[3], s[4]);
    Div(d, det);
    return 1;
}
