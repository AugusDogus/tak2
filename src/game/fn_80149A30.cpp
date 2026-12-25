// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0=0x92000000,a1+0xf4=0x13
// ppcdiff-run: --sane PPC_ARGS=f1=0.5 PPC_POKE=a1+0=0x92000000,a1+0xf4=5
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0=0x92000000,a1+0xf4=0x13
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0=0x92000000,a1+0xf4=0x13
#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
}
struct Player {
    char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; char p70[0x264]; F32 gravity; char p2d8[0x94];
    F32 yaw; char p370[4]; Vec3f anchor; char p380[0x28]; F32 baseSpeed;
};
struct Carry { GP(Player) pl; char p4[0xf0]; S32 state; };
static inline void SetRotY(Mtx33& r, float a)
{
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
// Carried-object motion step (dt): the owner's rotation (+0x40) is rebuilt from its yaw (+0x36c); in carry state
// 0x13 its vertical speed (+0x68) loses gravity (+0x2d4) per step towards the base speed (+0x3a8) and the position
// (+0x34) becomes the anchor (+0x374) plus velocity * dt.
extern "C" void fn_80149A30(Carry* c, float dt)
{
    SetRotY(c->pl->rot, c->pl->yaw);
    if (c->state == 0x13) {
        c->pl->vel.y = -c->pl->gravity * dt + c->pl->baseSpeed;
        c->pl->pos = c->pl->anchor + c->pl->vel * dt;
    }
}
