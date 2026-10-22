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
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
int fn_800939CC(char*, int);
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800B6A34(char*, int);
int fn_800D5BC8(char*, float);
void fn_801E8AE8(char*, float);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
}
static inline float Fabs(float x) { union { F32 f; U32 u; } v; v.f = x; v.u &= 0x7fffffff; return v.f; }
// Phase step of a creature's rush attack (not while busy); it always faces the target point. Phase 0 turns and
// plays the wind-up 0xa00 (action 4, busy); phase 4 plays 0xb00 (action 1) and, unless the target's meter is in
// mode 0xc, calls for a hold; phase 1 runs at speed 3 until within reach +0x850, then strikes (hit shape 0x19,
// damage kind 0xd, animation 0xd00, action 5, busy), or gives up to state 2 when blocked (fn_800D5BC8) or the
// target is beyond +0x840 + 4; phase 5 refreshes the hit shape and goes to state 3.
extern "C" void fn_800BD370(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    PORT_TEMP0(Vec3f, p);
    p.x = F(F32, s, 0x90c); p.y = F(F32, s, 0x910); p.z = F(F32, s, 0x914);
    fn_800B5820(s, &p);
    switch (F(S32, s, 0x934)) {
    case 0:
        F(S32, s, 0xa28) = 1;
        F(F32, s, 0xa34) = Fabs(F(F32, s, 0x988)) * 0.125f;
        F(F32, s, 0xa30) = F(F32, s, 0x984);
        fn_8023B8C8(s, 0xa00, 0, 0, 0);
        fn_800B6808(s, 4);
        F(S32, s, 0x960) = 1;
        F(F32, s, 0x964) = lbl_803D527C[0];
        break;
    case 4:
        fn_8023B8C8(s, 0xb00, 0, 0, 0);
        fn_800B6808(s, 1);
        if (F(S32, F(GP(char), F(GP(char), s, 0x908), 0x5bf8), 0x1b8) != 0xc) fn_800B6A34(s, 2);
        break;
    case 1: {
        float d = F(F32, s, 0x918), reach = F(F32, s, 0x850);
        F(F32, s, 0xa30) = F(F32, s, 0x984);
        F(F32, s, 0xa2c) = 3.0f;
        F(F32, s, 0xa34) = 0.0f;
        F(S32, s, 0xa28) = 1;
        F(S32, s, 0xa24) = 1;
        if (!OGt(d, reach)) {
            F(S32, s, 0xa20) = 0;
            F(F32, s, 0xa2c) = 0.0f;
            fn_800939CC(s, 0x19);
            F(S32, s, 0x77c) = 0xd;
            fn_8023B8C8(s, 0xd00, 0, 0, 0);
            fn_800B6808(s, 5);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
        } else if (fn_800D5BC8(s, 1.0f) != 0 || !OLe(F(F32, s, 0x918), F(F32, s, 0x840) + 4.0f)) {
            fn_800B65C8(s, 2);
            F(S32, s, 0xa20) = 0;
            fn_801E8AE8(s, 0.0f);
        }
        break;
    }
    case 5:
        fn_800939CC(s, 0x19);
        fn_800B65C8(s, 3);
        break;
    }
}
