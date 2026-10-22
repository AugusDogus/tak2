// ppcdiff: vfill=3 vstk=0
// ppcdiff_c: vsret=3
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0xbc=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Surface { VS6(a) virtual Vec3f Velocity(); };
// Take a contact record (c: point +0, normal +0xc, depth +0x24, flags byte +0x28) into a wheel (w): the normal
// goes through the wheel's matrix +0x58 into +0xb0; the point goes through the transpose of +0x168, then through
// +0x114 plus the offset +0xd8 into +0x7c; the surface object's (+0xbc) velocity, if any, is kept in +0x88; depth
// and flags are copied to +0x94 and +0x44.
extern "C" void fn_800ED52C(char* w, char* c)
{
    float nx = F(F32, c, 0xc), ny = F(F32, c, 0x10), nz = F(F32, c, 0x14);
    F32* m = (F32*)(w + 0x58);
    float ax = nz * m[6] + (nx * m[0] + ny * m[3]);
    float az = nz * m[8] + (nx * m[2] + ny * m[5]);
    float ay = nz * m[7] + (nx * m[1] + ny * m[4]);
    F(F32, w, 0xb0) = ax;
    F(F32, w, 0xb8) = az;
    F(F32, w, 0xb4) = ay;
    float x = F(F32, c, 0), y = F(F32, c, 4), z = F(F32, c, 8);
    m = (F32*)(w + 0x168);
    float t0 = z * m[2] + (x * m[0] + y * m[1]);
    float t1 = z * m[5] + (x * m[3] + y * m[4]);
    float t2 = z * m[8] + (x * m[6] + y * m[7]);
    m = (F32*)(w + 0x114);
    float ux = t2 * m[6] + (t0 * m[0] + t1 * m[3]);
    float uz = t2 * m[8] + (t0 * m[2] + t1 * m[5]);
    float uy = t2 * m[7] + (t0 * m[1] + t1 * m[4]);
    ux = ux + F(F32, w, 0xd8);
    uz = uz + F(F32, w, 0xe0);
    uy = uy + F(F32, w, 0xdc);
    F(F32, w, 0x7c) = ux;
    F(F32, w, 0x80) = uy;
    F(F32, w, 0x84) = uz;
    Surface* o = F(GP(Surface), w, 0xbc);
    if (o != 0) {
        Vec3f v = o->Velocity();
        F(F32, w, 0x88) = v.x;
        F(F32, w, 0x90) = v.z;
        F(F32, w, 0x8c) = v.y;
    }
    F(F32, w, 0x94) = F(F32, c, 0x24);
    F(U8, w, 0x44) = F(U8, c, 0x28);
}
