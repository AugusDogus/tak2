#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa50=0x24
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa50=3
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa50=3,a1+0x8e0=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x968=0xc61c4000,a1+0x944=0x24
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x968=0xc61c4000,a1+0x944=3
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x968=0xc61c4000,a1+0x944=3,a1+0x8e0=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x968=0x461c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=4
// ppcdiff-run: PPC_POKE=a1+0x960=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
extern char lbl_8034B96C[];              // bone name
extern char lbl_8035CA00[];              // effect name
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800B6A34(char*, int);
void fn_801E8AE8(char*, float);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
int fn_8023B99C(char*, const char*);     // bone index
void fn_8023BE98(Vec3f*, char*, int);    // out a1=3   node position
void* fn_80293088(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);   // in a2=3
int fn_80294BF0(void*);
}
// Phase step of a creature's stunned state (not while busy): it stands still. Phase 0 remembers the cause
// (+0xa50 -> +0x944) and sets a 4 s timer; cause 0x24 plays 0xf00, any other restarts the dizzy effect (+0x8e0)
// at the named bone and plays 0x1000; action 1. Phase 1, when the timer is over: cause 0x24 goes straight to
// action 5; otherwise the effect is stopped, 0x1100 played, action 5, busy since now. Phase 5 returns to state 2.
extern "C" void fn_800CA19C(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    fn_801E8AE8(s, 0.0f);
    S32 ph = F(S32, s, 0x934);
    F(S32, s, 0xa20) = 0;
    switch (ph) {
    case 0: {
        fn_800B6A34(s, 0);
        S32 cause = F(S32, s, 0xa50);
        F(S32, s, 0x944) = cause;
        if (cause == 0x24) {
            fn_8023B8C8(s, 0xf00, 0, 0, 0);
            F(F32, s, 0x968) = lbl_803D527C[0] + 4.0f;
            fn_800B6808(s, 1);
        } else {
            F(F32, s, 0x968) = lbl_803D527C[0] + 4.0f;
            if (F(GP(void), s, 0x8e0) != 0) fn_80294BF0(F(GP(void), s, 0x8e0));
            PORT_TEMP0(Vec3f, p);
            PORT_TEMP0(Vec3f, q);
            fn_8023BE98(&p, s, fn_8023B99C(s, lbl_8034B96C));
            q.x = p.x; q.y = p.y; q.z = p.z;
            F(GP(void), s, 0x8e0) = fn_80293088(lbl_8035CA00, &q, 0, 0, 0, 0, 1, 0, -1);
            fn_8023B8C8(s, 0x1000, 0, 0, 0);
            fn_800B6808(s, 1);
        }
        break;
    }
    case 1:
        if (!OLe(lbl_803D527C[0], F(F32, s, 0x968))) {
            fn_800B6A34(s, 2);
            if (F(S32, s, 0x944) == 0x24) {
                fn_800B6808(s, 5);
            } else {
                if (F(GP(void), s, 0x8e0) != 0) fn_80294BF0(F(GP(void), s, 0x8e0));
                fn_8023B8C8(s, 0x1100, 0, 0, 0);
                fn_800B6808(s, 5);
                F(S32, s, 0x960) = 1;
                F(F32, s, 0x964) = lbl_803D527C[0];
            }
        }
        break;
    case 5:
        fn_800B65C8(s, 2);
        break;
    }
}
