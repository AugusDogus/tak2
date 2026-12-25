#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92105bf8=0x92200000,0x92000934=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92105bf8=0x92200000,0x92000934=4,0x922001b8=0xc
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92105bf8=0x92200000,0x92000934=4,0x922001b8=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92105bf8=0x92200000,0x92000934=1,0x92000918=0x3f800000,0x92000850=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92105bf8=0x92200000,0x92000934=1,0x92000918=0x40400000,0x92000850=0x40000000,0x92000840=0x41200000 PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92105bf8=0x92200000,0x92000934=1,0x92000918=0x40400000,0x92000850=0x40000000,0x92000840=0x41200000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92105bf8=0x92200000,0x92000934=1,0x92000918=0x42c80000,0x92000850=0x40000000,0x92000840=0x41200000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92105bf8=0x92200000,0x92000934=1 PPC_RET=fn_800D5BC8=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92105bf8=0x92200000,0x92000934=5
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92105bf8=0x92200000,0x92000934=3
#include "math/vec.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0xf0]; GP(AnimState) st; };
struct Mount { char p0[0x1b8]; S32 f1b8; };
struct Npc {
    char p0[0x28]; S32 f28;
    char p2c[8]; Vec3f pos;
    Mtx33 rot; Vec3f vel;
    char p70[0x10]; GP(AnimCtl) model;
    char p84[0x210 - 0x84]; S32 f210; char p214[0x24c - 0x214]; S32 f24c; S32 f250; char p254[0x2a4 - 0x254]; F32 yaw;
    char p2a8[0x32c - 0x2a8]; S32 f32c; char p330[0x374 - 0x330]; S32 f374; S32 f378;
    char p37c[0x534 - 0x37c]; F32 f534;
    char p538[0x77c - 0x538]; S32 damage; char p780[0x7e4 - 0x780]; S32 f7e4;
    char p7e8[0x824 - 0x7e8]; S32 stance; char p828[0x10]; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[4]; F32 f848; char p84c[4]; F32 reach;
    char p854[0x868 - 0x854]; S32 f868; S32 f86c; S32 f870;
    char p874[0xc]; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x908 - 0x8f0]; GP(Npc) target; Vec3f targetPos; F32 dist;
    F32 targetYaw; F32 turn2; char p924[4]; S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    F32 timeout; char p96c[0xc]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    S32 fa24; S32 fa28; F32 fa2c; F32 fa30; F32 fa34;
    char pa38[0xa7c - 0xa38]; GP(void) group;
    char pa80[4]; Vec3f home; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    char pac4[0x5bf8 - 0xac4]; GP(Mount) mount; char p5bfc[0x6364 - 0x5bfc]; S32 f6364;
};
extern "C" {
extern F32 lbl_803D527C[];             // game time
int fn_800939CC(Npc*, int);
void fn_800B5820(Npc*, Vec3f*);         // in a2=3
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
void fn_800B6A34(Npc*, int);
int fn_800D5BC8(Npc*, float);
void fn_801E8AE8(Npc*, float);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
}
// Phase step of a creature's rush attack (not while busy); it always faces the target point. Phase 0 turns and
// plays the wind-up 0xa00 (action 4, busy); phase 4 plays 0xb00 (action 1) and, unless the target's meter is in
// mode 0xc, calls for a hold; phase 1 runs at speed 3 until within reach +0x850, then strikes (hit shape 0x19,
// damage kind 0xd, animation 0xd00, action 5, busy), or gives up to state 2 when blocked (fn_800D5BC8) or the
// target is beyond +0x840 + 4; phase 5 refreshes the hit shape and goes to state 3.
extern "C" void fn_800BD370(Npc* s)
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
        fn_8023B8C8(s, 0xa00, 0, 0, 0);
        fn_800B6808(s, 4);
        s->busy = 1;
        s->busyStart = lbl_803D527C[0];
        break;
    case 4:
        fn_8023B8C8(s, 0xb00, 0, 0, 0);
        fn_800B6808(s, 1);
        if (s->target->mount->f1b8 != 0xc) fn_800B6A34(s, 2);
        break;
    case 1:
        s->fa30 = s->aimYaw;
        s->fa34 = 0.0f;
        s->fa28 = 1;
        s->fa24 = 1;
        s->fa2c = 3.0f;
        if (!(s->dist > s->reach)) {
            s->fa20 = 0;
            s->fa2c = 0.0f;
            fn_800939CC(s, 0x19);
            s->damage = 0xd;
            fn_8023B8C8(s, 0xd00, 0, 0, 0);
            fn_800B6808(s, 5);
            s->busy = 1;
            s->busyStart = lbl_803D527C[0];
        } else if (fn_800D5BC8(s, 1.0f) != 0 || !(s->dist <= s->nearRange + 4.0f)) {
            fn_800B65C8(s, 2);
            s->fa20 = 0;
            fn_801E8AE8(s, 0.0f);
        }
        break;
    case 5:
        fn_800939CC(s, 0x19);
        fn_800B65C8(s, 3);
        break;
    }
}
