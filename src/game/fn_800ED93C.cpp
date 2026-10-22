// ppcdiff-plain: off without a contact both versions pass an unwritten stack vector (flag 0); the runs zero the stack
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0xc4=1,a1+0x44=0x01000000
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0xc4=1,a1+0x44=0x01000000 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0xc4=1,a1+0x44=0
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0xc4=0,a1+0x44=0x01000000
// ppcdiff-run: --sane PPC_ZEROSTACK=1 PPC_POKE=a1+0x22c=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
void fn_802F5A18(char*, char*, Vec3f*, int);    // in a2=3 a3=3   skid trail update
}
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Update a wheel's skid trail (+0x22c) at the contact point +0xd8: with ground contact (+0xc4, flag 1 of byte
// +0x44) the trail gets the contact's slip velocity: the body's (+0x48) angular velocity (+0x70) crossed with the
// wheel arm (+0xf0), taken through the body matrix (+0x40), plus the body velocity (+0x64), minus its part along
// the contact normal (+0xe4); without contact the trail is just fed the point.
extern "C" void fn_800ED93C(char* w)
{
    char* tr = F(GP(char), w, 0x22c);
    if (tr == 0) return;
    PORT_TEMP0(Vec3f, v);                // left unwritten on the no-contact path, as in the original (flag 0)
    if (F(S32, w, 0xc4) != 0 && (F(U8, w, 0x44) & 1)) {
        char* body = F(GP(char), w, 0x48);
        float ax = F(F32, w, 0xf0), ay = F(F32, w, 0xf4), az = F(F32, w, 0xf8);
        float bx = F(F32, body, 0x70), by = F(F32, body, 0x74), bz = F(F32, body, 0x78);
        float cx = by * az - ay * bz;
        float cz = bx * ay - ax * by;
        float cy = ax * bz - bx * az;
        F32* m = (F32*)(body + 0x40);
        float tx = cz * m[6] + (cx * m[0] + cy * m[3]);
        float ty = cz * m[7] + (cx * m[1] + cy * m[4]);
        float tz = cz * m[8] + (cx * m[2] + cy * m[5]);
        float vx = F(F32, body, 0x64) + tx, vz = F(F32, body, 0x6c) + tz, vy = F(F32, body, 0x68) + ty;
        float nx = F(F32, w, 0xe4), ny = F(F32, w, 0xe8), nz = F(F32, w, 0xec);
        float d = Mulf(nx, vx) + Mulf(ny, vy) + Mulf(nz, vz);
        v.x = vx - nx * d;
        v.y = vy - ny * d;
        v.z = vz - nz * d;
        fn_802F5A18(tr, w + 0xd8, &v, 1);
    } else {
        fn_802F5A18(F(GP(char), w, 0x22c), w + 0xd8, &v, 0);
    }
}
