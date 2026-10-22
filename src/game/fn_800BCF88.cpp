#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x3f800000,a1+0x850=0x40000000 PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x42c80000,a1+0x850=0x40000000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x918=0x3f800000,a1+0x850=0x40000000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1 PPC_RET=fn_800D5BC8=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
int fn_800D5BC8(char*, float);
void fn_801E8AE8(char*, float);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
}
static inline float Fabs(float x) { union { F32 f; U32 u; } v; v.f = x; v.u &= 0x7fffffff; return v.f; }
// Phase step of a creature's charging attack (not while busy), sibling of fn_800BD158; it always faces the target
// point. Phase 0 turns and plays 0x400 (action 1, busy). Phase 1 runs at speed 3 while turning (animation 0x500),
// or plays 0x100 and stops when blocked (fn_800D5BC8); within reach +0x850 it strikes (damage kind 0x16,
// animation 0x700, action 5, busy). Phase 5 goes to state 3.
extern "C" void fn_800BCF88(char* s)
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
        fn_8023B8C8(s, 0x400, 0, 0, 0);
        fn_800B6808(s, 1);
        F(S32, s, 0x960) = 1;
        F(F32, s, 0x964) = lbl_803D527C[0];
        break;
    case 1:
        F(F32, s, 0xa30) = F(F32, s, 0x984);
        F(F32, s, 0xa34) = Fabs(F(F32, s, 0x988)) * 0.125f;
        F(S32, s, 0xa24) = 1;
        F(F32, s, 0xa2c) = 3.0f;
        F(S32, s, 0xa28) = 1;
        if (fn_800D5BC8(s, 1.0f) == 0) {
            fn_8023B8C8(s, 0x500, 0, 0, 0);
        } else {
            fn_8023B8C8(s, 0x100, 0, 0, 0);
            fn_801E8AE8(s, 0.0f);
            F(S32, s, 0xa20) = 0;
        }
        if (!OGt(F(F32, s, 0x918), F(F32, s, 0x850))) {
            F(S32, s, 0x77c) = 0x16;
            fn_8023B8C8(s, 0x700, 0, 0, 0);
            fn_800B6808(s, 5);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
        }
        break;
    case 5:
        fn_800B65C8(s, 3);
        break;
    }
}
