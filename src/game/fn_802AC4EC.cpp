#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_803842B8[], lbl_803842BC[];
}
// out a2=9
extern "C" void fn_802AC4EC(char* o, F32* out)
{
    char* P = F(char*, o, 0xc0);
    if (!P) {
        float one = lbl_803842B8[0];
        float zero = lbl_803842BC[0];
        out[0] = one;
        out[8] = one;
        out[7] = zero;
        out[1] = zero;
        out[2] = zero;
        out[3] = zero;
        out[4] = one;
        out[5] = zero;
        out[6] = zero;
        return;
    }
    char* X = F(char*, o, 0xd8);
    float L[9];
    F32* xm = (F32*)(X + 0x40);
    L[0] = xm[0]; L[1] = xm[1]; L[2] = xm[2];
    L[3] = xm[4]; L[4] = xm[5]; L[5] = xm[6];
    L[6] = xm[8]; L[7] = xm[9]; L[8] = xm[10];
    F32* pm = (F32*)(F(char*, P, 0xd8) + 0x40);
    float R[9];
    R[0] = pm[0]; R[1] = pm[1]; R[2] = pm[2];
    R[3] = pm[4]; R[4] = pm[5]; R[5] = pm[6];
    R[6] = pm[8]; R[7] = pm[9]; R[8] = pm[10];
    float c[9];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            c[i * 3 + j] = R[i] * L[j] + R[3 + i] * L[3 + j] + R[6 + i] * L[6 + j];
    for (int i = 0; i < 9; i++)
        out[i] = c[i];
}
