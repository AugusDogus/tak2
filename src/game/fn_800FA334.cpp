// ppcdiff-run: PPC_ARGS=a3=0
// ppcdiff-run: PPC_ARGS=a3=1
// ppcdiff-run: PPC_ARGS=a3=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a3=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a3=0 PPC_POKE=a1+0x254=0x7f000000
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x250=0x7f000000,a1+0x220=0,a1+0x224=0,a1+0x228=0,a1+0x238=0x3f800000,a1+0x23c=0,a1+0x240=0,a2+0=0xbf800000,a2+4=0x3f000000,a2+8=0
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x250=0,a1+0x220=0,a1+0x224=0,a1+0x228=0,a1+0x238=0x3f800000,a1+0x23c=0,a1+0x240=0,a2+0=0xbf800000,a2+4=0x3f000000,a2+8=0
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x238=0x3f800000,a1+0x23c=0x40000000,a1+0x240=0x40400000,a2+0=0x3f800000,a2+4=0x40000000,a2+8=0x40400000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Candidate point for a follower's obstacle bookkeeping (s; origin s+0x220). First pass (second == 0): keeps the
// point nearest to the origin (offset s+0x22c, squared distance s+0x254, point s+0x238). Second pass: among points
// lying behind the origin as seen from that nearest point (dot <= 0) keeps the one closest to the mirrored position
// (squared distance s+0x250, offset from the nearest point s+0x244) and marks s+0x258 = 9.
extern "C" void fn_800FA334(char* s, Vec3f* p, int second)
{
    if (second != 0) {
        float cx = F(F32, s, 0x238);
        if (p->x == cx && p->y == F(F32, s, 0x23c) && p->z == F(F32, s, 0x240))
            return;
        float ax = F(F32, s, 0x220), ay = F(F32, s, 0x224), az = F(F32, s, 0x228);
        float ux = cx - ax, uy = F(F32, s, 0x23c) - ay, uz = F(F32, s, 0x240) - az;
        float wx = p->x - ax, wy = p->y - F(F32, s, 0x224), wz = p->z - F(F32, s, 0x228);
        if (OGt(Mulf(ux, wx) + Mulf(uy, wy) + Mulf(uz, wz), 0.0f))
            return;
        float ex = ux - wx, ez = uz - wz, ey = uy - wy;
        float ee = Mulf(ex, ex) + Mulf(ey, ey) + Mulf(ez, ez);
        F(S32, s, 0x258) = 9;
        if (!OGe(ee, F(F32, s, 0x250))) {
            F(F32, s, 0x250) = ee;
            float ox = p->x - cx, oz = p->z - F(F32, s, 0x240), oy = p->y - F(F32, s, 0x23c);
            F(F32, s, 0x244) = ox;
            F(F32, s, 0x24c) = oz;
            F(F32, s, 0x248) = oy;
        }
    } else {
        float dy = F(F32, s, 0x224) - p->y, dz = F(F32, s, 0x228) - p->z, dx = F(F32, s, 0x220) - p->x;
        float dd = Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz);
        if (!OGe(dd, F(F32, s, 0x254))) {
            F(F32, s, 0x22c) = dx;
            F(F32, s, 0x234) = dz;
            F(F32, s, 0x230) = dy;
            F(F32, s, 0x254) = dd;
            F(U32, s, 0x238) = F(U32, p, 0);
            F(U32, s, 0x240) = F(U32, p, 8);
            F(U32, s, 0x23c) = F(U32, p, 4);
        }
    }
}
