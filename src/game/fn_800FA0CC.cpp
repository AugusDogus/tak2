// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_FEWVALS=5
// ppcdiff-run: --sane PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
static inline float Dot(float ax, float ay, float az, float bx, float by, float bz)
{
    return Mulf(ax, bx) + Mulf(ay, by) + Mulf(az, bz);
}
// Edge test of the sphere/triangle query: with the triangle normal n and the edge a->b, returns 0 when the sphere
// centre (s+0x220) lies on the inner side of the edge (dot with edge x n >= 0 fails); otherwise writes the point of
// the edge segment closest to the centre (a, b, or the projection in between) to out and returns 1.
extern "C" int fn_800FA0CC(char* s, Vec3f* n, Vec3f* a, Vec3f* b, Vec3f* out)
{
    float ax = a->x, ay = a->y, az = a->z;
    float bx = b->x, by = b->y, bz = b->z;
    float ex = bx - ax, ey = by - ay, ez = bz - az;
    float cx = ey * n->z - n->y * ez;
    float cy = n->x * ez - ex * n->z;
    float cz = ex * n->y - n->x * ey;
    float px = F(F32, s, 0x220), py = F(F32, s, 0x224), pz = F(F32, s, 0x228);
    float dx = px - ax, dy = py - ay, dz = pz - az;
    if (!OGe(Dot(dx, dy, dz, cx, cy, cz), 0.0f)) return 0;
    float u = Dot(dx, dy, dz, ex, ey, ez);
    if (!OGt(u, 0.0f)) {
        U32 w2 = F(U32, a, 8), w0 = F(U32, a, 0), w1 = F(U32, a, 4);
        F(U32, out, 8) = w2; F(U32, out, 0) = w0; F(U32, out, 4) = w1;
        return 1;
    }
    float v = Dot(bx - px, by - py, bz - pz, ex, ey, ez);
    if (!OGt(v, 0.0f)) {
        U32 w2 = F(U32, b, 8), w0 = F(U32, b, 0), w1 = F(U32, b, 4);
        F(U32, out, 8) = w2; F(U32, out, 0) = w0; F(U32, out, 4) = w1;
        return 1;
    }
    float k = u / (u + v);
    float ox = ax + Mulf(ex, k), oy = ay + Mulf(ey, k), oz = az + Mulf(ez, k);
    out->z = oz; out->x = ox; out->y = oy;
    return 1;
}
