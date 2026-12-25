#include "port/types.h"
static inline float Det2(float a, float b, float c, float d) { return a * d - c * b; }
static inline float Det3(float a, float b, float c, float d, float e, float f, float g, float h, float i)
{
    return a * Det2(e, f, h, i) - b * Det2(d, f, g, i) + c * Det2(d, e, g, h);
}
static inline float Det4(const F32* m)
{
    float a00 = m[0], a01 = m[1], a02 = m[2], a03 = m[3];
    float a10 = m[4], a11 = m[5], a12 = m[6], a13 = m[7];
    float a20 = m[8], a21 = m[9], a22 = m[10], a23 = m[11];
    float a30 = m[12], a31 = m[13], a32 = m[14], a33 = m[15];
    return a00 * Det3(a11, a12, a13, a21, a22, a23, a31, a32, a33)
         - a01 * Det3(a10, a12, a13, a20, a22, a23, a30, a32, a33)
         + a02 * Det3(a10, a11, a13, a20, a21, a23, a30, a31, a33)
         - a03 * Det3(a10, a11, a12, a20, a21, a22, a30, a31, a32);
}
// Divides all elements by s.
static inline void Div(F32* m, float s)
{
    float k = 1.0f / s;
    m[0] *= k;
    m[1] *= k;
    m[2] *= k;
    m[3] *= k;
    m[4] *= k;
    m[5] *= k;
    m[6] *= k;
    m[7] *= k;
    m[8] *= k;
    m[9] *= k;
    m[10] *= k;
    m[11] *= k;
    m[12] *= k;
    m[13] *= k;
    m[14] *= k;
    m[15] *= k;
}
// 4x4 matrix inverse by cofactors (d = inverse(m)); 0 when singular.
extern "C" int fn_8020E088(const F32* m, F32* d)
{
    float det = Det4(m);
    if (det == 0.0f) return 0;
    d[0] = Det3(m[5], m[6], m[7], m[9], m[10], m[11], m[13], m[14], m[15]);
    d[4] = -Det3(m[4], m[6], m[7], m[8], m[10], m[11], m[12], m[14], m[15]);
    d[8] = Det3(m[4], m[5], m[7], m[8], m[9], m[11], m[12], m[13], m[15]);
    d[12] = -Det3(m[4], m[5], m[6], m[8], m[9], m[10], m[12], m[13], m[14]);
    d[1] = -Det3(m[1], m[2], m[3], m[9], m[10], m[11], m[13], m[14], m[15]);
    d[5] = Det3(m[0], m[2], m[3], m[8], m[10], m[11], m[12], m[14], m[15]);
    d[9] = -Det3(m[0], m[1], m[3], m[8], m[9], m[11], m[12], m[13], m[15]);
    d[13] = Det3(m[0], m[1], m[2], m[8], m[9], m[10], m[12], m[13], m[14]);
    d[2] = Det3(m[1], m[2], m[3], m[5], m[6], m[7], m[13], m[14], m[15]);
    d[6] = -Det3(m[0], m[2], m[3], m[4], m[6], m[7], m[12], m[14], m[15]);
    d[10] = Det3(m[0], m[1], m[3], m[4], m[5], m[7], m[12], m[13], m[15]);
    d[14] = -Det3(m[0], m[1], m[2], m[4], m[5], m[6], m[12], m[13], m[14]);
    d[3] = -Det3(m[1], m[2], m[3], m[5], m[6], m[7], m[9], m[10], m[11]);
    d[7] = Det3(m[0], m[2], m[3], m[4], m[6], m[7], m[8], m[10], m[11]);
    d[11] = -Det3(m[0], m[1], m[3], m[4], m[5], m[7], m[8], m[9], m[11]);
    d[15] = Det3(m[0], m[1], m[2], m[4], m[5], m[6], m[8], m[9], m[10]);
    Div(d, det);
    return 1;
}
