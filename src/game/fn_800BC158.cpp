#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x918=0x41200000,a1+0x838=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x918=0x3f800000,a1+0x838=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=0,a1+0x918=0x3f800000,a1+0x850=0x40000000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=0,a1+0x918=0x40a00000,a1+0x850=0x40000000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=0,a1+0x918=0x42c80000,a1+0x850=0x40000000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=1,a1+0x920=0x3f800000,a1+0x918=0x3f800000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=1,a1+0x920=0x3dcccccd,a1+0x918=0x3f800000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=1,a1+0x920=0x3dcccccd,a1+0x918=0x42c80000,a1+0x838=0x41200000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x86c=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=3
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
void fn_800B5820(Npc*, Vec3f*);         // in a2=3
void fn_800B5E50(Npc*);
void fn_800B5F04(Npc*);
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
}
// Phase step of a creature's ranged attack (not while busy). Phase 0: out of range (+0x918 > +0x838) it returns
// to state 1; else it faces the target point, turns (time |+0x988| / 8) and plays the wind-up 0x600 (action 1,
// busy). Phase 1 fires (fn_800B5E50), plays 0xf00, action 5. Phase 5: without a follow-up (+0x86c) it keeps facing
// and goes to state 7 when the target is within reach +0x850, or, beyond range + 3, plays 0x1200 and returns to
// state 1 (busy); with a follow-up it repeats (action 0) when not aligned (|+0x920| > 0.5) or out of range.
extern "C" void fn_800BC158(Npc* s)
{
    if (s->busy != 0) return;
    switch (s->phase) {
    case 0: {
        if (!(s->dist <= s->range)) {
            fn_800B65C8(s, 1);
            return;
        }
        PORT_TEMP(Vec3f, p)(s->targetPos);
        fn_800B5820(s, &p);
        s->fa30 = s->aimYaw;
        s->fa28 = 1;
        s->fa34 = __builtin_fabsf(s->turn) * 0.125f;
        fn_8023B8C8(s, 0x600, 0, 0, 0);
        fn_800B6808(s, 1);
        s->busy = 1;
        s->busyStart = lbl_803D527C[0];
        break;
    }
    case 1:
        fn_800B5E50(s);
        fn_8023B8C8(s, 0xf00, 0, 0, 0);
        fn_800B6808(s, 5);
        break;
    case 5:
        if (s->f86c == 0) {
            PORT_TEMP(Vec3f, p)(s->targetPos);
            fn_800B5820(s, &p);
            s->fa30 = s->aimYaw;
            s->fa28 = 1;
            s->fa34 = 0.0f;
            s->fa24 = 1;
            if (!(s->dist > s->reach)) {
                fn_800B65C8(s, 7);
            } else if (!(s->dist <= s->range + 3.0f)) {
                fn_800B5F04(s);
                fn_8023B8C8(s, 0x1200, 0, 0, 0);
                fn_800B65C8(s, 1);
                s->busy = 1;
                s->busyStart = lbl_803D527C[0];
            }
        } else if (__builtin_fabsf(s->turn2) > 0.5f || !(s->dist <= s->range)) {
            fn_800B6808(s, 0);
        }
        break;
    }
}
