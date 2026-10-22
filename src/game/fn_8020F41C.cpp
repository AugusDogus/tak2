#include "port/types.h"
struct Q4 { F32 x, y, z, w; };
extern "C" float lbl_8037ED98[];
extern "C" void fn_8020F41C(Q4* a, Q4* b, Q4* out) {
    float A0 = a->x, A1 = a->y, A2 = a->z, A3 = a->w;
    float B0 = b->x, B1 = b->y, B2 = b->z, B3 = b->w;
    float P = (A0 + A2) * (B0 + B1);
    float Q = (A0 - A2) * (B0 - B1);
    float R = (A3 + A1) * (B3 - B2);
    float S = (A3 - A1) * (B3 + B2);
    float T = (A1 + A2) * (B0 - B3);
    float U = (A0 - A3) * (B1 - B2);
    float K = lbl_8037ED98[0];
    out->x = (A3 + A0) * (B3 + B0) - (P + Q + R + S) * K;
    out->w = (A2 - A1) * (B1 - B2) + (-P - Q + R + S) * K;
    out->y = (P - Q + R - S) * K - U;
    out->z = (P - Q - R + S) * K - T;
}
