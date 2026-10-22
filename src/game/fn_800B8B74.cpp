// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=3
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=8
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=9
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=0
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=2
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=5
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=6
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=0,a1+0x824=12
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x500=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x500=0,a1+0x968=0xc61c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x500=1,a1+0x968=0xc61c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x934=5
// ppcdiff-run: --sane PPC_POKE=a1+0x934=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern float lbl_803D527C[];             // game time
extern const float lbl_8035C02C[], lbl_8035C030[];   // 2, 0
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_8023B8C8(char*, int, int, int, int);   // play animation
}
// Phase step of a creature's fall-into-water state. Phase 0 sets a 2 s timer and, by stance: 3 plays 0x300 and
// 8 / 9 play 0x600 (action 1); 0 dies (state 5) with +0xac4 cleared and flag 2 of +0x974 set; 2 / 5 just die.
// Phase 1, after the timer and once +0x500 is set: clears +0xac4 and +0x24c, stops and returns to state 1.
// Phase 5 returns to state 1.
extern "C" void fn_800B8B74(char* s)
{
    int id;
    switch (F(S32, s, 0x934)) {
    case 0:
        F(F32, s, 0x968) = lbl_803D527C[0] + lbl_8035C02C[0];
        switch (F(S32, s, 0x824)) {
        case 3:
            id = 0x300;
            goto play;
        case 8:
            id = 0x600;
            goto play;
        case 9:
            id = 0x600;
        play:
            fn_8023B8C8(s, id, 1, 0, 0);
            fn_800B6808(s, 1);
            break;
        case 0:
            F(S32, s, 0xac4) = 0;
            fn_800B65C8(s, 5);
            F(U32, s, 0x974) |= 2;
            break;
        case 2:
        case 5:
            fn_800B65C8(s, 5);
            break;
        }
        break;
    case 1:
        if (lbl_803D527C[0] > F(F32, s, 0x968) && F(S32, s, 0x500) != 0) {
            F(S32, s, 0x24c) = 0;
            F(S32, s, 0xac4) = 0;
            F(Vec3f, s, 0x64) = Vec3f(lbl_8035C030[0], lbl_8035C030[0], lbl_8035C030[0]);
            fn_800B65C8(s, 1);
        }
        break;
    case 5:
        fn_800B65C8(s, 1);
        break;
    }
}
