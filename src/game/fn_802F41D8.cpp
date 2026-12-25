#include "port/types.h"
struct Perlin {
    S32 p[514];
    F32 g3[514][3];
    F32 g2[514][2];
    F32 g1[514];
};
extern "C" float fn_802F41D8(Perlin* n, float x) {
    int bx0, bx1;
    float rx0, rx1, sx, t, u, v;
    t = x + 4096.0f;
    bx0 = ((int)t) & 0xff;
    bx1 = (bx0 + 1) & 0xff;
    rx0 = t - (int)t;
    rx1 = rx0 - 1.0f;
    sx = rx0 * rx0 * (3.0f - 2.0f * rx0);
    u = rx0 * n->g1[n->p[bx0]];
    v = rx1 * n->g1[n->p[bx1]];
    return u + sx * (v - u);
}
