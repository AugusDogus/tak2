// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x898=1,a1+0x880=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x898=0,a1+0x880=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000918=0x40000000,0x92000838=0x3f800000,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000d01
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000918=0x40000000,0x92000838=0x3f800000,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000d02
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000918=0x3f000000,0x92000838=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=3 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=3,0x92000918=0x40000000,0x92000838=0x3f800000,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000d02
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=3,0x92000918=0x40000000,0x92000838=0x3f800000,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000d01 PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=3,0x92000918=0x40000000,0x92000838=0x3f800000,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000d01 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern float lbl_803D527C[];             // game time
extern char lbl_8035C0BC[];              // model part name
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_800B6A34(char*, int);
int fn_800D5BC8(char*, float);
void fn_800D6B70(char*);
void fn_801E8AE8(char*, float);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
void fn_802AB940(void*, int, const char*, int);   // show / hide a model part
}
// Phase step of a creature's alert state (not while busy). Phase 0 drops what it carries (+0x898), shows the
// model part lbl_8035C0BC only when armed (+0x880, then also fn_800D6B70), plays 0x100 and goes to action 1.
// Phases 1 and 3 fall back to state 2 when the target comes closer than +0x838 (distance +0x918); phase 1 moves
// to action 3 once animation 0xd01 plays; phase 3 restarts (action 0) on animation 0xd02 or, when blocked within
// +0x888, stops, restarts and plays 0xa00 (busy).
extern "C" void fn_800B9A40(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0:
        if (F(S32, s, 0x898) != 0) fn_800B6A34(s, 0);
        fn_802AB940(F(GP(void), s, 0x80), 0, lbl_8035C0BC, F(S32, s, 0x880) != 0 ? 1 : 0);
        if (F(S32, s, 0x880) != 0) fn_800D6B70(s);
        fn_8023B8C8(s, 0x100, 1, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1:
        if (OLt(F(F32, s, 0x918), F(F32, s, 0x838))) fn_800B65C8(s, 2);
        else if (F(S16, F(GP(char), F(GP(char), s, 0x80), 0xf0), 0xa) == 0xd01) fn_800B6808(s, 3);
        break;
    case 3:
        if (!OGe(F(F32, s, 0x918), F(F32, s, 0x838))) {
            fn_800B65C8(s, 2);
        } else if (F(S16, F(GP(char), F(GP(char), s, 0x80), 0xf0), 0xa) == 0xd02) {
            fn_800B6808(s, 0);
        } else if (fn_800D5BC8(s, F(F32, s, 0x888)) != 0) {
            F(S32, s, 0xa20) = 0;
            fn_801E8AE8(s, 0.0f);
            fn_800B6808(s, 0);
            fn_8023B8C8(s, 0xa00, 1, 0, 0);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
        }
        break;
    }
}
