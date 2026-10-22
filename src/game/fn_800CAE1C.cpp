// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x824=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x824=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x824=2
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x824=3
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x824=4
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x824=5
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x824=6
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x94c=0,a1+0x948=0xc47a0000,a1+0x968=0xc47a0000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x948=0xc47a0000,a1+0x968=0xc47a0000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x948=0x447a0000,a1+0x968=0x447a0000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x824=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x824=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
extern char lbl_8035CACC[], lbl_8035CAD8[], lbl_8035CAE4[];     // effect names
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_801E8AE8(char*, float);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);   // in a2=3
void* fn_802A1054(const char*, Vec3f*, int);    // in a2=3
void fn_802A1494(void*);
}
// Phase step of a creature's dying state (not while +0x960 is set): speed 0 and the hold flags cleared. Phase 0
// plays the death animation of its kind (+0x824), starts a looping effect (+0x94c) and sets a 4 s timer (+0x968)
// with the next puff a third of the way (+0x948). Phase 1 spawns a puff whenever its time comes and, when the
// timer is over, stops the loop, spawns the final effect and sets action 5. Phase 5 zeroes the health, goes to
// state 5 and (kind 0) keeps only bit 1 of +0x974.
extern "C" void fn_800CAE1C(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    fn_801E8AE8(s, 0.0f);
    S32 ph = F(S32, s, 0x934);
    F(S32, s, 0xa20) = 0;
    F(S32, s, 0xa24) = 0;
    F(S32, s, 0xa28) = 0;
    switch (ph) {
    case 0: {
        switch (F(S32, s, 0x824)) {
        case 0: fn_8023B8C8(s, 0x1d00, 0, 0, 0); break;
        case 2: fn_8023B8C8(s, 0xd00, 0, 0, 0); break;
        case 3: fn_8023B8C8(s, 0xe00, 0, 0, 0); break;
        case 5: fn_8023B8C8(s, 0x1100, 0, 0, 0); break;
        default: break;
        }
        F(GP(void), s, 0x94c) = fn_802A1054(lbl_8035CACC, (Vec3f*)(s + 0x34), 1);
        float end = lbl_803D527C[0] + 4.0f;
        F(F32, s, 0x968) = end;
        float now = lbl_803D527C[0];
        F(F32, s, 0x948) = (end - now) * 0.3333333432674408f + now;
        fn_800B6808(s, 1);
        break;
    }
    case 1:
        if (!OLe(lbl_803D527C[0], F(F32, s, 0x948))) {
            fn_8028D774(lbl_8035CAD8, (Vec3f*)(s + 0x34), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
            float now = lbl_803D527C[0];
            F(F32, s, 0x948) = (F(F32, s, 0x968) - now) * 0.3333333432674408f + now;
        }
        if (!OLe(lbl_803D527C[0], F(F32, s, 0x968))) {
            if (F(GP(void), s, 0x94c) != 0) fn_802A1494(F(GP(void), s, 0x94c));
            fn_8028D774(lbl_8035CAE4, (Vec3f*)(s + 0x34), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_800B6808(s, 5);
        }
        break;
    case 5:
        F(F32, s, 0x830) = 0.0f;
        fn_800B65C8(s, 5);
        if (F(S32, s, 0x824) == 0) F(U32, s, 0x974) = F(U32, s, 0x974) & 2;
        break;
    }
}
