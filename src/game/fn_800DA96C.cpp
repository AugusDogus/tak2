#include "port/types.h"
#include "math/vec.h"
struct Mtx44 {
    F32 m[16];
    void Identity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct V3 : public Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Sky {
    char pad0[0x48]; F32 m48; char pad4c[8]; S32 m54; char pad58[0xb4 - 0x58];
    F32 mb4, mb8; S32 mbc, mc0;
    Mtx44 mtx;      // +0xc4
    V3 a, b;        // +0x104, +0x110
};
extern "C" void fn_800DA96C(Sky* p)
{
    p->mtx.Identity();
    p->mbc = 1;
    p->mc0 = 0;
    p->mb8 = 1.0f;
    p->mb4 = 1.0f;
    p->m48 = 0.0f;
    p->a.Zero();
    p->b.Zero();
    p->m54 = 0;
}
