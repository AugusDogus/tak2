// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x10=0x3f800000,a1+0x14=0,a1+0x18=0,a2+0=0x3f800000,a2+4=0,a2+8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x10=0x3f800000,a1+0x14=0,a1+0x18=0,a2+0=0xbf800000,a2+4=0,a2+8=0,a1+0x3c=0,a1+0x40=0,a1+0x44=0,a1+0x20=0x42c80000
// ppcdiff-run: --sane PPC_POKE=a1+0x10=0x3f800000,a1+0x14=0,a1+0x18=0,a2+0=0xbf800000,a2+4=0,a2+8=0,a1+0x3c=0,a1+0x40=0,a1+0x44=0,a1+0x20=0x3f800000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Report a contact point p to the sphere query (s; centre +0x3c, nearest point so far +0x10): a point other than
// the nearest one that lies on the far side of the centre (dot of the two offsets <= 0) sets +0x1c and, when it is
// closer to the mirrored position than the best so far (+0x20, squared), is kept: its squared distance in +0x20
// and its offset from the nearest point in +0x24.
extern "C" void fn_80108ED0(char* s, Vec3f* p)
{
    if (p->x == F(F32, s, 0x10) && p->y == F(F32, s, 0x14) && p->z == F(F32, s, 0x18)) return;
    float cx = F(F32, s, 0x3c), cy = F(F32, s, 0x40), cz = F(F32, s, 0x44);
    float qx = F(F32, s, 0x10), qy = F(F32, s, 0x14), qz = F(F32, s, 0x18);
    float ax = qx - cx, ay = qy - cy, az = qz - cz;
    float bx = p->x - cx, by = p->y - cy, bz = p->z - cz;
    if (OGt(Mulf(ax, bx) + Mulf(ay, by) + Mulf(az, bz), 0.0f)) return;
    float ex = ax - bx, ey = ay - by, ez = az - bz;
    float d2 = Mulf(ex, ex) + Mulf(ey, ey) + Mulf(ez, ez);
    F(S32, s, 0x1c) = 1;
    if (OGe(d2, F(F32, s, 0x20))) return;
    F(F32, s, 0x20) = d2;
    float ox = p->x - qx, oz = p->z - qz, oy = p->y - qy;
    F(F32, s, 0x24) = ox;
    F(F32, s, 0x2c) = oz;
    F(F32, s, 0x28) = oy;
}
