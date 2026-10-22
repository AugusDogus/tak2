// ppcdiff-run: --sane PPC_POKE=a1+0x898=1,a1+0x80=0x92000000,0x9200008c=0x3e800000 PPC_RET=fn_8025265C=0
// ppcdiff-run: --sane PPC_POKE=a1+0x898=1,a1+0x80=0x92000000,0x9200008c=0x3eb33333 PPC_RET=fn_8025265C=0
// ppcdiff-run: --sane PPC_POKE=a1+0x898=1,a1+0x80=0x92000000,0x9200008c=0x3eb33333 PPC_RET=fn_8025265C=1
// ppcdiff-run: --sane PPC_POKE=a1+0x898=3,a1+0x80=0x92000000,0x9200008c=0x3a000000 PPC_RET=fn_8025265C=1
// ppcdiff-run: --sane PPC_POKE=a1+0x898=3,a1+0x80=0x92000000,0x9200008c=0xba000000 PPC_RET=fn_8025265C=0
// ppcdiff-run: --sane PPC_POKE=a1+0x898=3,a1+0x80=0x92000000,0x9200008c=0x3f000000
// ppcdiff-run: --sane PPC_POKE=a1+0x898=5,a1+0x80=0x92000000,0x9200008c=0x3f000000 PPC_RET=fn_8025265C=0
// ppcdiff-run: --sane PPC_POKE=a1+0x898=5,a1+0x80=0x92000000,0x9200008c=0x3f733333 PPC_RET=fn_8025265C=1
// ppcdiff-run: --sane PPC_POKE=a1+0x898=5,a1+0x80=0x92000000,0x9200008c=0x3e000000
// ppcdiff-run: --sane PPC_POKE=a1+0x898=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x898=1,a1+0x80=0x92000000 PPC_RET=fn_8025265C=0
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x898=5,a1+0x80=0x92000000 PPC_RET=fn_8025265C=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_8027734C(char*, int);            // play the model's animation forwards (1) / backwards (0)
int fn_8025265C(char*);                  // sound playing
void fn_802523D0(void*);                 // start the sound
void fn_80252418(char*);                 // stop the sound
}
static inline float Fabs(float x) { return __builtin_fabsf(x); }
// Owns .rodata 0x8035BEF4-0x8035BF08 (0.4, 0.35, 0.001, 0, 0.9): the literals are used only here.
// Lid / door phase machine on the animation time (+0x8c of the model at +0x80): phase 1 plays forwards until 0.4
// and, exactly at 0.35, starts the sound and goes to phase 2; phase 3 waits for the time to settle at 0, stops the
// sound and resets the time (phase 4); phase 5 plays backwards from 0.4 with the sound and returns to phase 0 at 0.9.
extern "C" void fn_800B68E0(char* o)
{
    switch (F(S32, o, 0x898)) {
    case 1:
        if (!(F(F32, F(GP(char), o, 0x80), 0x8c) > 0.4f)) fn_8027734C(F(GP(char), o, 0x80), 1);
        if (F(F32, F(GP(char), o, 0x80), 0x8c) == 0.35f) {
            if (!fn_8025265C(o)) fn_802523D0(o);
            F(S32, o, 0x898) = 2;
        }
        break;
    case 3:
        if (!(Fabs(F(F32, F(GP(char), o, 0x80), 0x8c)) >= 0.001f)) {
            if (fn_8025265C(o)) fn_80252418(o);
            F(S32, o, 0x898) = 4;
            F(F32, F(GP(char), o, 0x80), 0x8c) = 0.0f;
        }
        break;
    case 5:
        if (!(F(F32, F(GP(char), o, 0x80), 0x8c) < 0.4f)) {
            fn_8027734C(F(GP(char), o, 0x80), 0);
            if (!fn_8025265C(o)) fn_802523D0(o);
        }
        if (!(F(F32, F(GP(char), o, 0x80), 0x8c) < 0.9f)) F(S32, o, 0x898) = 0;
        break;
    }
}
