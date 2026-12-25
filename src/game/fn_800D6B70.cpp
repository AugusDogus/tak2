// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x884=0x42c80000 PPC_RETF=fn_801CDFCC=0.25
// ppcdiff-run: --sane PPC_POKE=a1+0x884=0x3a83126f
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern S32 lbl_80405F88;                 // random seed
void fn_800B5820(void*, Vec3f*);          // aim at a point
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in a range
}
struct Creature {
    char p0[0x34];
    Vec3f pos;              // +0x34
    char p40[0x884 - 0x40];
    F32 wanderRadius;       // +0x884
    F32 wanderSpeed;        // +0x888
    char p88c[0x984 - 0x88c];
    F32 heading;            // +0x984
    char p988[0xa20 - 0x988];
    S32 stopped;            // +0xa20
    S32 fa24;               // +0xa24
    S32 walking;            // +0xa28
    F32 moveSpeed;          // +0xa2c
    F32 moveHeading;        // +0xa30
    F32 turnRate;           // +0xa34
    char pa38[0xa90 - 0xa38];
    Vec3f wander;           // +0xa90
};
// Heads the creature (s) towards its wander target (+0xa90): the target is aimed at, and when it is closer than
// +0x884 the heading gets a random offset of up to pi * (1 - distance / +0x884). Movement: speed +0x888 at the
// heading +0x984 + offset, turn rate 0.1, walking (+0xa28), not stopped (+0xa20, +0xa24).
extern "C" void fn_800D6B70(Creature* s)
{
    Vec3f d = s->wander - s->pos;
    {
        Vec3f t = s->wander;
        fn_800B5820(s, &t);
    }
    float off = 0.0f;
    if (d.Length() < s->wanderRadius) {
        off = (s->wanderRadius - d.Length()) / s->wanderRadius;
        off = fn_801CDFCC(&lbl_80405F88, -off, off) * lbl_80406F68;
    }
    s->fa24 = 0;
    s->moveHeading = s->heading + off;
    s->turnRate = 0.1f;
    s->walking = 1;
    s->stopped = 0;
    s->moveSpeed = s->wanderSpeed;
}
