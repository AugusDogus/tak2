// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=5,a1+0x944=0,a1+0x538=0,a1+0x918=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=0,a1+0x944=0,a1+0x538=0,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=5,a1+0x824=0,a1+0x944=0,a1+0x538=1,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=0,a1+0x944=1,a1+0x538=1,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=1,a1+0x824=0,a1+0x944=0,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=3,a1+0x944=1,a1+0x538=0,a1+0x918=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=3,a1+0x944=0,a1+0x538=0,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=5,a1+0x824=3,a1+0x944=0,a1+0x538=1,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=5,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=0,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=0,a1+0x944=1,a1+0x538=1,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=0,a1+0x944=1,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=3,a1+0x944=1,a1+0x538=1,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=3,a1+0x944=1,a1+0x538=1,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=1,a1+0x824=5,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=3,a1+0x944=1,a1+0x538=1,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=0,a1+0x944=0,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=5,a1+0x944=1,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=5,a1+0x944=0,a1+0x538=1,a1+0x918=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=1,a1+0x824=5,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=5,a1+0x944=0,a1+0x538=1,a1+0x918=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=3,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=3,a1+0x944=1,a1+0x538=1,a1+0x918=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=5,a1+0x944=1,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=3,a1+0x944=0,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=1,a1+0x824=0,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=5,a1+0x944=1,a1+0x538=1,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=2,a1+0x824=3,a1+0x944=0,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=5,a1+0x824=3,a1+0x944=0,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=0,a1+0x944=0,a1+0x538=1,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,a1+0x824=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,a1+0x824=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,a1+0x824=5 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,a1+0x824=5
// ppcdiff-plain: off in phase 0 the original passes an uninitialised register as the animation id for body types other than 0 and 5; the steered runs keep phase 0 to those two types
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_803D527C;                 // game time
extern char lbl_8035CA64[], lbl_8035CA74[];     // charge sounds of body types 0 and 5
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
int fn_801C0BD0(char*, char*, char*, float, float);   // sound on an object
int fn_8023B8C8(char*, int, int, int, int);   // play animation
}
// Enemy state 14 (charge, body types 0 and 5): phase 0 starts the charge sound and animation (0xb00 / 0xd00) facing
// p+0x91c; phase 1 waits for the charge to connect (p+0x538), then, once it is released or the target is within 5,
// stops, flags the model (0x10000000) and plays the recover animation; phase 5 stops and returns to state 1.
// (For other body types the original leaves the phase-0 animation id uninitialised; 0 is used here.)
extern "C" void fn_800CA758(char* p)
{
    if (F(S32, p, 0x960) != 0)
        return;
    int type = F(S32, p, 0x824);
    int anim = 0;
    if (type == 0)
        anim = 0xb00;
    else if (type == 5)
        anim = 0xd00;
    switch (F(S32, p, 0x934)) {
    case 0:
        if (type == 0)
            fn_801C0BD0(lbl_8035CA64, p, 0, 1.0f, 1.0f);
        else if (type == 5)
            fn_801C0BD0(lbl_8035CA74, p, 0, 1.0f, 1.0f);
        F(F32, p, 0xa30) = F(F32, p, 0x91c);
        F(S32, p, 0xa24) = 1;
        F(S32, p, 0xa28) = 1;
        F(F32, p, 0xa34) = 0.0f;
        fn_8023B8C8(p, anim, 1, 0, 0);
        fn_800B6808(p, 1);
        F(S32, p, 0x944) = 0;
        F(F32, p, 0x968) = lbl_803D527C;
        break;
    case 1:
        if (F(S32, p, 0x944) == 0) {
            if (F(S32, p, 0x538) != 0)
                F(S32, p, 0x944) = 1;
            break;
        }
        if (!OGe(F(F32, p, 0x918), 5.0f))
            F(S32, p, 0x538) = 0;
        if (F(S32, p, 0x538) != 0)
            break;
        F(F32, p, 0x64) = 0.0f;
        F(F32, p, 0x6c) = 0.0f;
        F(F32, p, 0x68) = 0.0f;
        F(S32, p, 0x500) = 1;
        F(U32, F(GP(char), p, 0x80), 0x104) |= 0x10000000;
        if (F(S32, p, 0x824) == 0)
            fn_8023B8C8(p, 0x1900, 0, 0, 0);
        if (F(S32, p, 0x824) == 5)
            fn_8023B8C8(p, 0xe00, 0, 0, 0);
        fn_800B6808(p, 5);
        F(S32, p, 0x960) = 1;
        F(F32, p, 0x964) = lbl_803D527C;
        break;
    case 5:
        F(F32, p, 0x64) = 0.0f;
        F(F32, p, 0x6c) = 0.0f;
        F(F32, p, 0x68) = 0.0f;
        fn_800B65C8(p, 1);
        break;
    default:
        break;
    }
}
