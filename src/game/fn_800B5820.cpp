// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x40000000,0x92100008=0x40400000,0x92000034=0x40000000,0x9200003c=0x40400000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x40800000,0x92100008=0x40400000,0x92000034=0x40000000,0x9200003c=0x40400000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x3f800000,0x92100008=0x40400000,0x92000034=0x40000000,0x9200003c=0x40400000,0x920002a4=0x40a00000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x3f800000,0x92100008=0x40000000,0x92000034=0x40000000,0x9200003c=0x40400000,0x920002a4=0xc0a00000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x3f800000,0x92100008=0x40000000,0x92000034=0x40000000,0x9200003c=0x40400000,0x920002a4=0x459c4000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92100000=0x3f800000,0x92100008=0x40000000,0x92000034=0x40000000,0x9200003c=0x40400000,0x920002a4=0xc59c4000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 pi
float fn_8018C24C(float, float);         // atan2f
}
// Aims the creature (s) at point p: the point is kept in +0x978, the heading towards it in +0x984, the turn
// still needed from the current heading (+0x2a4; 0 if out of +-1000, wrapped to -pi..pi) in +0x988 and the
// squared distance in +0x98c.
extern "C" void fn_800B5820(char* s, Vec3f* p)
{
    F(Vec3f, s, 0x978) = *p;
    float dx = F(F32, s, 0x978) - F(F32, s, 0x34);
    float dz = F(F32, s, 0x980) - F(F32, s, 0x3c);
    float yaw;
    if (dz == 0.0f) {
        if (dx == 0.0f) yaw = 0.0f;
        else if (!OLe(dx, 0.0f)) yaw = lbl_80406F68 * 0.5f;
        else yaw = -lbl_80406F68 * 0.5f;
    } else {
        yaw = fn_8018C24C(dx, dz);
    }
    F(F32, s, 0x984) = yaw;
    float e = yaw - F(F32, s, 0x2a4);
    if (OGt(e, 1000.0f) || !OGe(e, -1000.0f)) e = 0.0f;
    float pi = lbl_80406F68;
    if (!OGe(e, -pi)) {
        do e += lbl_80406F6C; while (OLt(e, -pi));
    }
    if (!OLe(e, pi)) {
        do e -= lbl_80406F6C; while (OGt(e, pi));
    }
    F(F32, s, 0x988) = e;
    float ex = p->x - F(F32, s, 0x34), ey = p->y - F(F32, s, 0x38), ez = p->z - F(F32, s, 0x3c);
    F(F32, s, 0x98c) = ex * ex + ey * ey + ez * ez;
}
