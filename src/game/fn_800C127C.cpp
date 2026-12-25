// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1 PPC_FEWVALS=3 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x908=0x92100000,0x9210032c=0xb PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1 PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x908=0x92100000,0x9210032c=0xb
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x944=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=2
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
void fn_8010F408(Target*, Vec3f*, float);
void fn_8010F474(Target*, Vec3f*, float);
void fn_80115880(Target*, float);
int fn_801C0BFC(const char*, Vec3f*, int);       // sound at position
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float Y(const Vec3f& v) { return v.y; }
// Phase step of a creature's grab-and-throw state (not while +0x960 is set). Phase 0 arms it (hold values at
// +0xa24..+0xa34, 2 s time limit at +0x968, action 1). Phase 1 gives up (state 7) when the target distance +0x918
// exceeds reach +0x850 + 25 or the time is over; when the animation event +0x944 fires, the victim +0x908 is hurt
// (-0.1) and thrown: from the local point (-8, 1, 0) taken through the creature's matrix +0x40 plus the offset
// +0x90c, with launch calls of height +1 and 0.75; victim state 0xb becomes 0xc and, when the creature's +0x68
// exceeds 0.1, +0x534 is set to -9.
extern "C" void fn_800C127C(Creature* p)
{
    if (p->running) return;
    switch (p->phase) {
    case 2: break;
    case 0:
        p->turnOn = 1;
        p->event = 0;
        p->aimYaw = p->yaw;
        p->aimPitch = 0.0f;
        p->speed = 10.0f;
        p->aimOn = 1;
        p->until = lbl_803D527C[0] + 2.0f;
        p->mac4 = 1;
        fn_800B6808(p, 1);
        break;
    case 1:
        if (p->dist > p->reach + 25.0f || !(p->until >= lbl_803D527C[0])) {
            p->mac4 = 0;
            fn_800B65C8(p, 7);
        }
        if (p->event == 1) {
            Target* t = p->target;
            p->event = 0;
            fn_801C0BFC("octopus_hit_tak", &p->pos, 0);
            fn_80115880(t, -0.1f);
            PORT_TEMP0(Vec3f, v);
            Zero(v);
            v.x = -8.0f;
            SetY(v, 1.0f);
            v = v * p->rot;
            v = v + p->goal;
            fn_8010F408(t, &v, Y(v) + 1.0f);
            fn_8010F474(t, &v, 0.75f);
            if (t->m32c == 0xb) t->m32c = 0xc;
            if (!(p->vel.y <= 0.1f)) p->m534 = -9.0f;
        }
        break;
    }
}
