// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x3f800000,a1+0x850=0x40000000 PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x42c80000,a1+0x850=0x40000000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x3f800000,a1+0x850=0x40000000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1 PPC_RET=fn_800D5BC8=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2
#include "port/types.h"
#include "math/vec.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0xf0]; GP(AnimState) st; };
struct Npc {
    char p0[0x28]; S32 f28;
    char p2c[8]; Vec3f pos;
    char p40[0x24]; Vec3f vel;
    char p70[0x10]; GP(AnimCtl) model;
    char p84[0x2a4 - 0x84]; F32 yaw;
    char p2a8[0x374 - 0x2a8]; S32 f374; S32 f378;
    char p37c[0x534 - 0x37c]; F32 f534;
    char p538[0x77c - 0x538]; S32 damage; char p780[0x7e4 - 0x780]; S32 f7e4;
    char p7e8[0x838 - 0x7e8]; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[0xc]; F32 reach;
    char p854[0x868 - 0x854]; S32 f868; S32 f86c; S32 f870;
    char p874[0xc]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x908 - 0x8f0]; GP(Npc) target; Vec3f targetPos; F32 dist;
    char p91c[0xc]; S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    F32 timeout; char p96c[0xc]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    S32 fa24; S32 fa28; F32 fa2c; F32 fa30; F32 fa34;
    char pa38[0xa7c - 0xa38]; GP(void) group;
    char pa80[0x10]; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    int Anim() { return model->st->id; }
};
extern "C" {
extern F32 lbl_803D527C[];             // game time
void fn_800B5820(Npc*, Vec3f*);
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
int fn_800D5BC8(Npc*, float);
void fn_801E8AE8(Npc*, float);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
}
extern "C" void fn_800BCF88(Npc* s)
{
    if (s->busy != 0) return;
    PORT_TEMP0(Vec3f, p);
    p = s->targetPos;
    fn_800B5820(s, &p);
    switch (s->phase) {
    case 0:
        s->fa30 = s->aimYaw;
        s->fa28 = 1;
        s->fa34 = __builtin_fabsf(s->turn) * 0.125f;
        fn_8023B8C8(s, 0x400, 0, 0, 0);
        fn_800B6808(s, 1);
        s->busy = 1;
        s->busyStart = lbl_803D527C[0];
        break;
    case 1:
        s->fa30 = s->aimYaw;
        s->fa34 = __builtin_fabsf(s->turn) * 0.125f;
        s->fa28 = 1;
        s->fa24 = 1;
        s->fa2c = 3.0f;
        if (fn_800D5BC8(s, 1.0f) == 0) {
            fn_8023B8C8(s, 0x500, 0, 0, 0);
        } else {
            fn_8023B8C8(s, 0x100, 0, 0, 0);
            fn_801E8AE8(s, 0.0f);
            s->fa20 = 0;
        }
        if (!(s->dist > s->reach)) {
            s->damage = 0x16;
            fn_8023B8C8(s, 0x700, 0, 0, 0);
            fn_800B6808(s, 5);
            s->busy = 1;
            s->busyStart = lbl_803D527C[0];
        }
        break;
    case 5:
        fn_800B65C8(s, 3);
        break;
    }
}
