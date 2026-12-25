// ppcdiff-run: --sane PPC_POKE=a1+0x17c=1,a1+0x184=1
// ppcdiff-run: --sane PPC_POKE=a1+0x17c=1,a1+0x184=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x17c=1,a1+0x184=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x17c=0,a1+0x184=0
// ppcdiff-run: --sane PPC_POKE=a1+0x17c=1,a1+0x184=1 PPC_ARGS=f1=0.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x9200017c=1,0x92000184=1,0x920000f0=0x92100000,0x9210034c=0x92200000,0x92000180=0x3f800000,0x92200030=0x40000000,0x92000188=0x40400000,0x92200034=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,f1=0.5 PPC_POKE=0x9200017c=1,0x92000184=1,0x920000f0=0x92100000,0x9210034c=0x92200000,0x92000180=0x40400000,0x92200030=0x40000000,0x92000188=0x3f800000,0x92200034=0x40000000
#include "port/types.h"
#include "math/vec.h"
struct Tuning { char pad0[0x30]; F32 maxJump, maxDuck; char pad38[8]; F32 jumpForce, duckForce; };
struct Float {
    char pad[0x118];
    Vec3f force;
    char pad124[0x34c - 0x124];
    GP(Tuning) tuning;
    void AddImpulse(const Vec3f& v, float dt) { force += v * 0.03333f * (1.0f / dt); }
};
struct FloatState {
    GP(char) owner;
    char pad4[0xec];
    GP(Float) flt;
    char padf4[0x88];
    S32 jumping;
    F32 jumpTime;
    S32 ducking;
    F32 duckTime;
};
extern "C" {
void fn_801681B0(FloatState*, float dt);
void fn_80169998(FloatState*);
void fn_80169BB0(FloatState*);
}
// Frame step of the float-riding state before the common update: a held jump or duck is ended once its time has
// reached the tuning's limit, else the float is pushed down by the tuning's force. Skipped for a zero time step.
extern "C" void fn_8016A59C(FloatState* s, float dt)
{
    if (!(__builtin_fabsf(dt) < 1e-07f)) {
        if (s->jumping) {
            if (s->jumpTime >= s->flt->tuning->maxJump) fn_80169998(s);
            else s->flt->AddImpulse(Vec3f(0.0f, -s->flt->tuning->jumpForce, 0.0f), dt);
        }
        if (s->ducking) {
            if (s->duckTime >= s->flt->tuning->maxDuck) fn_80169BB0(s);
            else s->flt->AddImpulse(Vec3f(0.0f, -s->flt->tuning->duckForce, 0.0f), dt);
        }
    }
    fn_801681B0(s, dt);
}
