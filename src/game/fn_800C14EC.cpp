// ppcdiff-run: --sane PPC_POKE=a1+0x870=1,a1+0x918=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x870=1,a1+0x918=0x42000000,a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x870=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0x92200000 PPC_RET=fn_800DA5B8=0x92300000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0x92200000,0x92300934=5 PPC_RET=fn_800DA5B8=0x92300000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0,0x92000918=0x43480000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0x92200000,0x92000918=0x41200000,0x92000910=0x42c80000,0x92000038=0 PPC_RET=fn_800DA5B8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0,0x92000918=0x41200000,0x92000910=0,0x92000038=0,0x92000850=0x41a00000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0x92200000,0x92000918=0x41200000,0x92000910=0,0x92000038=0,0x92000850=0x40000000 PPC_RET=fn_800DA5B8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x9210021c=0x3f800000,0x92000a7c=0,0x92000918=0x41200000,0x92000910=0,0x92000038=0,0x92000850=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=1,0x92000a7c=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000908=0x92100000,0x92000870=0,0x92000960=0,0x92000934=4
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
void fn_800B5820(Creature*, Vec3f*);
void fn_800DA1F0(void*, Creature*);               // group: release a member
Creature* fn_800DA5B8(void*, Creature*, int);    // group: a partner in the given phase
}
static inline void AddY(Vec3f& v, float y) { v.y += y; }
// Phase step of a creature's swipe attack. With +0x870 set and the target closer than 16 it switches to state 0x10
// (+0x944 = 3) at once. Otherwise, not while busy: phase 0 turns to the target point, raises +0x97c by 1, plays
// 0x900 (action 1, busy). Phase 1: a dead target plays 0xc00; a group partner in phase 5 is joined (state 0xa);
// a target beyond 150 or more than 5 above releases the group slot and returns to state 1; within reach +0x850 it
// attacks again (action 0); else it releases the slot and goes to state 7.
extern "C" void fn_800C14EC(Creature* p)
{
    if (p->m870 && !(p->dist >= 16.0f)) {
        p->event = 3;
        fn_800B65C8(p, 0x10);
        return;
    }
    if (p->running) return;
    switch (p->phase) {
    case 0: {
        p->aimYaw = p->yaw;
        p->aimPitch = 0.05f;
        p->turnOn = 1;
        p->aimOn = 1;
        PORT_TEMP0(Vec3f, v);
        v = p->goal;
        fn_800B5820(p, &v);
        AddY(p->grab, 1.0f);
        fn_8023B8C8(p, 0x900, 1, 0, 0);
        fn_800B6808(p, 1);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    }
    case 2: break;
    case 1: {
        if (!(p->target->m21c > 0.0f)) {
            fn_8023B8C8(p, 0xc00, 0, 0, 0);
            return;
        }
        Creature* m;
        if (p->group) m = fn_800DA5B8(p->group, p, 5);
        else m = 0;
        if (m && m->phase == 5) {
            p->partner = m;
            fn_800B65C8(p, 0xa);
            return;
        }
        if (p->dist > 150.0f || !(p->goal.y - p->pos.y <= 5.0f)) {
            if (p->group) fn_800DA1F0(p->group, p);
            fn_800B65C8(p, 1);
        } else if (!(p->dist > p->reach)) {
            fn_800B6808(p, 0);
        } else {
            if (p->group) fn_800DA1F0(p->group, p);
            fn_800B65C8(p, 7);
        }
        break;
    }
    }
}
