#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000a00
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000b00
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000900
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000c00
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000100
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x98c=0x3f800000,a1+0x850=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x98c=0x41800000,a1+0x850=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x98c=0x3f800000,a1+0x850=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x98c=0x41800000,a1+0x850=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=3
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C[];             // game time
void fn_800B5820(char*, Vec3f*);         // in a2=3
void fn_800B6808(char*, int);            // set action
void fn_801E8AE8(char*, float);
void fn_8023B8C8(char*, int, int, int, int);   // play animation
}
static inline void Face(char* s)
{
    PORT_TEMP0(Vec3f, p);
    char* t = F(GP(char), s, 0x94c);
    p.x = F(F32, t, 0x34); p.y = F(F32, t, 0x38); p.z = F(F32, t, 0x3c);
    fn_800B5820(s, &p);
}
// Phase step of a creature's charge attack. The damage kind +0x77c follows the current animation (0xa00 -> 0x14,
// 0xb00 -> 0, else 0xd). Not while busy (+0x960): phase 0 faces the target (+0x94c) and sets action 1; phase 1
// first plays the wind-up 0x200, then runs at the target at speed 4.83 until the distance +0x98c is within reach
// +0x850 (stop, action 5); phase 5 keeps facing and either restarts (action 0) when the target is beyond reach + 1.5
// or plays the strike 0x800 and becomes busy.
extern "C" void fn_800CDC4C(char* s)
{
    int anim = F(S16, F(GP(char), F(GP(char), s, 0x80), 0xf0), 0xa);
    S32 kind;
    if (anim == 0xa00) kind = 0x14;
    else if (anim == 0xb00) kind = 0;
    else kind = 0xd;
    F(S32, s, 0x77c) = kind;
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0:
        F(S32, s, 0x944) = 0;
        Face(s);
        fn_800B6808(s, 1);
        break;
    case 1:
        if (F(S32, s, 0x944) == 0) {
            F(S32, s, 0xa28) = 1;
            F(S32, s, 0xa24) = 1;
            F(F32, s, 0xa30) = F(F32, s, 0x984);
            F(F32, s, 0xa34) = 0.25f;
            fn_8023B8C8(s, 0x200, 1, 0, 0);
            F(S32, s, 0x944) = 1;
        } else {
            Face(s);
            float dist = F(F32, s, 0x98c), reach = F(F32, s, 0x850);
            F(F32, s, 0xa2c) = 4.829999923706055f;
            F(F32, s, 0xa30) = F(F32, s, 0x984);
            F(S32, s, 0xa24) = 1;
            F(S32, s, 0xa20) = 1;
            F(S32, s, 0xa28) = 1;
            F(F32, s, 0xa34) = 0.0f;
            if (!OGt(dist, reach)) {
                F(S32, s, 0xa20) = 0;
                fn_801E8AE8(s, 0.0f);
                fn_800B6808(s, 5);
                F(S32, s, 0x944) = 2;
            }
        }
        break;
    case 5: {
        Face(s);
        float lim = F(F32, s, 0x850) + 1.5f;
        float dist = F(F32, s, 0x98c);
        F(F32, s, 0xa30) = F(F32, s, 0x984);
        F(F32, s, 0xa34) = 0.0f;
        F(S32, s, 0xa28) = 1;
        F(S32, s, 0xa24) = 1;
        if (!OLe(dist, lim)) {
            fn_800B6808(s, 0);
        } else {
            fn_8023B8C8(s, 0x800, 1, 0, 0);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
        }
        break;
    }
    }
}
