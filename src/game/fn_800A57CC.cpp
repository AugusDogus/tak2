#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Sound {
    char pad[0xc];
    VS1(a)
    virtual void Play(const char* name);                 // +0x10
    VS1(b)
    virtual void PlayAt(const char* name, const Vec3f& off);   // +0x20
    VS3(c)
    virtual int Playing(const char* name);               // +0x40
};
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
    char p0[0x34];
    Vec3f pos;
    char p40[0xa8 - 0x40];
    GP(Sound) sound;
    char pac[0x40c - 0xac];
    F32 t;
    GP(Actor) user;
    GP(Actor) lastUser;
    char p418[0x448 - 0x418];
    Joint joints[2];
    F32 sway, swayVel, oldSway, oldSwayVel;
    char p578[0x764 - 0x578];
    F32 windScale;
    U32 active : 1, windy : 1, rest : 30;
    int Side() { return t <= 0.5f; }
    const Vec3f& Pos() const { return pos; }
    void SetActive(int v) { active = v; }
};
extern "C" {
void fn_800A3A40(Dangle*);
void fn_800A447C(Dangle*, Joint*, int);
void DebugPrintf(const char*, ...);            // debug print
}
// After a spring step over dt (only while active): a fast twisting joint starts the creak sound unless one of the
// three creaks already plays (at the user when there is one). Then both joints are updated on their two sides; when
// nobody holds the prop and a joint is at rest, it is snapped to its rest values and the prop goes to sleep.
extern "C" void fn_800A57CC(Dangle* p, float dt)
{
    if (!p->active || dt == 0.0f)
        return;
    Joint* far = &p->joints[p->Side()];
    if (!(__builtin_fabsf(far->twistVel[0]) <= 2.5f)) {
        if (!p->sound->Playing("bridge_creak1") && !p->sound->Playing("bridge_creak2") && !p->sound->Playing("bridge_creak3")) {
            DebugPrintf("Playing Sound: ");
            if (p->user)
                p->sound->PlayAt("bridge_creak", p->user->pos - p->Pos());
            else
                p->sound->Play("bridge_creak");
        }
    }
    for (int i = 0; i <= 1; i++) {
        Joint* j = &p->joints[i];
        int k;
        for (k = 0; k <= 1; k++)
            fn_800A447C(p, j, k);
        if (!p->user && !(__builtin_fabsf(j->swing[0] - j->swingRest[0]) >= 0.001f)
            && !(__builtin_fabsf(j->swingVel[0]) >= 0.001f)
            && !(__builtin_fabsf(j->twist[0] - j->twistRest[0]) >= 0.001f)
            && !(__builtin_fabsf(j->twistVel[0]) >= 0.001f)
            && !(__builtin_fabsf(j->swing[1] - j->swingRest[1]) >= 0.001f)
            && !(__builtin_fabsf(j->swingVel[1]) >= 0.001f)
            && !(__builtin_fabsf(j->twist[1] - j->twistRest[1]) >= 0.001f)
            && !(__builtin_fabsf(j->twistVel[1]) >= 0.001f)
            && !(__builtin_fabsf(p->sway) >= 0.001f)
            && !(__builtin_fabsf(p->swayVel) >= 0.001f)) {
            for (k = 0; k <= 1; k++) {
                j->swing[k] = j->swingRest[k];
                j->swingGoal[k] = j->swingRest[k];
                j->swingVel[k] = 0.0f;
                j->twist[k] = j->twistRest[k];
                j->twistGoal[k] = j->twistRest[k];
                j->twistVel[k] = 0.0f;
            }
            p->sway = 0.0f;
            p->swayVel = 0.0f;
            p->t = 0.0f;
            fn_800A3A40(p);
            p->lastUser = 0;
            p->SetActive(0);
        }
    }
}
