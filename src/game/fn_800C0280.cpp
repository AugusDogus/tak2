// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x870=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x870=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=1,a1+0x968=0xc61c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=0,a1+0x94c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=0,a1+0x94c=0x92000000,0x920001fc=0xe0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=0,a1+0x94c=0x92000000,0x920001fc=0xe1 PPC_RET=fn_802ABAD4=-1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=0,a1+0x94c=0x92000000,0x920001fc=0xe1,a1+0x968=0xc61c4000 PPC_RET=fn_802ABAD4=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x870=0,a1+0x94c=0x92000000,0x920001fc=0xe1 PPC_RET=fn_802ABAD4=2 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C;                 // game time
extern F32 lbl_803D5280;                 // game time (unscaled)
extern char lbl_8035C010[];              // property name
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
int fn_8023B8C8(char*, int, int, int, int);   // play animation
int fn_802ABAD4(char*, int, char*);      // model int property
}
// Phase step of a creature's return-home state (not while busy). Phase 0 sets a time limit (4 s on a perch,
// +0x870, else 3 s), faces home (+0x978), walks at speed 0.1 with animation 0x200 (action 1, busy). Phase 1: a
// perch creature goes to state 7 when the time is up; otherwise, while its partner (+0x94c) is in state 0xe1, a
// negative model property sends it to state 5 (clearing +0x868) and the timeout restarts the walk (action 0);
// without such a partner it returns to state 1.
extern "C" void fn_800C0280(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0: {
        if (F(S32, s, 0x870) != 0) F(F32, s, 0x968) = lbl_803D5280 + 4.0f;
        else F(F32, s, 0x968) = lbl_803D5280 + 3.0f;
        Vec3f p = F(Vec3f, s, 0x978);
        fn_800B5820(s, &p);
        F(S32, s, 0xa24) = 1;
        F(S32, s, 0xa28) = 1;
        F(F32, s, 0xa30) = F(F32, s, 0x984);
        F(F32, s, 0xa34) = 0.1f;
        fn_8023B8C8(s, 0x200, 1, 0, 0);
        fn_800B6808(s, 1);
        F(S32, s, 0x960) = 1;
        F(F32, s, 0x964) = lbl_803D527C;
        break;
    }
    case 1:
        if (F(S32, s, 0x870) != 0) {
            if (!OGe(F(F32, s, 0x968), lbl_803D5280)) fn_800B65C8(s, 7);
        } else {
            char* c = F(GP(char), s, 0x94c);
            if (c != 0 && F(S32, c, 0x1fc) == 0xe1) {
                if (fn_802ABAD4(F(GP(char), c, 0x80), 3, lbl_8035C010) < 0) {
                    fn_800B65C8(s, 5);
                    F(S32, s, 0x868) = 0;
                } else if (!OGe(F(F32, s, 0x968), lbl_803D5280)) {
                    fn_800B6808(s, 0);
                }
            } else {
                fn_800B65C8(s, 1);
            }
        }
        break;
    }
}
