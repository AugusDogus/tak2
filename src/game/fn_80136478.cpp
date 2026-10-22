// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x2824=1,a1+0x28bc=0,a1+0x2810=1 PPC_RET=fn_8011A730=1,fn_80119BE8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x2824=1,a1+0x28bc=0,a1+0x2810=1 PPC_RET=fn_8011A730=0,fn_80119BE8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x2824=0,a1+0x28bc=1,a1+0x2810=0
// ppcdiff-run: --sane PPC_POKE=a1+0x2824=5,a1+0x28bc=5,a1+0x2810=1 PPC_RET=fn_80119BE8=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x2824=1,a1+0x28bc=0,a1+0x2810=1 PPC_RET=fn_80119BE8=1 PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern char lbl_80360DCC[];              // animation name
extern F32 lbl_803D5278[];               // frame time
void fn_801150F4(char*, const char*, int, int);
int fn_80119BE8(char*, int);
int fn_8011A730(char*);
void fn_8011B0F8(char*, float, int);
void fn_8013C960(char*, int, float);
int fn_80140F58(char*, int);
}
// Weapon-change step of the player state (o; owner at +0): derives the draw (+0x28c0) / holster (+0x28c4) requests
// from the wanted (+0x2824) and current (+0x28bc) weapon, clears the pending pair +0x28c8 / +0x28cc and the rig's
// +0x104; a draw while falling faster than 2 (owner +0x3a8 negated) starts the weapon's blend with a weight of
// 0.2 + 0.1 * fall speed clamped to 0..1. While the swing timer runs (+0x2810, time +0x2814) the trail is advanced
// and the timer ends when the owner's part 4 is gone or the time is up. The idle animation restarts unless the
// trail owner (+0x5bf8) is busy (+0x1b8).
extern "C" void fn_80136478(char* o)
{
    S32 want = F(S32, o, 0x2824);
    if (F(S32, o, 0x28bc) == want) {
        F(S32, o, 0x28c4) = 0;
        F(S32, o, 0x28c0) = 0;
    } else if (want != 0) {
        F(S32, o, 0x28c0) = 1;
        F(S32, o, 0x28c4) = 0;
    } else {
        F(S32, o, 0x28c0) = 0;
        F(S32, o, 0x28c4) = 1;
    }
    F(S32, o, 0x28c8) = 0;
    F(S32, o, 0x28cc) = 0;
    F(S32, F(GP(char), o, 0x638), 0x104) = 0;
    if (F(S32, o, 0x28c0) != 0) {
        float f = -F(F32, F(GP(char), o, 0), 0x3a8);
        if (!OLe(f, 2.0f)) {
            f = f * 0.1f + 0.2f;
            if (!OGe(f, 0.0f)) f = 0.0f;
            else if (!OLe(f, 1.0f)) f = 1.0f;
            fn_8013C960(o, fn_80140F58(o + 0x128, F(S32, o, 0x282c)), f);
        }
    }
    F(volatile S32, F(GP(char), o, 0x638), 0x104) = 0;
    if (F(S32, o, 0x2810) != 0) {
        float dt = lbl_803D5278[0];
        F(F32, o, 0x2814) -= dt;
        if (fn_8011A730(F(GP(char), F(GP(char), o, 0), 0x5bf8)) != 0) {
            char* own = F(GP(char), o, 0);
            fn_8011B0F8(F(GP(char), own, 0x5bf8), F(F32, own, 0x2e8) * dt, 0);
        }
        if (fn_80119BE8(F(GP(char), F(GP(char), o, 0), 0x330), 4) == 0 || !OGe(F(F32, o, 0x2814), 0.0f)) {
            F(S32, o, 0x2810) = 0;
            F(F32, o, 0x2800) = 0.0f;
        }
    }
    char* own = F(GP(char), o, 0);
    if (F(S32, F(GP(char), own, 0x5bf8), 0x1b8) == 0) fn_801150F4(own, lbl_80360DCC, F(S32, o, 0x2810), 0);
}
