#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// 3x3 product with the original's term order (middle term first, then first, then last).
static inline void Mul3(F32* c, const F32* a, const F32* b)
{
    for (int r = 0; r < 3; r++)
        for (int k = 0; k < 3; k++) {
            float t = a[r * 3 + 1] * b[3 + k];
            t = a[r * 3] * b[k] + t;
            c[r * 3 + k] = a[r * 3 + 2] * b[6 + k] + t;
        }
}
extern "C" void fn_802F5168(char* o, F32* p)
{
    const F32* S = (const F32*)(o + 0x2c);
    float T[9] = { S[0], S[3], S[6], S[1], S[4], S[7], S[2], S[5], S[8] };
    const F32* B = (const F32*)(F(char*, o, 4) + 0x18);
    float C[9];
    float D[9];
    float E[9];
    Mul3(C, T, B);
    for (int i = 0; i < 9; i++)
        D[i] = C[i];
    Mul3(C, D, S);
    for (int i = 0; i < 9; i++)
        E[i] = C[i];
    float vx = p[0], vy = p[1], vz = p[2];
    float wx = vy * E[3];
    wx = vx * E[0] + wx;
    wx = vz * E[6] + wx;
    float wy = vy * E[4];
    wy = vx * E[1] + wy;
    wy = vz * E[7] + wy;
    float wz = vy * E[5];
    wz = vx * E[2] + wz;
    wz = vz * E[8] + wz;
    float nx = F(float, o, 0x5c) + wx;
    float ny = F(float, o, 0x60) + wy;
    float nz = F(float, o, 0x64) + wz;
    F(float, o, 0x5c) = nx;
    F(float, o, 0x64) = nz;
    F(float, o, 0x60) = ny;
    F(int, o, 0xb0) = 0;
}
