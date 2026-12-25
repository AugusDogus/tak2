// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x4a000000
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=1,a1+0x934=3
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=1,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=3
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=5,a1+0x968=0xc61c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=5,a1+0x968=0x461c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=5 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=4 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x918=0x40000000,a1+0x960=0,a1+0x934=2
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
void fn_800D7AF4(Creature*, float, float, float, float);
void fn_802066D8(Creature*, float);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float Y(const Vec3f& v) { return v.y; }
// Phase step of a creature's hop: a target beyond 10^6 (squared) sends it back to state 1. While busy in phase 3
// it falls (vertical speed reduced by 30 per second, no horizontal motion). Otherwise: phase 0 crouches (0x800,
// action 1, busy), phase 1 launches with vertical speed 16 (action 3, busy), phase 3 lands (look limits reset,
// velocity zeroed, action 5, 1 s timer on the camera clock), phase 5 returns to state 2 when the timer is over.
extern "C" void fn_800C1D88(Creature* p)
{
    if (!(p->dist <= 1000000.0f)) {
        fn_800B65C8(p, 1);
        return;
    }
    if (p->running) {
        if (p->phase == 3) {
            Vec3f v;
            float y = Y(p->vel) - lbl_803D5278[0] * 30.0f;
            Zero(v);
            SetY(v, y);
            p->vel = v;
        }
        return;
    }
    switch (p->phase) {
    case 0:
        fn_802066D8(p, 0.0f);
        fn_8023B8C8(p, 0x800, 1, 0, 0);
        fn_800B6808(p, 1);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    case 1: {
        Vec3f v;
        Zero(v);
        SetY(v, 16.0f);
        p->vel = v;
        fn_800B6808(p, 3);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    }
    case 3:
        fn_800D7AF4(p, 1.0f, 1.0f, 1.0f, -100.0f);
        p->vel = Vec3f(0.0f, 0.0f, 0.0f);
        fn_800B6808(p, 5);
        p->until = lbl_803D5280[0] + 1.0f;
        break;
    case 5:
        if (!(p->until >= lbl_803D5280[0])) fn_800B65C8(p, 2);
        break;
    }
}
