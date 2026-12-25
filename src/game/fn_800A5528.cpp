// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x768=-1,a1+0x410=0,a1+0x414=0x92100000,a1+0x418=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x768=-1,a1+0x410=0,a1+0x414=0,a1+0x418=0x92200000
#include "port/types.h"
#include "math/vec.h"
// One end of a dangling prop. Every F32 pair holds the values of the two sides.
struct Joint {
    Vec3f a, b, c, d;
    F32 swingRest[2], twistRest[2];
    F32 swing[2], swingVel[2], twist[2], twistVel[2];
    F32 swingGoal[2], twistGoal[2];
    F32 oldSwing[2], oldSwingVel[2], oldTwist[2], oldTwistVel[2];
};
struct Actor { char p0[0x34]; Vec3f pos; };
struct Dangle {
    char p0[0x410];
    GP(Actor) user;
    GP(Actor) lastUser;
    char p418[0x448 - 0x418];
    Joint joints[2];
    F32 sway, swayVel, oldSway, oldSwayVel;
    char p578[0x764 - 0x578];
    F32 windScale;
    S32 flags;
};
extern "C" void fn_800A4D44(Dangle*, Vec3f*);
extern "C" void fn_800A4A98(Dangle*, Vec3f*);
// Start of a spring step (flag 0x80000000): saves the state and sets the goals from the user, or the last one.
extern "C" void fn_800A5528(Dangle* p)
{
    if (p->flags < 0) {
        for (int i = 0; i < 2; i++) {
            Joint* j = &p->joints[i];
            for (int k = 0; k < 2; k++) {
                j->oldSwing[k] = j->swing[k];
                j->oldSwingVel[k] = j->swingVel[k];
                j->oldTwist[k] = j->twist[k];
                j->oldTwistVel[k] = j->twistVel[k];
            }
        }
        p->oldSway = p->sway;
        p->oldSwayVel = p->swayVel;
        if (p->user)
            fn_800A4D44(p, &p->user->pos);
        else if (p->lastUser)
            fn_800A4A98(p, &p->lastUser->pos);
    }
}
