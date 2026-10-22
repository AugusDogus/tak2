// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
}
// out = M * v, the matrix rows dotted against v (column-vector form).
static inline void MulCol(const F32* m, float x, float y, float z, float* o)
{
    o[0] = z * m[2] + (x * m[0] + y * m[1]);
    o[1] = z * m[5] + (x * m[3] + y * m[4]);
    o[2] = z * m[8] + (x * m[6] + y * m[7]);
}
// out = v * R (row-vector form).
static inline void MulRow(const F32* r, const float* v, F32* o)
{
    float x = v[2] * r[6] + (v[0] * r[0] + v[1] * r[3]);
    float z = v[2] * r[8] + (v[0] * r[2] + v[1] * r[5]);
    float y = v[2] * r[7] + (v[0] * r[1] + v[1] * r[4]);
    o[0] = x;
    o[2] = z;
    o[1] = y;
}
static inline float Gain(float k, float a, float t, float c)
{
    return k / fn_8018CF54(a * t * t + c);
}
// Set up the tether frame of the tongue grab: a basis (target direction v, perpendicular n and v x n) in p+0x168,
// the grab points in that basis (p+0x18c, +0x198, +0x1a4), a ratio (p+0x1c8) and the four spring gain terms
// (p+0x1b0, +0x1b8, +0x1bc, +0x1c4). The zero components are multiplied for real, as in the original.
extern "C" void fn_800EC6F0(char* p)
{
    const F32* M = &F(F32, p, 0x114);
    volatile float zero = 0.0f;
    float v[3];
    MulCol(M, F(F32, p, 0xe4), F(F32, p, 0xe8), F(F32, p, 0xec), v);
    float ny = -v[2], nz = v[1];
    float inv = 1.0f / fn_8018CF54(ny * ny + nz * nz);
    nz = nz * inv;
    float nx = zero * inv;
    ny = ny * inv;
    float cx = v[1] * nz - ny * v[2];
    float cz = v[0] * ny - nx * v[1];
    float cy = nx * v[2] - v[0] * nz;
    F32* R = &F(F32, p, 0x168);
    R[0] = cx; R[3] = cy; R[6] = cz;
    R[1] = v[0]; R[4] = v[1]; R[7] = v[2];
    R[2] = nx; R[5] = ny; R[8] = nz;
    char* o = F(GP(char), p, 0x48);
    float dz = F(F32, o, 0x6c) - F(F32, p, 0xd4), dy = F(F32, o, 0x68) - F(F32, p, 0xd0), dx = F(F32, o, 0x64) - F(F32, p, 0xcc);
    float d2[3];
    MulCol(&F(F32, o, 0x40), dx, dy, dz, d2);
    float ax = F(F32, o, 0x70), ay = F(F32, o, 0x74), az = F(F32, o, 0x78);
    float bx = F(F32, p, 0xf0), by = F(F32, p, 0xf4), bz = F(F32, p, 0xf8);
    float ccx = ay * bz - by * az;
    float ccz = ax * by - bx * ay;
    float ccy = bx * az - ax * bz;
    float r[3];
    MulCol(&F(F32, p, 0x58), d2[0] + ccx, d2[1] + ccy, d2[2] + ccz, r);
    MulRow(R, r, &F(F32, p, 0x18c));
    F(F32, p, 0x1c8) = F(F32, p, 0x194) / F(F32, p, 0x24);
    float ex = F(F32, p, 0x7c) - F(F32, p, 0xd8), ez = F(F32, p, 0x84) - F(F32, p, 0xe0), ey = F(F32, p, 0x80) - F(F32, p, 0xdc);
    float q[3];
    MulCol(M, ex, ey, ez, q);
    MulRow(R, q, &F(F32, p, 0x198));
    float y = F(F32, p, 0x13c) - F(F32, p, 0);
    float x0 = zero;
    float gx = x0 * R[0] + y * R[3];
    float gy = x0 * R[1] + y * R[4];
    float gz = x0 * R[2] + y * R[5];
    F(F32, p, 0x1a4) = gx;
    F(F32, p, 0x1ac) = gz;
    F(F32, p, 0x1a8) = gy;
    F(F32, p, 0x1b0) = Gain(F(F32, p, 0x14), F(F32, p, 0x10), F(F32, p, 0x174), F(F32, p, 0xc));
    F(F32, p, 0x1b8) = Gain(F(F32, p, 0x14), F(F32, p, 0x10), F(F32, p, 0x17c), F(F32, p, 0xc));
    F(F32, p, 0x1bc) = Gain(F(F32, p, 0x20), F(F32, p, 0x1c), F(F32, p, 0x174), F(F32, p, 0x18));
    F(F32, p, 0x1c4) = Gain(F(F32, p, 0x20), F(F32, p, 0x1c), F(F32, p, 0x17c), F(F32, p, 0x18));
}
