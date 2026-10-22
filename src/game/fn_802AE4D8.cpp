#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80384354[];
extern const F32 lbl_80384358[];
void fn_8000FBA0(F32* dst, F32* src);
}
extern "C" void fn_802AE4D8(char* o, F32* out)
{
    float zero = lbl_80384354[0];
    float one = lbl_80384358[0];
    float D[16];
    const F32* A = F(const F32*, o, 0xd8);
    const F32* R = (const F32*)(o + 0x40);
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) {
            float t = A[r * 4 + 1] * R[4 + c];
            t = A[r * 4] * R[c] + t;
            D[r * 4 + c] = A[r * 4 + 2] * R[8 + c] + t;
        }
    D[3] = zero; D[7] = zero; D[11] = zero;
    for (int c = 0; c < 3; c++) {
        float t = A[13] * R[4 + c];
        t = A[12] * R[c] + t;
        t = A[14] * R[8 + c] + t;
        D[12 + c] = t + R[12 + c];
    }
    D[15] = one;
    fn_8000FBA0(out, D);
    if (F(int, o, 0xc0)) {
        const F32* P = F(const F32*, F(char*, o, 0xc0), 0xd8);
        float E[16];
        for (int r = 0; r < 3; r++) {
            for (int c = 0; c < 3; c++) {
                float t = out[r * 4 + 1] * P[c * 4 + 1];
                t = out[r * 4] * P[c * 4] + t;
                E[r * 4 + c] = out[r * 4 + 2] * P[c * 4 + 2] + t;
            }
            E[r * 4 + 3] = zero;
        }
        float dx = out[12] - P[12];
        float dy = out[13] - P[13];
        float dz = out[14] - P[14];
        for (int c = 0; c < 3; c++) {
            float t = dy * P[c * 4 + 1];
            t = dx * P[c * 4] + t;
            E[12 + c] = dz * P[c * 4 + 2] + t;
        }
        E[15] = one;
        for (int i = 0; i < 16; i++)
            out[i] = E[i];
    }
}
