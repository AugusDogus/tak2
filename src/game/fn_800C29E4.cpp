#include "port/types.h"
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
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800D0A18(char*, int, char*, char*);     // take damage
void fn_801C0E70(char*);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
int fn_80294BF0(void*);
}
// Phase step of a creature's hit state (not while +0x960 is set). Phase 0: move to the hit position +0xa54, play
// animation 0xf00, apply the hit (fn_800D0A18 with the two vectors +0xa6c/+0xa60), stop both sounds and the effect
// +0x8dc, set +0x534 to -9, then take health +0x830 off by the kind of hit (+0xa4c with the flags +0xa3c/+0xa44/
// +0xa48: kind 4 kills, 1 or 2 cost 1, a weak hit 0.34) and report it; with health left the creature flinches
// (action 1, busy since now), else it goes to state 5. Phase 1 sets action 5; phase 5 clears +0x24c/+0xac4 and
// returns to state 1.
extern "C" void fn_800C29E4(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0: {
        PORT_TEMP0(Vec3f, p);
        p.x = F(F32, s, 0xa54); p.y = F(F32, s, 0xa58); p.z = F(F32, s, 0xa5c);
        fn_800B5820(s, &p);
        fn_8023B8C8(s, 0xf00, 1, 0, 0);
        fn_800D0A18(s, 1, s + 0xa6c, s + 0xa60);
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
            float cost = 1.0f;
            bool kill = false;
            if (F(S32, s, 0xa3c) != 0) {
                if (k == 4) { kill = true; lvl = 3; }
                else if (F(S32, s, 0xa44) != 0 && k == 1) lvl = 2;
                else if (F(S32, s, 0xa4c) == 2) lvl = 2;
                else if (F(S32, s, 0xa48) != 0) cost = 0.34f;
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
