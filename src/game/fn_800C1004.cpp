// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x918=0x3f800000,a1+0x850=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x918=0x43480000,a1+0x850=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x918=0x40000000,a1+0x850=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=3
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x960=0,a1+0x934=5
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x960=0,a1+0x934=5
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
void fn_800B65C8(char*, int);                    // set state
void fn_800B6808(char*, int);                    // set action
void fn_8023B8C8(char*, int, int, int, int);     // play animation
extern float lbl_803D527C[];                     // frame time
extern const float lbl_8035C508[];               // 0
extern const float lbl_8035C50C[];               // 150
}
// Equivalent (96.1% native): the animation call argument setup interleaves with the aim stores differently (as fn_800C1828).
// Hit reaction (variant 2): while no reaction runs (+0x960), phase 0 arms the aim and plays animation 0x200 with
// action 1; phase 1 starts action 5 as the running reaction; phase 5 re-arms the aim and picks action 0, state 1
// (strong hit, +0x918 above 150) or state 7.
extern "C" void fn_800C1004(char* o)
{
    if (F(S32, o, 0x960) != 0) return;
    switch (F(S32, o, 0x934)) {
    case 0:
        F(S32, o, 0xa24) = 1;
        F(F32, o, 0xa30) = F(F32, o, 0x91c);
        F(S32, o, 0xa28) = 1;
        F(F32, o, 0xa34) = lbl_8035C508[0];
        fn_8023B8C8(o, 0x200, 1, 0, 0);
        fn_800B6808(o, 1);
        break;
    case 1:
        fn_800B6808(o, 5);
        F(S32, o, 0x960) = 1;
        F(F32, o, 0x964) = lbl_803D527C[0];
        break;
    case 5:
        F(F32, o, 0xa30) = F(F32, o, 0x91c);
        F(F32, o, 0xa34) = lbl_8035C508[0];
        F(S32, o, 0xa28) = 1;
        F(S32, o, 0xa24) = 1;
        if (!OGt(F(F32, o, 0x918), F(F32, o, 0x850))) fn_800B6808(o, 0);
        else if (!OLe(F(F32, o, 0x918), lbl_8035C50C[0])) fn_800B65C8(o, 1);
        else fn_800B65C8(o, 7);
        break;
    }
}
