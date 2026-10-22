#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const float lbl_8037CA80[], lbl_8037CA84[];
float fn_8018D424(float);
float fn_8018D25C(float);
void fn_8000FBA0(void*, void*);  // out a1=16
void fn_802AEC24(void*, void*);
}
extern "C" void fn_801E1964(char* o, float ang)
{
    if (!F(int, o, 0))
        return;
    float R[16];
    float s = fn_8018D424(ang);
    float c = fn_8018D25C(ang);
    float z = lbl_8037CA80[0];
    float one = lbl_8037CA84[0];
    R[0] = c;
    R[4] = -s;
    R[5] = c;
    R[2] = z; R[3] = z; R[6] = z; R[7] = z; R[8] = z; R[9] = z; R[11] = z; R[12] = z; R[13] = z; R[14] = z;
    R[10] = one;
    R[15] = one;
    R[1] = s;
    F32* M = (F32*)(o + 4);
    float C[16];
    C[0] = c * M[0] + s * M[4];
    C[1] = c * M[1] + s * M[5];
    C[2] = c * M[2] + s * M[6];
    C[3] = z;
    C[4] = R[4] * M[0] + R[5] * M[4] + R[6] * M[8];
    C[5] = R[4] * M[1] + R[5] * M[5] + R[6] * M[9];
    C[6] = R[4] * M[2] + R[5] * M[6] + R[6] * M[10];
    C[7] = z;
    C[8] = R[8] * M[0] + R[9] * M[4] + R[10] * M[8];
    C[9] = R[8] * M[1] + R[9] * M[5] + R[10] * M[9];
    C[10] = R[8] * M[2] + R[9] * M[6] + R[10] * M[10];
    C[11] = z;
    C[12] = R[12] * M[0] + R[13] * M[4] + R[14] * M[8] + M[12];
    C[13] = R[12] * M[1] + R[13] * M[5] + R[14] * M[9] + M[13];
    C[14] = R[12] * M[2] + R[13] * M[6] + R[14] * M[10] + M[14];
    C[15] = one;
    float D[16];
    fn_8000FBA0(D, C);
    float E[16];
    for (int i = 0; i < 16; i++)
        E[i] = D[i];
    fn_802AEC24(F(void*, o, 0), E);
}
