// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x4a000000
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=1,a1+0x934=3
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=1,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=3
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=5,a1+0x968=0xc61c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=5,a1+0x968=0x461c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=5 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=4 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D5278[];             // frame time
extern F32 lbl_803D527C[];             // game time
extern F32 lbl_803D5280[];             // camera time
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800D7AF4(char*, float, float, float, float);
void fn_802066D8(void* o, float f);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
}
// Phase step of a creature's hop: a target beyond 10^6 (squared) sends it back to state 1. While busy in phase 3
// it falls (vertical speed reduced by 30 per second, no horizontal motion). Otherwise: phase 0 crouches (0x800,
// action 1, busy), phase 1 launches with vertical speed 16 (action 3, busy), phase 3 lands (look limits reset,
// velocity zeroed, action 5, 1 s timer on the camera clock), phase 5 returns to state 2 when the timer is over.
extern "C" void fn_800C1D88(char* s)
{
    if (!OLe(F(F32, s, 0x918), 1000000.0f)) {
        fn_800B65C8(s, 1);
        return;
    }
    if (F(S32, s, 0x960) != 0) {
        if (F(S32, s, 0x934) == 3) {
            float vy = F(F32, s, 0x68) - lbl_803D5278[0] * 30.0f;
            F(F32, s, 0x64) = 0.0f;
            F(F32, s, 0x6c) = 0.0f;
            F(F32, s, 0x68) = vy;
        }
        return;
    }
    switch (F(S32, s, 0x934)) {
    case 0:
        fn_802066D8(s, 0.0f);
        fn_8023B8C8(s, 0x800, 1, 0, 0);
        fn_800B6808(s, 1);
        F(S32, s, 0x960) = 1;
        F(F32, s, 0x964) = lbl_803D527C[0];
        break;
    case 1:
        F(F32, s, 0x64) = 0.0f;
        F(F32, s, 0x68) = 16.0f;
        F(F32, s, 0x6c) = 0.0f;
        fn_800B6808(s, 3);
        F(S32, s, 0x960) = 1;
        F(F32, s, 0x964) = lbl_803D527C[0];
        break;
    case 3:
        fn_800D7AF4(s, 1.0f, 1.0f, 1.0f, -100.0f);
        F(F32, s, 0x64) = 0.0f;
        F(F32, s, 0x68) = 0.0f;
        F(F32, s, 0x6c) = 0.0f;
        fn_800B6808(s, 5);
        F(F32, s, 0x968) = lbl_803D5280[0] + 1.0f;
        break;
    case 5:
        if (!OGe(F(F32, s, 0x968), lbl_803D5280[0])) fn_800B65C8(s, 2);
        break;
    }
}
