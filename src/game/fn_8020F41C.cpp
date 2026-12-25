#include "port/types.h"
struct Q4 { F32 x, y, z, w; };
// Quaternion product (the classic form with shared products).
extern "C" void fn_8020F41C(const Q4* a, const Q4* b, Q4* out) {
    float A = (a->w + a->x) * (b->w + b->x);
    float B = (a->z - a->y) * (b->y - b->z);
    float C = (a->x - a->w) * (b->y - b->z);
    float D = (a->y + a->z) * (b->x - b->w);
    float E = (a->x + a->z) * (b->x + b->y);
    float F = (a->x - a->z) * (b->x - b->y);
    float G = (a->w + a->y) * (b->w - b->z);
    float H = (a->w - a->y) * (b->w + b->z);
    out->x = A - (E + F + G + H) * 0.5f;
    out->y = (E - F + G - H) * 0.5f - C;
    out->z = (E - F - G + H) * 0.5f - D;
    out->w = B + (-E - F + G + H) * 0.5f;
}
