// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000080=0x92100000,0x921000f0=0x92200000,0x92000934=0,0x92000880=1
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
extern float lbl_803D527C[];             // game time
extern char lbl_8035C0BC[];              // property name
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
int fn_800D5BC8(char*, float);
void fn_800D6B70(char*);
void fn_800D7AF4(char*, float, float, float, float);
void fn_801E8AE8(char*, float);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
void fn_802AB940(void*, int, const char*, int);     // set a model int property
}
static inline int Anim(char* s) { return F(S16, F(GP(char), F(GP(char), s, 0x80), 0xf0), 0xa); }
// Variant of fn_800BAB20 (idle/guard of another creature kind): phase 0 only sets the model flag, the look limits
// (0.9, 1, 0.9, 0.55) and animation 0x100; both later phases wake it when the target is within +0x838 (phase 3 also
// stops the walk); phase 3 tests fn_800D5BC8 with +0x888 + 0.2 and then plays 0x600.
extern "C" void fn_800B9BF4(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0:
        F(S32, s, 0x7e4) = 0;
        fn_802AB940(F(GP(void), s, 0x80), 0, lbl_8035C0BC, F(S32, s, 0x880) != 0 ? 1 : 0);
        if (F(S32, s, 0x880) != 0) fn_800D6B70(s);
        fn_800D7AF4(s, 0.9f, 1.0f, 0.9f, 0.55f);
        fn_8023B8C8(s, 0x100, 1, 0, 0);
        fn_800B6808(s, 1);
        break;
    case 1:
        if (!OGe(F(F32, s, 0x918), F(F32, s, 0x838))) {
            fn_800B65C8(s, 2);
            return;
        }
        if (Anim(s) == 0x101) fn_800B6808(s, 3);
        break;
    case 3:
        if (!OGe(F(F32, s, 0x918), F(F32, s, 0x838))) {
            F(S32, s, 0xa20) = 0;
            F(F32, s, 0xa2c) = 0.0f;
            fn_800B65C8(s, 2);
            return;
        }
        if (Anim(s) == 0x102) {
            fn_800B6808(s, 0);
            return;
        }
        if (fn_800D5BC8(s, F(F32, s, 0x888) + 0.2f) != 0) {
            F(S32, s, 0xa20) = 0;
            fn_801E8AE8(s, 0.0f);
            fn_800B6808(s, 0);
            fn_8023B8C8(s, 0x600, 1, 0, 0);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
        }
        break;
    }
}
