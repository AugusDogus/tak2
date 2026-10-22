// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=0,0x92000880=1,0x920008dc=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=0,0x92000880=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=1,0x92000918=0x3f800000,0x92000838=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=1,0x92000918=0x41200000,0x92000838=0x40000000,0x92200008=0x00000101
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=1,0x92000918=0x41200000,0x92000838=0x40000000,0x92200008=0x00000100
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=3 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=3,0x92000918=0x3f800000,0x92000838=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=3,0x92000918=0x41200000,0x92000838=0x40000000,0x92200008=0x00000102
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=3,0x92000918=0x41200000,0x92000838=0x40000000,0x92200008=0x00000100 PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=3,0x92000918=0x41200000,0x92000838=0x40000000,0x92200008=0x00000100 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
extern char lbl_8035C0BC[];              // property name
void fn_800B5FAC(char*);
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
int fn_800D5BC8(char*, float);
void fn_800D6B70(char*);
void fn_800D7AF4(char*, float, float, float, float);
void fn_801C0E70(char*);
void fn_801E8AE8(char*, float);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
int fn_80294BF0(void*);
void fn_802AB940(void*, int, const char*, int);     // set a model int property
}
static inline int Anim(char* s) { return F(S16, F(GP(char), F(GP(char), s, 0x80), 0xf0), 0xa); }
// Phase step of a creature's idle/guard state (not while busy). Phase 0 resets it: model flag from +0x880 (and
// fn_800D6B70 when set), velocity zeroed, +0x534 = -9, sounds and the effect +0x8dc stopped, look limits set,
// animation 0x100, action 1. Phases 1 and 3 wake it (state 2) when the target comes within +0x838; phase 1 moves
// on to action 3 once animation 0x101 plays; phase 3 restarts on animation 0x102 or, when fn_800D5BC8 says so,
// stops, restarts and plays 0xe00 (busy).
extern "C" void fn_800BAB20(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0:
        F(S32, s, 0x7e4) = 0;
        fn_802AB940(F(GP(void), s, 0x80), 0, lbl_8035C0BC, F(S32, s, 0x880) != 0 ? 1 : 0);
        if (F(S32, s, 0x880) != 0) fn_800D6B70(s);
        F(F32, s, 0x64) = 0.0f;
        F(F32, s, 0x6c) = 0.0f;
        F(F32, s, 0x68) = 0.0f;
        F(F32, s, 0x534) = -9.0f;
        fn_800B5FAC(s);
        fn_801C0E70(s + 0x8e8);
        fn_801C0E70(s + 0x8ec);
        if (F(GP(void), s, 0x8dc) != 0) {
            fn_80294BF0(F(GP(void), s, 0x8dc));
            F(GP(void), s, 0x8dc) = 0;
        }
        fn_800D7AF4(s, 0.9f, 1.0f, 0.9f, 0.3f);
        fn_8023B8C8(s, 0x100, 1, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1:
        if (OLt(F(F32, s, 0x918), F(F32, s, 0x838))) {
            fn_800B65C8(s, 2);
            return;
        }
        if (Anim(s) == 0x101) fn_800B6808(s, 3);
        break;
    case 3:
        if (!OGe(F(F32, s, 0x918), F(F32, s, 0x838))) {
            fn_800B65C8(s, 2);
            return;
        }
        if (Anim(s) == 0x102) {
            fn_800B6808(s, 0);
            return;
        }
        if (fn_800D5BC8(s, F(F32, s, 0x888)) != 0) {
            F(S32, s, 0xa20) = 0;
            fn_801E8AE8(s, 0.0f);
            fn_800B6808(s, 0);
            fn_8023B8C8(s, 0xe00, 1, 0, 0);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
        }
        break;
    }
}
