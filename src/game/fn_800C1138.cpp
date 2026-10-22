// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x80=0x92000000 PPC_RET=fn_802AFFB4=5
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x80=0x92000000 PPC_RET=fn_802AFFB4=0x20
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x80=0x92000000 PPC_RET=fn_802AFFB4=0x30
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x918=0x3f800000,a1+0x850=0x40000000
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
unsigned fn_802AFFB4(char*);                     // animation frame
extern float lbl_803D527C[];                     // frame time
extern const float lbl_8035C510[];               // 0
}
// Equivalent (96.3% native): the animation call's argument setup interleaves with the aim stores differently (as fn_800C1828).
// Hit reaction (variant): while no reaction runs (+0x960), phase 0 arms the aim and plays animation 0x200 with
// action 1; phase 1 waits for the model's animation to pass frame 14 (set +0x77c = 1 until then), then past frame
// 33 starts action 5 as the running reaction; phase 5 re-arms the aim and picks action 0 or state 7.
extern "C" void fn_800C1138(char* o)
{
    if (F(S32, o, 0x960) != 0) return;
    switch (F(S32, o, 0x934)) {
    case 0:
        F(S32, o, 0xa24) = 1;
        F(F32, o, 0xa30) = F(F32, o, 0x91c);
        F(S32, o, 0xa28) = 1;
        F(F32, o, 0xa34) = lbl_8035C510[0];
        fn_8023B8C8(o, 0x200, 1, 0, 0);
        fn_800B6808(o, 1);
        break;
    case 1:
        if (fn_802AFFB4(F(GP(char), o, 0x80) + 0x108) > 0xe) {
            if (fn_802AFFB4(F(GP(char), o, 0x80) + 0x108) > 0x21) {
                fn_800B6808(o, 5);
                F(S32, o, 0x960) = 1;
                F(F32, o, 0x964) = lbl_803D527C[0];
            }
            F(S32, o, 0x77c) = 0;
        } else {
            F(S32, o, 0x77c) = 1;
        }
        break;
    case 5:
        F(F32, o, 0xa30) = F(F32, o, 0x91c);
        F(F32, o, 0xa34) = lbl_8035C510[0];
        F(S32, o, 0xa28) = 1;
        F(S32, o, 0xa24) = 1;
        if (!OGt(F(F32, o, 0x918), F(F32, o, 0x850))) fn_800B6808(o, 0);
        else fn_800B65C8(o, 7);
        break;
    }
}
