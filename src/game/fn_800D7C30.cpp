// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_ARGS=f1=-100.0
// ppcdiff-run: --sane PPC_ARGS=a2=0x92000000 PPC_POKE=0x92000000=0,0x92000004=0,0x92000008=0
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
float fn_8018CF54(float);                // sqrt
void fn_80205134(char*, float, float, float);   // set the collision extents
}
// Sets the hit box of the creature (s): half extents e (ignored when zero), kept in +0xa9c with the centre height
// h in +0xaa8 and passed to the body. Unless h is -100 the local centre (0, h, 0) goes to +0x288 and its world
// position (through the matrix +0x40 and the position +0x34) to +0x27c.
extern "C" void fn_800D7C30(char* s, Vec3f* e, float h)
{
    if (OLe(fn_8018CF54(e->x * e->x + e->y * e->y + e->z * e->z), 0.0f)) return;
    F(Vec3f, s, 0xa9c) = *e;
    F(F32, s, 0xaa8) = h;
    fn_80205134(s, e->x, e->y, e->z);
    if (h == -100.0f) return;
    F(F32, s, 0x288) = 0.0f;
    F(F32, s, 0x28c) = h;
    F(F32, s, 0x290) = 0.0f;
    F32* m = (F32*)(s + 0x40);
    float vx = F(F32, s, 0x288), vy = F(F32, s, 0x28c), vz = F(F32, s, 0x290);
    float rx = vz * m[6] + (vx * m[0] + vy * m[3]) + F(F32, s, 0x34);
    float ry = vz * m[7] + (vx * m[1] + vy * m[4]) + F(F32, s, 0x38);
    float rz = vz * m[8] + (vx * m[2] + vy * m[5]) + F(F32, s, 0x3c);
    F(F32, s, 0x27c) = rx;
    F(F32, s, 0x284) = rz;
    F(F32, s, 0x280) = ry;
}
