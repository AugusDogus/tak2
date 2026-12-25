// ppcdiff-run: --sane PPC_POKE=a1+0x934=0
// ppcdiff-run: --sane PPC_POKE=a1+0x934=2
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1 PPC_RET=fn_800D5BC8=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1 PPC_RET=fn_800D5BC8=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x41200000,a1+0x838=0x3f800000 PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x3f000000,a1+0x838=0x3f800000,a1+0x920=0x40000000 PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x3f000000,a1+0x838=0x3f800000,a1+0x920=0x3dcccccd PPC_RET=fn_800D5BC8=1
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x3f000000,a1+0x850=0x3f800000,a1+0x838=0x40000000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x41200000,a1+0x850=0x3f800000,a1+0x838=0x40000000 PPC_RET=fn_800D5BC8=0
// ppcdiff-run: --sane PPC_POKE=a1+0x934=1,a1+0x918=0x3fc00000,a1+0x850=0x3f800000,a1+0x838=0x40000000 PPC_RET=fn_800D5BC8=0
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
extern "C" {
extern F32 lbl_80406F88;                 // degrees -> radians
void fn_800B5820(Creature*, Vec3f*);
void fn_800B5F04(Creature*);
int fn_800D5BC8(Creature*, float);
void fn_801E8AE8(Creature*, float);
}
// Phase step of a creature's chase (always facing the target point +0x90c). Phase 0 sets speed 2.5, plays 0xb00
// and goes to action 1. Phase 1 keeps running; when blocked (fn_800D5BC8, 2.0) it stops: back to state 1 if the
// target is beyond +0x838, to state 2 if it is more than 30 degrees off (+0x920), else animation 0x100. Unblocked
// it attacks (state 3) within reach +0x850 and gives up (state 1) beyond +0x838.
extern "C" void fn_800BF710(Creature* p)
{
    Vec3f unused;
    PORT_TEMP0(Vec3f, v);
    v = p->goal;
    fn_800B5820(p, &v);
    switch (p->phase) {
    case 0:
        p->speed = 2.5f;
        fn_8023B8C8(p, 0xb00, 0, 0, 0);
        fn_800B6808(p, 1);
        break;
    case 1:
        p->aimYaw = p->goalYaw;
        p->aimPitch = 0.0f;
        p->turnOn = 1;
        p->aimOn = 1;
        if (fn_800D5BC8(p, 2.0f)) {
            if (!(p->dist <= p->giveUp)) {
                fn_800B65C8(p, 1);
            } else if (!(__builtin_fabsf(p->turn) <= lbl_80406F88 * 30.0f)) {
                fn_800B5F04(p);
                fn_800B65C8(p, 2);
            } else {
                fn_800B5F04(p);
                fn_8023B8C8(p, 0x100, 0, 0, 0);
            }
            p->moveOn = 0;
            fn_801E8AE8(p, 0.0f);
        } else if (!(p->dist > p->reach)) fn_800B65C8(p, 3);
        else if (!(p->dist <= p->giveUp)) fn_800B65C8(p, 1);
        break;
    }
}
