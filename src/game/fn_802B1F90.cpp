#include "port/types.h"
extern "C" { extern const F32 lbl_803845B4[]; extern const F32 lbl_803845B8[]; float fn_802B20FC(float a, float b, float c); }
extern "C" unsigned fn_802B1F90(F32* v) {
    float k = lbl_803845B4[0];
    unsigned a = (unsigned)(int)fn_802B20FC(v[0] * k, lbl_803845B8[0], k) & 0xff;
    unsigned b = (unsigned)(int)fn_802B20FC(v[1] * k, lbl_803845B8[0], k) & 0xff;
    unsigned c = (unsigned)(int)fn_802B20FC(v[2] * k, lbl_803845B8[0], k) & 0xff;
    unsigned d = (unsigned)(int)fn_802B20FC(v[3] * k, lbl_803845B8[0], k);
    return (d << 24) | (c << 16) | (b << 8) | a;
}
