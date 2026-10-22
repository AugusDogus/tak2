// ppcdiff-run: --sane PPC_ARGS=a2=0
// ppcdiff-run: --sane PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0x92000000,0x92000000=0x92100000,0x92100008=3,0x9210000c=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a2=3 PPC_POKE=a1+0xa0=0 PPC_RETF=fn_801CDFCC=0.7
// ppcdiff-run: --sane PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0 PPC_RETF=fn_801CDFCC=0.2
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=a1+0xa0=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
extern "C" {
extern S32 lbl_80405F88;                 // random seed
void fn_8009BF00(void* arg, Vec3f* vel, U32 w, int kind, float f);   // in a1=3 a2=3   drop a pickup
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in a range
}
// Drops n pickups (random kind, launch velocity vel, owner word +0x408, timer 10) from the actor (s): at the last
// point of its path (+0xa0) when it has one, else scattered 0.5..1.5 off its position on x and z (each with a
// 50% chance of going negative; as written the positive side adds nothing) and one unit below it.
extern "C" void fn_8008F990(char* s, int n, Vec3f* vel)
{
    for (int i = 0; i < n; i++) {
        Vec3f p;
        if (F(GP(char), s, 0xa0) != 0) {
            char* path = F(GP(char), F(GP(char), s, 0xa0), 0);
            char* last = F(GP(char), path, 0xc) + (F(S32, path, 8) - 1) * 0x34;
            p = F(Vec3f, last, 0x28);
        } else {
            float sign = 0.0f;
            if (!OGe(fn_801CDFCC(&lbl_80405F88, 0.0f, 1.0f), 0.5f)) sign = -1.0f;
            p.x = fn_801CDFCC(&lbl_80405F88, 0.5f, 1.5f) * sign + F(F32, s, 0x34);
            if (!OGe(fn_801CDFCC(&lbl_80405F88, 0.0f, 1.0f), 0.5f)) sign = -1.0f;
            p.z = fn_801CDFCC(&lbl_80405F88, 0.5f, 1.5f) * sign + F(F32, s, 0x3c);
            p.y = F(F32, s, 0x38) - 1.0f;
        }
        fn_8009BF00(&p, vel, F(U32, s, 0x408), -1, 10.0f);
    }
}
