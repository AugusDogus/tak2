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
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern const float lbl_803D527C[];             // game time
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800B6A34(char*, int);
void fn_8023B8C8(char*, int, int, int, int);   // play animation
void fn_80294BF0(void*);
}
// Phase step of a creature's grab attempt (not while busy). Phase 0 remembers its position (+0xa90); a target
// within +0x840 (distance +0x918) goes to state 7, within +0x838 + 25 to action 1, else back to state 1. Phase 1
// drops what it carries and plays 0x1200 once (+0x944 marks it, busy), then action 5. Phase 5 frees the grab
// effect (+0x8dc) and goes to state 7 within +0x840, else to state 0x10 with +0x944 cleared.
extern "C" void fn_800BBA70(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0: {
        F(Vec3f, s, 0xa90) = F(Vec3f, s, 0x34);
        float d = F(F32, s, 0x918);
        if (!OLe(d, F(F32, s, 0x840))) {
            if (!OLe(d, F(F32, s, 0x838) + 25.0f)) fn_800B65C8(s, 1);
            else fn_800B6808(s, 1);
        } else {
            fn_800B65C8(s, 7);
        }
        break;
    }
    case 1:
        if (F(S32, s, 0x944) == 0) {
            fn_800B6A34(s, 0);
            fn_8023B8C8(s, 0x1200, 0, 0, 0);
            F(S32, s, 0x960) = 1;
            F(S32, s, 0x944) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
        } else {
            fn_800B6808(s, 5);
        }
        break;
    case 5:
        if (F(GP(void), s, 0x8dc) != 0) {
            fn_80294BF0(F(GP(void), s, 0x8dc));
            F(GP(void), s, 0x8dc) = 0;
        }
        if (!OGt(F(F32, s, 0x918), F(F32, s, 0x840))) {
            fn_800B65C8(s, 7);
        } else {
            F(S32, s, 0x944) = 0;
            fn_800B65C8(s, 0x10);
        }
        break;
    }
}
