// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x908=0x92100000,0x9210032c=0xb PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x908=0x92100000,0x9210032c=0xb
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern float lbl_803D527C[];             // game time
extern char lbl_8035C49C[];              // sound name
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_8010F408(char*, Vec3f*, float);  // in a2=3
void fn_8010F474(char*, Vec3f*, float);  // in a2=3
void fn_801C0BFC(char*, Vec3f*, int);    // in a2=3   sound at position
}
// Variant of fn_800C127C (grab-and-throw of another creature kind): phase 1 gives up as soon as the target is
// beyond reach +0x850 or the time is over; any animation event throws the victim (no extra hurt call); the +0x534
// update runs every phase-1 step.
extern "C" void fn_800C0438(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    switch (F(S32, s, 0x934)) {
    case 0:
        F(F32, s, 0xa2c) = 10.0f;
        F(S32, s, 0x944) = 0;
        F(F32, s, 0xa30) = F(F32, s, 0x91c);
        F(F32, s, 0xa34) = 0.0f;
        F(S32, s, 0xa28) = 1;
        F(S32, s, 0xa24) = 1;
        F(S32, s, 0xac4) = 1;
        F(F32, s, 0x968) = lbl_803D527C[0] + 2.0f;
        fn_800B6808(s, 1);
        break;
    case 1: {
        if (OGt(F(F32, s, 0x918), F(F32, s, 0x850)) || !OGe(F(F32, s, 0x968), lbl_803D527C[0])) {
            F(S32, s, 0xac4) = 0;
            fn_800B65C8(s, 7);
        }
        if (F(S32, s, 0x944) != 0) {
        char* v = F(GP(char), s, 0x908);
        F(S32, s, 0x944) = 0;
        fn_801C0BFC(lbl_8035C49C, (Vec3f*)(s + 0x34), 0);
        PORT_TEMP0(Vec3f, p);
        volatile float z = 0.0f;
        float x = -8.0f;
        F32* m = (F32*)(s + 0x40);
        float zz = z;
        float ox = zz * m[6] + (x * m[0] + m[3]);
        float oy = zz * m[7] + (x * m[1] + m[4]);
        float oz = zz * m[8] + (x * m[2] + m[5]);
        p.x = ox + F(F32, s, 0x90c);
        p.y = oy + F(F32, s, 0x910);
        p.z = oz + F(F32, s, 0x914);
        fn_8010F408(v, &p, p.y + 1.0f);
        fn_8010F474(v, &p, 0.75f);
        if (F(S32, v, 0x32c) == 0xb) F(S32, v, 0x32c) = 0xc;
        }
        if (!OLe(F(F32, s, 0x68), 0.1f)) F(F32, s, 0x534) = -9.0f;
        break;
    }
    }
}
