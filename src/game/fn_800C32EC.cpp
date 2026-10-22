// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=0,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=0,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=4,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=4,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=2,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=2,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3e800000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=5
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x8dc=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern float lbl_803D527C[];             // game time
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800D0A18(char*, int, char*, char*);     // take damage
void fn_801C0E70(char*);
void fn_8023B8C8(char*, int, int, int, int);   // play animation
void fn_80294BF0(void*);
}
// Variant of fn_800C29E4 (hit state of another creature kind): no repositioning or initial hit report; animation
// 0xd00; an ordinary hit costs 0.34 of the health (+0x830), a strong one (kind 1 with +0xa44, or kind 2) costs 1,
// kind 4 kills.
extern "C" void fn_800C32EC(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0: {
        fn_8023B8C8(s, 0xd00, 1, 0, 0);
        fn_801C0E70(s + 0x8e8);
        fn_801C0E70(s + 0x8ec);
        if (F(GP(void), s, 0x8dc) != 0) {
            fn_80294BF0(F(GP(void), s, 0x8dc));
            F(GP(void), s, 0x8dc) = 0;
        }
        S32 k = F(S32, s, 0xa4c);
        F(F32, s, 0x534) = -9.0f;
        if (k != 0) {
            int lvl = 1;
            float cost = 0.34f;
            bool kill = false;
            if (F(S32, s, 0xa3c) != 0) {
                if (k == 4) { kill = true; lvl = 3; }
                else if (F(S32, s, 0xa44) != 0 && k == 1) { lvl = 2; cost = 1.0f; }
                else if (F(S32, s, 0xa4c) == 2) { lvl = 2; cost = 1.0f; }
            }
            if (kill) F(F32, s, 0x830) = 0.0f;
            else F(F32, s, 0x830) = F(F32, s, 0x830) - cost;
            fn_800D0A18(s, lvl, s + 0xa6c, s + 0xa60);
        }
        if (!OGt(F(F32, s, 0x830), 0.0f)) {
            fn_800B65C8(s, 5);
        } else {
            fn_800B6808(s, 1);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
        }
        break;
    }
    case 1:
        fn_800B6808(s, 5);
        break;
    case 5:
        F(S32, s, 0x24c) = 0;
        F(S32, s, 0xac4) = 0;
        fn_800B65C8(s, 1);
        break;
    }
}
