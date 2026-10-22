// ppcdiff-run: --sane PPC_POKE=a1+0x960=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x964=0xc61c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x964=0x461c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00001500
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00001600
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000700,0x92000944=0x700,0x9200094c=0x92300000,0x92300080=0x92400000,0x924000f0=0x92500000,0x92500008=0x00000b00
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000700,0x92000944=0x800,0x9200094c=0x92300000,0x92300080=0x92400000,0x924000f0=0x92500000,0x92500008=0x00000c00
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern float lbl_803D527C[];             // game time
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800D7AF4(char*, float, float, float, float);
void fn_8023B8C8(char*, int, int, int, int);   // play animation
void fn_802B01AC(char*, float);
}
static inline int Anim(char* o) { return F(S16, F(GP(char), F(GP(char), o, 0x80), 0xf0), 0xa); }
// Phase step of a carried creature (s; carrier +0x94c). Busy: after 6 s it returns to state 1. Phase 0 remembers
// its animation (+0x944) and goes to action 1. Phase 1: when animation 0x1500 / 0x1600 plays it is thrown (hit
// shape 0.5 / 0.1 / 0.5 / -100, gravity -9.81 in +0x534, action 5, busy, +0x830 = 1.2); otherwise the remembered
// animation is restarted if it changed and the model's blend (+0x80 -> +0x108) is 1 while the carrier plays 0xb00,
// else 0. Phase 5 widens the hit shape (0.8) and returns to state 1.
extern "C" void fn_800CCAB4(char* s)
{
    char* carrier = F(GP(char), s, 0x94c);
    if (F(S32, s, 0x960) != 0) {
        if (!OLe(lbl_803D527C[0] - F(F32, s, 0x964), 6.0f)) fn_800B65C8(s, 1);
        return;
    }
    switch (F(S32, s, 0x934)) {
    case 0:
        F(S32, s, 0x944) = Anim(s);
        fn_800B6808(s, 1);
        break;
    case 1: {
        S32 a = Anim(s);
        if (a == 0x1500 || a == 0x1600) {
            fn_800D7AF4(s, 0.5f, 0.1f, 0.5f, -100.0f);
            F(F32, s, 0x534) = -9.81f;
            fn_800B6808(s, 5);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x830) = 1.2f;
            F(F32, s, 0x964) = lbl_803D527C[0];
        } else {
            if (a != F(S32, s, 0x944)) fn_8023B8C8(s, F(U16, s, 0x946), 1, 0, 0);
            float blend = Anim(carrier) == 0xb00 ? 1.0f : 0.0f;
            fn_802B01AC(F(GP(char), s, 0x80) + 0x108, blend);
        }
        break;
    }
    case 5:
        fn_800D7AF4(s, 0.5f, 0.8f, 0.5f, -100.0f);
        fn_800B65C8(s, 1);
        break;
    }
}
