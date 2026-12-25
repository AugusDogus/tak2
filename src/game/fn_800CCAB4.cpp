// ppcdiff-run: --sane PPC_POKE=a1+0x960=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x964=0xc61c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=1,a1+0x964=0x461c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00001500
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00001600
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000700,0x92000944=0x700,0x9200094c=0x92300000,0x92300080=0x92400000,0x924000f0=0x92500000,0x92500008=0x00000b00
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000960=0,0x92000934=1,0x92000080=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000700,0x92000944=0x800,0x9200094c=0x92300000,0x92300080=0x92400000,0x924000f0=0x92500000,0x92500008=0x00000c00
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=3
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
    char pad948[4]; GP(Creature) carrier; F32 stateTime;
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
extern F32 lbl_803D527C[];                              // game time
void fn_800B6808(Creature*, int);                       // set action
void fn_800B65C8(Creature*, int);                       // set state
void fn_800D7AF4(Creature*, float, float, float, float);
int fn_8023B8C8(Creature*, int, int, int, int);         // play animation
void fn_802B01AC(char*, float);
}
// Phase step of a carried creature (s; carrier +0x94c). Busy: after 6 s it returns to state 1. Phase 0 remembers
// its animation (+0x944) and goes to action 1. Phase 1: when animation 0x1500 / 0x1600 plays it is thrown (hit
// shape 0.5 / 0.1 / 0.5 / -100, gravity -9.81 in +0x534, action 5, busy, +0x830 = 1.2); otherwise the remembered
// animation is restarted if it changed and the model's blend (+0x80 -> +0x108) is 1 while the carrier plays 0xb00,
// else 0. Phase 5 widens the hit shape (0.8) and returns to state 1.
extern "C" void fn_800CCAB4(Creature* s)
{
    Creature* carrier = s->carrier;
    Vec3f grip;    // unused in the original too: it only shows in the frame size
    if (s->running) {
        if (!(lbl_803D527C[0] - s->since <= 6.0f)) fn_800B65C8(s, 1);
        return;
    }
    switch (s->phase) {
    case 0:
        s->event = s->model->anim->id;
        fn_800B6808(s, 1);
        break;
    case 1:
        if (s->model->anim->id == 0x1500 || s->model->anim->id == 0x1600) {
            fn_800D7AF4(s, 0.5f, 0.1f, 0.5f, -100.0f);
            s->m534 = -9.81f;
            fn_800B6808(s, 5);
            s->running = 1;
            s->health = 1.2f;
            s->since = lbl_803D527C[0];
        } else {
            if (s->model->anim->id != s->event) fn_8023B8C8(s, (U16)s->event, 1, 0, 0);
            if (carrier->model->anim->id == 0xb00) fn_802B01AC(s->model->track, 1.0f);
            else fn_802B01AC(s->model->track, 0.0f);
        }
        break;
    case 5:
        fn_800D7AF4(s, 0.5f, 0.8f, 0.5f, -100.0f);
        fn_800B65C8(s, 1);
        break;
    }
}
