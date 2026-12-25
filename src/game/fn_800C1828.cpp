// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x0a000000,a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x0b000000,a1+0x960=0,a1+0x934=1,a1+0x908=0x92200000,0x9220021c=0
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x09000000,a1+0x960=0,a1+0x934=1,a1+0x908=0x92200000,0x9220021c=0x3f800000,a1+0x918=0x3f800000,a1+0x850=0x40000000
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x01000000,a1+0x960=0,a1+0x934=1,a1+0x908=0x92200000,0x9220021c=0x3f800000,a1+0x918=0x40000000,a1+0x850=0x3f800000
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x0a000000,a1+0x960=1
// ppcdiff-run: --sane PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,0x9210000a=0x0a000000,a1+0x960=0,a1+0x934=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x908=0x92200000
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=a1+0x80=0x92000000,0x920000f0=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x908=0x92200000
#include "port/types.h"
#include "math/vec.h"
struct Target { char pad0[0x21c]; F32 m21c; };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x14]; char track[4]; };
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature {
    char pad0[0x34]; Vec3f pos;            // +0x34
    Mtx33 rot; Vec3f vel;    // +0x64
    char pad70[0x10]; GP(Model) model;
    char pad84[0x24c - 0x84]; S32 m24c;
    char pad250[0x410 - 0x250]; S32 m410;
    char pad414[0x4b0 - 0x414]; S32 m4b0;
    char pad4b4[0x4f0 - 0x4b4]; S32 gravityOff;   // +0x4f0
    char pad4f4[0x534 - 0x4f4]; F32 m534;
    char pad538[0x77c - 0x538]; S32 hold;  // +0x77c
    char pad780[0x824 - 0x780]; S32 stance;
    char pad828[8]; F32 health; F32 m834, giveUp, m83c, far;  // +0x830
    char pad844[0x850 - 0x844]; F32 reach; // +0x850
    char pad854[0x868 - 0x854]; S32 m868;
    char pad86c[0x890 - 0x86c]; F32 respawn;
    char pad894[0x8dc - 0x894]; GP(void) effect;   // +0x8dc
    char pad8e0[8]; S32 sound1, sound2;    // +0x8e8
    char pad8f0[0x908 - 0x8f0]; GP(Target) target;
    Vec3f goal;                            // +0x90c
    F32 dist;                              // +0x918
    F32 yaw, turn;                         // +0x91c
    char pad924[4]; S32 state, prevState, m930, phase;   // +0x928
    char pad938[0x944 - 0x938]; S32 event; // +0x944
    char pad948[4]; S32 m94c; F32 stateTime;
    Vec3f effectPos; S32 running; F32 since, until;  // +0x954
    char pad96c[4]; S32 armed;             // +0x970
    char pad974[0x984 - 0x974]; F32 goalYaw;
    char pad988[0xa20 - 0x988]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[0xc]; char ma84[0xac4 - 0xa84]; S32 mac4;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
extern F32 lbl_803D527C[];                              // frame time
int fn_8023B8C8(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void fn_800B65C8(Creature*, int);                       // set state
}
// Hit reaction of the player: the attack kind (+0xa of the model's +0xf0 record) picks the reaction animation set
// (+0x77c: 0x14 for 0xa00, 0 for 0xb00, 0xd otherwise). While no reaction runs (+0x960) and the hit phase (+0x934)
// is 0, animation 0x800 starts with the aim values and action 1; in phase 1 a target (+0x908) without health
// resets to state 1, otherwise the aim is re-armed and either action 0 or (when +0x918 exceeds +0x850) state 7 follows.
extern "C" void fn_800C1828(Creature* p)
{
    switch (p->model->anim->id) {
    case 0x900: p->hold = 0xd; break;
    case 0xa00: p->hold = 0x14; break;
    case 0xb00: p->hold = 0; break;
    default: p->hold = 0xd; break;
    }
    if (p->running) return;
    switch (p->phase) {
    case 2: break;
    case 0:
        p->aimYaw = p->yaw;
        p->aimPitch = 0.0f;
        p->turnOn = 1;
        fn_8023B8C8(p, 0x800, 1, 0, 0);
        fn_800B6808(p, 1);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    case 1:
        if (!(p->target->m21c > 0.0f)) {
            fn_800B65C8(p, 1);
            break;
        }
        p->aimYaw = p->yaw;
        p->aimPitch = 0.0f;
        p->turnOn = 1;
        p->aimOn = 1;
        if (!(p->dist > p->reach)) fn_800B6808(p, 0);
        else fn_800B65C8(p, 7);
        break;
    }
}
