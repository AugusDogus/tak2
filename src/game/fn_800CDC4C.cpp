// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000a00
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000b00
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000900
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000c00
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000100
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x98c=0x3f800000,a1+0x850=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x98c=0x41800000,a1+0x850=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x98c=0x3f800000,a1+0x850=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x98c=0x41800000,a1+0x850=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=3
#include "port/types.h"
#include "math/vec.h"
struct Anim { char p0[0xa]; S16 id; };
struct Model {
    char p0[0xf0];
    GP(Anim) anim;          // +0xf0
    char p1[0x108 - 0xf4];
    char player[4];         // +0x108
};
struct Creature {
    char p0[0x34];
    Vec3f pos;              // +0x34
    char p1[0x80 - 0x40];
    GP(Model) model;        // +0x80
    char p2[0x77c - 0x84];
    S32 damage;             // +0x77c
    char p3[0x850 - 0x780];
    F32 reach;              // +0x850
    char p4[0x934 - 0x854];
    S32 phase;              // +0x934
    char p5[0x944 - 0x938];
    S32 step;               // +0x944
    char p6[0x94c - 0x948];
    GP(Creature) target;    // +0x94c
    char p7[0x960 - 0x950];
    S32 busy;               // +0x960
    F32 busySince;          // +0x964
    char p8[0x984 - 0x968];
    F32 heading;            // +0x984
    char p9[0x98c - 0x988];
    F32 dist;               // +0x98c
    char pa[0xa20 - 0x990];
    S32 moveOn, turnOn, headingOn;   // +0xa20
    F32 speed, wantHeading, turnTime;    // +0xa2c
};
extern "C" {
extern F32 lbl_803D527C[];               // game time
void fn_800B5820(Creature*, Vec3f*);      // face a point
void fn_800B6808(Creature*, int);         // set action
void fn_801E8AE8(Creature*, float);
int fn_8023B8C8(Creature*, int, int, int, int);   // play animation
}
// Phase step of a creature's charge attack. The damage kind +0x77c follows the current animation (0xa00 -> 0x14,
// 0xb00 -> 0, else 0xd). Not while busy (+0x960): phase 0 faces the target (+0x94c) and sets action 1; phase 1
// first plays the wind-up 0x200, then runs at the target at speed 4.83 until the distance +0x98c is within reach
// +0x850 (stop, action 5); phase 5 keeps facing and either restarts (action 0) when the target is beyond reach + 1.5
// or plays the strike 0x800 and becomes busy.
extern "C" void fn_800CDC4C(Creature* s)
{
    switch (s->model->anim->id) {
    case 0xa00: s->damage = 0x14; break;
    case 0xb00: s->damage = 0; break;
    case 0x900: s->damage = 0xd; break;
    default: s->damage = 0xd; break;
    }
    if (s->busy) return;
    switch (s->phase) {
    case 0: {
        s->step = 0;
        Vec3f p = s->target->pos;
        fn_800B5820(s, &p);
        fn_800B6808(s, 1);
        break;
    }
    case 1:
        if (!s->step) {
            s->headingOn = 1;
            s->turnOn = 1;
            s->wantHeading = s->heading;
            s->turnTime = 0.25f;
            fn_8023B8C8(s, 0x200, 1, 0, 0);
            s->step = 1;
        } else {
            Vec3f p = s->target->pos;
            fn_800B5820(s, &p);
            s->speed = 4.83f;
            s->wantHeading = s->heading;
            s->moveOn = 1;
            s->headingOn = 1;
            s->turnOn = 1;
            s->turnTime = 0.0f;
            if (s->dist <= s->reach) {
                s->moveOn = 0;
                fn_801E8AE8(s, 0.0f);
                fn_800B6808(s, 5);
                s->step = 2;
            }
        }
        break;
    case 5: {
        Vec3f p = s->target->pos;
        fn_800B5820(s, &p);
        s->wantHeading = s->heading;
        s->turnTime = 0.0f;
        s->headingOn = 1;
        s->turnOn = 1;
        if (!(s->dist <= s->reach + 1.5f)) {
            fn_800B6808(s, 0);
        } else {
            fn_8023B8C8(s, 0x800, 1, 0, 0);
            s->busy = 1;
            s->busySince = lbl_803D527C[0];
        }
        break;
    }
    }
}
