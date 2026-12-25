// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1 PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x42c80000,a1+0x850=0x40000000 PPC_RET=fn_800D5BC8=0 PPC_RETF=fn_801CDFCC=2.0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x42c80000,a1+0x850=0x40000000 PPC_RET=fn_800D5BC8=0 PPC_RETF=fn_801CDFCC=50.0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x42c80000,a1+0x850=0x43480000 PPC_RET=fn_800D5BC8=0 PPC_RETF=fn_801CDFCC=50.0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x3f800000,a1+0x850=0x40000000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x41200000,a1+0x850=0x40000000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1 PPC_RET=fn_800D5BC8=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2
#include "math/vec.h"
struct Npc {
    char p0[0x77c - 0x0];
    S32 damage;
    char p780[0x850 - 0x780];
    F32 reach;
    char p854[0x908 - 0x854];
    GP(Npc) target;
    Vec3f targetPos;
    F32 dist;
    char p91c[0x934 - 0x91c];
    S32 phase;
    char p938[0x960 - 0x938];
    S32 busy;
    F32 busyStart;
    char p968[0x984 - 0x968];
    F32 f984;
    F32 f988;
    char p98c[0xa20 - 0x98c];
    S32 fa20;
    S32 fa24;
    S32 fa28;
    F32 fa2c;
    F32 fa30;
    F32 fa34;
};
extern "C" {
extern F32 lbl_803D527C[];             // game time
extern S32 lbl_80405F88;               // RNG
int fn_800939CC(Npc*, int);
void fn_800B5820(Npc*, Vec3f*);         // in a2=3
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
int fn_800D5BC8(Npc*, float);
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_801E8AE8(Npc*, float);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
}
// Phase step of a creature's stalking attack (not while busy); it always faces the target point. Phase 0 turns
// and plays 0x800 (action 1, busy). Phase 1 walks at speed 3 (animation 0xa00): when blocked (fn_800D5BC8) it
// switches to state 0x10 and stops; beyond 36 (squared) it switches to state 0x10 with a 5% chance per step;
// within reach +0x850 it strikes (damage kind 0x15, hit shape 0x19, animation 0xc00, action 5, busy). Phase 5
// goes to state 3.
extern "C" void fn_800BD158(Npc* s)
{
    if (s->busy != 0) return;
    PORT_TEMP0(Vec3f, p);
    p = s->targetPos;
    fn_800B5820(s, &p);
    switch (s->phase) {
    case 0:
        s->fa30 = s->f984;
        s->fa28 = 1;
        s->fa34 = __builtin_fabsf(s->f988) * 0.125f;
        fn_8023B8C8(s, 0x800, 0, 0, 0);
        fn_800B6808(s, 1);
        s->busy = 1;
        s->busyStart = lbl_803D527C[0];
        break;
    case 1:
        s->fa30 = s->f984;
        s->fa28 = 1;
        s->fa34 = 0.0f;
        s->fa24 = 1;
        s->fa2c = 3.0f;
        if (fn_800D5BC8(s, 1.0f) != 0) {
            fn_800B65C8(s, 0x10);
            s->fa20 = 0;
            fn_801E8AE8(s, 0.0f);
            return;
        }
        fn_8023B8C8(s, 0xa00, 0, 0, 0);
        if (!(s->dist <= 36.0f) && !(fn_801CDFCC(&lbl_80405F88, 0.0f, 100.0f) >= 5.0f)) {
            fn_800B65C8(s, 0x10);
            return;
        }
        if (!(s->dist > s->reach)) {
            s->damage = 0x15;
            fn_800939CC(s, 0x19);
            fn_8023B8C8(s, 0xc00, 0, 0, 0);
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
