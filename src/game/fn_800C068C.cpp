// ppcdiff-run: PPC_POKE=a1+0x960=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=0,0x92000918=0x40a00000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=0,0x92000918=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=0,0x920008dc=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1,0x9210021c=0,0x92000918=0x40000000,0x92000850=0x41200000,0x92300008=0x00000600,0x92000898=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1,0x9210021c=0,0x92000918=0x40000000,0x92000850=0x41200000,0x92300008=0x00000500,0x92000898=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1,0x9210021c=0x3f800000,0x92000918=0x40000000,0x92000850=0x41200000,0x92300008=0x00000600,0x92000898=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1,0x9210021c=0x3f800000,0x92000918=0x43480000,0x92000850=0x41200000,0x92300008=0x00000600,0x92000898=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1,0x9210021c=0x3f800000,0x92000918=0x42c80000,0x92000850=0x41200000,0x92300008=0x00000100,0x92000898=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=5,0x9210021c=0,0x92000918=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=5,0x9210021c=0x3f800000,0x92000918=0x43480000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=5,0x9210021c=0x3f800000,0x92000918=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=5 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000908=0x92100000,0x92000080=0x92200000,0x922000f0=0x92300000,0x92000934=3
#include "port/types.h"
#include "math/vec.h"
struct Creature;
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x21c - 0x40]; F32 m21c; char pad220[0x32c - 0x220]; S32 m32c; const Vec3f& Pos() const { return pos; } };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x10]; U32 flags; char track[4]; };
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature {
    char pad0[0x34]; Vec3f pos;            // +0x34
    Mtx33 rot; Vec3f vel;                  // +0x40, +0x64
    char pad70[0x10]; GP(Model) model;     // +0x80
    char pad84[0x24c - 0x84]; S32 m24c, m250;
    char pad254[0x534 - 0x254]; F32 m534;
    char pad538[0x77c - 0x538]; S32 hold;  // +0x77c
    char pad780[0x824 - 0x780]; S32 stance;
    char pad828[8]; F32 health; F32 m834, giveUp, m83c, far;  // +0x830
    char pad844[0x850 - 0x844]; F32 reach; // +0x850
    char pad854[0x868 - 0x854]; S32 m868, m86c, m870;
    char pad874[0x898 - 0x874]; S32 m898; char pad89c[0x8dc - 0x89c]; GP(void) effect;   // +0x8dc
    char pad8e0[0x908 - 0x8e0]; GP(Target) target;
    Vec3f goal;                            // +0x90c
    F32 dist;                              // +0x918
    F32 yaw, turn;                         // +0x91c
    char pad924[4]; S32 state, prevState, m930, phase;   // +0x928
    char pad938[0x944 - 0x938]; S32 event; // +0x944
    F32 volume; GP(Creature) partner; F32 stateTime;     // +0x948
    Vec3f effectPos; S32 running; F32 since, until;      // +0x954
    char pad96c[4]; S32 armed; char pad974[4];           // +0x970
    Vec3f grab; F32 goalYaw, goalTurn, goalDistSq;       // +0x978
    GP(char) trail; char pad994[0xa20 - 0x994]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[4]; GP(void) group; char pada80[4]; Vec3f home, startPos;   // +0xa7c, +0xa84, +0xa90
    char pada9c[0xac4 - 0xa9c]; S32 mac4;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    const Vec3f& Goal() const { return goal; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
extern F32 lbl_803D5278[], lbl_803D527C[], lbl_803D5280[];   // frame time, game times
int fn_8023B8C8(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void fn_800B65C8(Creature*, int);                       // set state
}
extern "C" {
int fn_800939CC(Creature*, int);
void fn_800B5FAC(Creature*);
void fn_800B6A34(Creature*, int);
int fn_80294BF0(void*);
}
// Phase step of a creature's melee attack (not while busy). Phase 0: the effect +0x8dc is stopped, turn values
// set, and by the target distance +0x918 either the far swing (0x500, damage kind 1) or the near one (0x600, kind
// 0xd with the hit shape 0x19) starts; action 1, busy. Phase 1: with the target dead (health <= 0) it wraps up
// (action 5); in reach it attacks again (action 0); otherwise it goes back to chasing (state 1 beyond 150, else 7);
// the near swing keeps it busy. Phase 5 plays 0xc00 and, while the target lives, returns to chasing.
extern "C" void fn_800C068C(Creature* p)
{
    if (p->running) return;
    switch (p->phase) {
    case 0:
        if (p->effect) {
            fn_80294BF0(p->effect);
            p->effect = 0;
        }
        p->aimPitch = 0.05f;
        p->aimYaw = p->yaw;
        p->turnOn = 1;
        p->aimOn = 1;
        if (!(p->dist <= 4.0f)) {
            p->hold = 1;
            fn_8023B8C8(p, 0x500, 1, 0, 0);
        } else {
            p->hold = 0xd;
            fn_800939CC(p, 0x19);
            fn_8023B8C8(p, 0x600, 1, 0, 0);
        }
        fn_800B6808(p, 1);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    case 1:
        p->aimYaw = p->yaw;
        p->aimPitch = 0.05f;
        p->turnOn = 1;
        p->aimOn = 1;
        fn_800B5FAC(p);
        if (!(p->target->m21c > 0.0f)) {
            if (p->m898) fn_800B6A34(p, 0);
            fn_800B6808(p, 5);
        } else if (!(p->dist > p->reach)) {
            fn_800B6808(p, 0);
            break;
        } else if (!(p->dist <= 150.0f)) {
            fn_800B65C8(p, 1);
        } else {
            fn_800B65C8(p, 7);
        }
        if (p->model->anim->id == 0x600) {
            p->running = 1;
            p->since = lbl_803D527C[0];
        }
        break;
    case 5:
        fn_8023B8C8(p, 0xc00, 0, 0, 0);
        if (!(p->target->m21c <= 0.0f)) {
            if (!(p->dist <= 150.0f)) fn_800B65C8(p, 1);
            else fn_800B65C8(p, 7);
        }
        break;
    }
}
