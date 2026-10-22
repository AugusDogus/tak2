// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
// out = (local frame +0x608) * (object matrix +0x40), both 3x3 (row vectors).
extern "C" void fn_800F3F48(char* o, F32* out)
{
    F32* a = (F32*)(o + 0x608);
    F32* b = (F32*)(o + 0x40);
    float r[9];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r[i * 3 + j] = a[i * 3 + 2] * b[6 + j] + (a[i * 3 + 0] * b[j] + a[i * 3 + 1] * b[3 + j]);
    for (int k = 0; k < 9; k++) out[k] = r[k];
}
