// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x918=0x3f800000,a1+0x840=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x918=0x42c80000,a1+0x840=0x40000000,a1+0x838=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x918=0x40400000,a1+0x840=0x40000000,a1+0x838=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x8dc=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x918=0x3f800000,a1+0x840=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x918=0x40400000,a1+0x840=0x40000000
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
    char p538[0x7e4 - 0x538]; S32 f7e4;
    char p7e8[0x838 - 0x7e8]; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[0xc]; F32 f850;
    char p854[0x870 - 0x854]; S32 f870;
    char p874[0xc]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x910 - 0x8f0]; F32 targetY;
    char p914[4]; F32 dist;
    char p91c[0xc]; S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    char p968[0x10]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    char pa24[0xa7c - 0xa24]; GP(void) group;
    char pa80[0x10]; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    int Anim() { return model->st->id; }
};
extern "C" {
extern float lbl_803D527C[];             // game time
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);            // set action
void fn_800B6A34(Npc*, int);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
int fn_80294BF0(void*);
}
extern "C" void fn_800BBA70(Npc* s)
{
    if (s->busy != 0) return;
    switch (s->phase) {
    case 0:
        s->startPos = s->pos;
        if (!(s->dist <= s->nearRange)) {
            if (!(s->dist <= s->range + 25.0f)) fn_800B65C8(s, 1);
            else fn_800B6808(s, 1);
        } else {
            fn_800B65C8(s, 7);
        }
        break;
    case 1:
        if (s->drop == 0) {
            fn_800B6A34(s, 0);
            fn_8023B8C8(s, 0x1200, 0, 0, 0);
            s->drop = 1;
            s->busy = 1;
            s->busyStart = lbl_803D527C[0];
        } else {
            fn_800B6808(s, 5);
        }
        break;
    case 5:
        if (s->effect != 0) {
            fn_80294BF0(s->effect);
            s->effect = 0;
        }
        if (!(s->dist > s->nearRange)) {
            fn_800B65C8(s, 7);
        } else {
            s->drop = 0;
            fn_800B65C8(s, 0x10);
        }
        break;
    }
}
