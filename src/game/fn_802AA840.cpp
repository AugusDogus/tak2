// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92300000 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92200000,0x92200038=1,0x92100030=0x92400000,0x92100008=0x01000000,0x92400004=0,0x92400000=5,0x92300000=8 PPC_RET=fn_802B0228=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92300000 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92200000,0x92200038=1,0x92100030=0x92400000,0x92100008=0x01000000,0x92400004=0,0x92400000=5,0x92300000=8 PPC_RET=fn_802B0228=0,fn_802B028C=1,fn_802AFFB4=7
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92300000 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92200000,0x92200038=1,0x92100030=0x92400000,0x92100008=0x01000000,0x92400004=0,0x92400000=5,0x92300000=8 PPC_RET=fn_802B0228=0,fn_802B028C=1,fn_802AFFB4=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92300000 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92200000,0x92200038=1,0x92100030=0x92400000,0x92100008=0x01000000,0x92400004=0,0x92400000=5,0x92300000=8 PPC_RET=fn_802B0228=0,fn_802B028C=0
// ppcdiff-run: PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct ThreadState { char pad[0x38]; S32 waiting; };
struct Thread { char pad[8]; S8 sp; char pad2[0x13]; GP(ThreadState) state; char pad3[0x10]; GP(S32) stack; };
struct AnimPlayer { char pad[0x14]; };
struct AnimScript { char pad[0xf0]; GP(Thread) threads[6]; AnimPlayer anims[1]; };
int fn_802B0228(AnimPlayer*);
int fn_802B028C(AnimPlayer*);
int fn_802AFFB4(AnimPlayer*);
}
extern "C" int fn_802AA840(AnimScript* s, int idx, S32* pc)
{
    Thread* t = s->threads[idx];
    int resumed = 0;
    if (t != 0 && t->state->waiting != 0) {
        resumed = 1;
        *pc += 4;
    }
    int channel = t->stack[t->sp];
    unsigned frame = t->stack[t->sp - 1];
    AnimPlayer* anim = &s->anims[channel];
    if (fn_802B0228(anim) != 0 || (fn_802B028C(anim) != 0 && (unsigned)fn_802AFFB4(anim) >= frame)) {
        t->sp -= 2;
        return 0;
    }
    *pc -= 4;
    if (resumed) *pc -= 4;
    return 1;
}
