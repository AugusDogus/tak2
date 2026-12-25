// ppcdiff-run: --sane PPC_POKE=a1+0x768=0x80000000
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0xc0000000,a1+0x410=0,a1+0x414=0 PPC_RET=fn_8028A868=0x92300000
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0xc0000000,a1+0x410=0,a1+0x414=0 PPC_RET=fn_8028A868=0
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0xc0000000,a1+0x410=1,a1+0x414=0
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0xc0000000,a1+0x410=0,a1+0x414=1
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0xc0000000,a1+0x764=0,a1+0x410=0,a1+0x414=0
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0x80000000 PPC_ARGS=f1=0.0
// ppcdiff-run: --sane PPC_POKE=a1+0x768=0x40000000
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
extern "C" {
extern F32 lbl_80405084;                 // spring stiffness (swing)
extern F32 lbl_80405088;                 // spring damping (swing)
extern F32 lbl_8040508C;                 // spring stiffness (twist)
extern F32 lbl_80405090;                 // spring damping (twist)
Vec3f* fn_8028A868(void);                // wind vector, if any
}
// Spring step over dt, only with flag 0x80000000 and a non-zero dt: each joint moves its swing and twist from the
// previous state towards the goals with two damped springs; the body's own sway uses the swing spring towards 0
// plus, with flag 0x40000000, a wind push of windScale * wind speed * 0.4 (not while held; without wind the scale
// is cleared).
extern "C" void fn_800A55DC(Dangle* p, float dt)
{
    if (p->flags >= 0 || dt == 0.0f)
        return;
    for (int i = 0; i < 2; i++) {
        Joint* j = &p->joints[i];
        for (int k = 0; k < 2; k++) {
            float spring = lbl_80405084 * (j->swingGoal[k] - j->oldSwing[k]);
            float damp = -lbl_80405088 * j->oldSwingVel[k];
            float acc = spring + damp;
            j->swingVel[k] = j->oldSwingVel[k] + acc * dt;
            j->swing[k] = j->oldSwing[k] + j->swingVel[k] * dt;
            spring = lbl_8040508C * (j->twistGoal[k] - j->oldTwist[k]);
            damp = -lbl_80405090 * j->oldTwistVel[k];
            acc = spring + damp;
            j->twistVel[k] = j->oldTwistVel[k] + acc * dt;
            j->twist[k] = j->oldTwist[k] + j->twistVel[k] * dt;
        }
    }
    float spring = lbl_80405084 * -p->oldSway;
    float damp = -lbl_80405088 * p->oldSwayVel;
    float wind = 0.0f;
    if ((p->flags & 0x40000000) && p->windScale != 0.0f && !p->user && !p->lastUser) {
        Vec3f* w = fn_8028A868();
        if (w) {
            Vec3f v(w->x, w->y, w->z);
            wind = p->windScale * v.Length() * 0.4f;
        } else
            p->windScale = 0.0f;
    }
    p->swayVel = p->oldSwayVel + (spring + damp + wind) * dt;
    p->sway = p->oldSway + p->swayVel * dt;
}
