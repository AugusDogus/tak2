#include "port/types.h"
#include "math/vec.h"
struct Mtx44 {
    F32 m[16];
    void SetRot(const Mtx33& r) {
        m[0] = r.m[0]; m[1] = r.m[1]; m[2] = r.m[2]; m[3] = 0.0f;
        m[4] = r.m[3]; m[5] = r.m[4]; m[6] = r.m[5]; m[7] = 0.0f;
        m[8] = r.m[6]; m[9] = r.m[7]; m[10] = r.m[8]; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct Actor { char pad0[0x34]; Vec3f pos; Mtx33 rot; Vec3f scale; };
struct Attach {
    char pad0[0x4c]; F32 time; char pad50[8]; F32 m58;
    Vec3f pos, scale;     // +0x5c, +0x68
    Mtx44 mtx;            // +0x74
    char padb4[4]; F32 mb8; char padbc[0x11c - 0xbc];
    GP(Actor) actor;      // +0x11c
};
extern "C" void fn_800DB0E0(Attach* p)
{
    p->pos = p->actor->pos;
    p->mtx.SetRot(p->actor->rot);
    p->scale = p->actor->scale;
    p->time = 0.0f;
    p->m58 = p->mb8;
}
