// ppcdiff: vfill=3 vstk=0
// ppcdiff_c: vsret=3
// ppcdiff-run: --sane PPC_POKE=a2+0x98=0
// ppcdiff-run: --sane PPC_POKE=a2+0x98=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a2+0x98=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Solid { VS8(a) virtual Vec3f VelocityAt(Vec3f* p); };   // slot 8
// Velocity of the body (b) at the world point p: from its physics object (+0x98) when it has one, else its linear
// velocity (+0x64) plus (position - p) x (angular velocity +0x70 turned into world space by +0x40).
extern "C" void fn_8013C474(void* unused, char* b, Vec3f* p, Vec3f* out)
{
    Solid* h = F(GP(Solid), b, 0x98);
    if (h != 0) {
        *out = h->VelocityAt(p);
        return;
    }
    F32* m = (F32*)(b + 0x40);
    float wx = F(F32, b, 0x70), wy = F(F32, b, 0x74), wz = F(F32, b, 0x78);
    float Wx = wz * m[6] + (wx * m[0] + wy * m[3]);
    float Wy = wz * m[7] + (wx * m[1] + wy * m[4]);
    float Wz = wz * m[8] + (wx * m[2] + wy * m[5]);
    float dx = F(F32, b, 0x34) - p->x, dy = F(F32, b, 0x38) - p->y, dz = F(F32, b, 0x3c) - p->z;
    float cx = dy * Wz - Wy * dz;
    float cy = Wx * dz - dx * Wz;
    float cz = dx * Wy - Wx * dy;
    float ox = F(F32, b, 0x64) + cx, oy = F(F32, b, 0x68) + cy, oz = F(F32, b, 0x6c) + cz;
    out->z = oz;
    out->x = ox;
    out->y = oy;
}
