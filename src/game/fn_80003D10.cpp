#include "port/types.h"
struct Grid { S32 w, res; S32 pad[3]; GP(U8) d; };
// Bilinear sample of a byte grid (w = row stride, res = cells per unit, data at +0x14),
// result truncated to a byte.
extern "C" unsigned char fn_80003D10(Grid* g, float u, float v) {
    int w = g->w;
    float res = (float)g->res;
    float fx = u * res;
    float fy = v * res;
    int x0 = (int)fx;
    int x1 = x0 + 1;
    int y0 = (int)fy;
    int r0 = y0 * w;
    int r1 = (y0 + 1) * w;
    fx -= (float)x0;
    fy -= (float)y0;
    int d10, d00, d11, d01;
    d00 = g->d[x0 + r0];
    d10 = g->d[x1 + r0];
    d11 = g->d[x1 + r1];
    d01 = g->d[x0 + r1];
    float r = (float)d00 * ((1.0f - fx) * (1.0f - fy)) + (float)d10 * (fx * (1.0f - fy))
               + (float)d11 * (fx * fy) + (float)d01 * ((1.0f - fx) * fy);
    return (int)r;
}
