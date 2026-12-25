// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=5 PPC_POKE=a1+0x410=5
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=7 PPC_POKE=a1+0x410=7 PPC_FEWVALS=3
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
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
extern "C" void fn_80207B1C(Dangle*, Actor*);
// The user lets go: it becomes the last user and the joints swing back to their rest values.
extern "C" void fn_800A53F4(Dangle* p, Actor* user)
{
    fn_80207B1C(p, user);
    if (user && user == p->user) {
        p->lastUser = user;
        p->user = 0;
        for (int i = 0; i < 2; i++) {
            Joint* j = &p->joints[i];
            for (int k = 0; k < 2; k++) {
                j->swingGoal[k] = j->swingRest[k];
                j->twistGoal[k] = j->twistRest[k];
            }
        }
    }
}
