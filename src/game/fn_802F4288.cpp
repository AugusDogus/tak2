#include "port/types.h"
extern "C" {
extern const F32 lbl_8038A428[];
extern const F32 lbl_8038A438[];
extern const F32 lbl_8038A43C[];
}
extern "C" float fn_802F4288(char* tbl, float x, float y)
{
    S32* P = (S32*)tbl;
    float xx = x + lbl_8038A428[0];
    float yy = y + lbl_8038A428[0];
    int i = (int)xx;
    float fx = xx - (float)i;
    int j = (int)yy;
    int ix = i & 255;
    int ix1 = (ix + 1) & 255;
    int jx = j & 255;
    int jx1 = (jx + 1) & 255;
    float fy = yy - (float)j;
    F32* g00 = (F32*)(tbl + 0x2020 + P[P[ix] + jx] * 8);
    F32* g10 = (F32*)(tbl + 0x2020 + P[P[ix1] + jx] * 8);
    F32* g01 = (F32*)(tbl + 0x2020 + P[P[ix] + jx1] * 8);
    F32* g11 = (F32*)(tbl + 0x2020 + P[P[ix1] + jx1] * 8);
    float one = lbl_8038A438[0];
    float fy1 = fy - one;
    float fx1 = fx - one;
    float n01 = fx * g01[0] + fy1 * g01[1];
    float n11 = fx1 * g11[0] + fy1 * g11[1];
    float n00 = fx * g00[0] + fy * g00[1];
    float n10 = fx1 * g10[0] + fy * g10[1];
    float sx = fx * fx * (lbl_8038A43C[0] - (fx + fx));
    float sy = fy * fy * (lbl_8038A43C[0] - (fy + fy));
    float top = sx * (n11 - n01) + n01;
    float bot = sx * (n10 - n00) + n00;
    return sy * (top - bot) + bot;
}
