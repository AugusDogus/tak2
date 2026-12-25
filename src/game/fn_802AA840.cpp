// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct ThreadState { char pad[0x38]; S32 waiting; };
struct Thread { char pad[8]; S8 sp; char pad2[0x13]; GP(ThreadState) state; char pad3[0x10]; GP(S32) stack; };
struct AnimPlayer { char pad[0x14]; };
struct AnimScript { char pad[0xf0]; GP(Thread) threads[6]; AnimPlayer anims[1]; };
int Animation__IsFinished(AnimPlayer*);
int Animation__TryLoop(AnimPlayer*);
int fn_802AFFB4(AnimPlayer*);
}
extern "C" int AnimScript__OpWaitAnimFrameOnChannel(AnimScript* s, int idx, S32* pc)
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
    if (Animation__IsFinished(anim) != 0 || (Animation__TryLoop(anim) != 0 && (unsigned)fn_802AFFB4(anim) >= frame)) {
        t->sp -= 2;
        return 0;
    }
    *pc -= 4;
    if (resumed) *pc -= 4;
    return 1;
}
