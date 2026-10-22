#include "port/types.h"
extern "C" { extern const F32 lbl_8038A410[]; extern const F32 lbl_8038A420[]; extern const F32 lbl_8038A424[]; }
extern "C" float fn_802F41D8(char* t, float x) {
    float xf = x + lbl_8038A410[0];
    int n = (int)xf;
    float fr = xf - (float)n;
    unsigned i = n & 0xff;
    int a = *(S32*)(t + i * 4);
    int b = *(S32*)(t + ((i + 1) & 0xff) * 4);
    F32* tab = (F32*)(t + 0x3030);
    float ta = tab[a];
    float tb = tab[b];
    float p = fr * ta;
    float q = (fr - lbl_8038A420[0]) * tb - p;
    float s = lbl_8038A424[0] - (fr + fr);
    return fr * fr * s * q + p;
}
