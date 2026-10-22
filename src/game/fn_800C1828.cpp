// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x0a000000,a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x0b000000,a1+0x960=0,a1+0x934=1,a1+0x908=0x92200000,0x9220021c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x09000000,a1+0x960=0,a1+0x934=1,a1+0x908=0x92200000,0x9220021c=0x3f800000,a1+0x918=0x3f800000,a1+0x850=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x01000000,a1+0x960=0,a1+0x934=1,a1+0x908=0x92200000,0x9220021c=0x3f800000,a1+0x918=0x40000000,a1+0x850=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x0a000000,a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x0a000000,a1+0x960=0,a1+0x934=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x908=0x92200000
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x908=0x92200000
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
void fn_800B65C8(char*, int);                    // set state
void fn_800B6808(char*, int);                    // set action
int fn_8023B8C8(char*, int, int, int, int);     // play animation
extern float lbl_803D527C[];                     // frame time
extern const float lbl_8035C568[];               // 0
}
// Equivalent (96.4% native): the argument setup of the animation call is scheduled around the aim stores differently.
// Hit reaction of the player: the attack kind (+0xa of the model's +0xf0 record) picks the reaction animation set
// (+0x77c: 0x14 for 0xa00, 0 for 0xb00, 0xd otherwise). While no reaction runs (+0x960) and the hit phase (+0x934)
// is 0, animation 0x800 starts with the aim values and action 1; in phase 1 a target (+0x908) without health
// resets to state 1, otherwise the aim is re-armed and either action 0 or (when +0x918 exceeds +0x850) state 7 follows.
extern "C" void fn_800C1828(char* o)
{
    switch (F(S16, F(GP(char), F(GP(char), o, 0x80), 0xf0), 0xa)) {
    case 0x900: F(S32, o, 0x77c) = 0xd; break;
    case 0xa00: F(S32, o, 0x77c) = 0x14; break;
    case 0xb00: F(S32, o, 0x77c) = 0; break;
    default: F(S32, o, 0x77c) = 0xd; break;
    }
    if (F(S32, o, 0x960) != 0) return;
    switch (F(S32, o, 0x934)) {
    case 2:
    default:
        break;
    case 0: {
        F(F32, o, 0xa30) = F(F32, o, 0x91c);
        F(F32, o, 0xa34) = lbl_8035C568[0];
        int one = 1;
        F(S32, o, 0xa28) = one;
        fn_8023B8C8(o, 0x800, 1, 0, 0);
        fn_800B6808(o, 1);
        F(S32, o, 0x960) = one;
        F(F32, o, 0x964) = lbl_803D527C[0];
        break;
    }
    case 1:
        if (!OGt(F(F32, F(GP(char), o, 0x908), 0x21c), lbl_8035C568[0])) {
            fn_800B65C8(o, 1);
        } else {
            F(F32, o, 0xa30) = F(F32, o, 0x91c);
            F(F32, o, 0xa34) = lbl_8035C568[0];
            F(S32, o, 0xa28) = 1;
            F(S32, o, 0xa24) = 1;
            if (!OGt(F(F32, o, 0x918), F(F32, o, 0x850))) fn_800B6808(o, 0);
            else fn_800B65C8(o, 7);
        }
        break;
    }
}
