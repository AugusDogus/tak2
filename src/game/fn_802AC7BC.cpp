#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_803842C0[], lbl_803842C4[];
void fn_8020E6CC(void*, void*);
void fn_802AC4EC(void*, F32*);  // out a2=9
void fn_8000FBA0(void*, void*);  // out a1=16
}
extern "C" void fn_802AC7BC(char* o, F32* M)
{
    fn_8020E6CC(F(char*, o, 0xd8) + 0x40, o + 0x80);
    float R[9];
    fn_802AC4EC(o, R);
    float C[9];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            C[i * 3 + j] = M[i * 3] * R[j] + M[i * 3 + 1] * R[3 + j] + M[i * 3 + 2] * R[6 + j];
    float C2[9];
    for (int i = 0; i < 9; i++)
        C2[i] = C[i];
    float z = lbl_803842C0[0];
    float one = lbl_803842C4[0];
    float Q[16];
    Q[0] = C2[0]; Q[1] = C2[1]; Q[2] = C2[2]; Q[3] = z;
    Q[4] = C2[3]; Q[5] = C2[4]; Q[6] = C2[5]; Q[7] = z;
    Q[8] = C2[6]; Q[9] = C2[7]; Q[10] = C2[8]; Q[11] = z;
    Q[12] = z; Q[13] = z; Q[14] = z; Q[15] = one;
    F32* N = (F32*)(o + 0x80);
    float P[16];
    for (int i = 0; i < 3; i++) {
        P[i * 4 + 0] = Q[i * 4] * N[0] + Q[i * 4 + 1] * N[4] + Q[i * 4 + 2] * N[8];
        P[i * 4 + 1] = Q[i * 4] * N[1] + Q[i * 4 + 1] * N[5] + Q[i * 4 + 2] * N[9];
        P[i * 4 + 2] = Q[i * 4] * N[2] + Q[i * 4 + 1] * N[6] + Q[i * 4 + 2] * N[10];
        P[i * 4 + 3] = z;
    }
    P[12] = N[12];
    P[13] = N[13];
    P[14] = N[14];
    P[15] = one;
    fn_8000FBA0(N, P);
}
