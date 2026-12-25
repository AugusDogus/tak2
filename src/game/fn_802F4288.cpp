#include "port/types.h"
struct Vec2f { F32 x, y; };
struct Vec3f { F32 x, y, z; };
struct Perlin {
    S32 p[514];
    Vec3f g3[514];
    Vec2f g2[514];
    F32 g1[514];
};
static inline float At2(const Vec2f& q, float rx, float ry) { return rx * q.x + ry * q.y; }
// 2-D Perlin noise.
extern "C" float fn_802F4288(Perlin* n, float x, float y)
{
    int bx0, bx1, by0, by1, b00, b10, b01, b11;
    float rx0, rx1, ry0, ry1, sx, sy, a, b, u, v;
    int i, j;
    x += 4096.0f;
    bx0 = ((int)x) & 0xff;
    bx1 = (bx0 + 1) & 0xff;
    rx0 = x - (int)x;
    rx1 = rx0 - 1.0f;
    y += 4096.0f;
    by0 = ((int)y) & 0xff;
    by1 = (by0 + 1) & 0xff;
    ry0 = y - (int)y;
    ry1 = ry0 - 1.0f;
    i = n->p[bx0];
    j = n->p[bx1];
    b00 = n->p[i + by0];
    b10 = n->p[j + by0];
    b01 = n->p[i + by1];
    b11 = n->p[j + by1];
    sx = rx0 * rx0 * (3.0f - 2.0f * rx0);
    sy = ry0 * ry0 * (3.0f - 2.0f * ry0);
    u = At2(n->g2[b00], rx0, ry0);
    v = At2(n->g2[b10], rx1, ry0);
    a = u + sx * (v - u);
    u = At2(n->g2[b01], rx0, ry1);
    v = At2(n->g2[b11], rx1, ry1);
    b = u + sx * (v - u);
    return a + sy * (b - a);
}
