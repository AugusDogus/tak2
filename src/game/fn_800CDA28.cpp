#include "port/types.h"
// ppcdiff-run: PPC_POKE=a1+0x960=1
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
// Variant of fn_800CDC4C (charge attack of another creature kind): no per-animation damage kind; wind-up 0x900,
// run speed 1, and the strike sets the damage kind +0x77c to 1 and plays 0x500.
extern "C" void fn_800CDA28(char* s)
{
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
            fn_8023B8C8(s, 0x900, 1, 0, 0);
            F(S32, s, 0x944) = 1;
        } else {
            Face(s);
            float dist = F(F32, s, 0x98c), reach = F(F32, s, 0x850);
            F(F32, s, 0xa2c) = 1.0f;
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
            F(S32, s, 0x77c) = 1;
            fn_8023B8C8(s, 0x500, 1, 0, 0);
            F(S32, s, 0x960) = 1;
            F(F32, s, 0x964) = lbl_803D527C[0];
        }
        break;
    }
    }
}
