// ppcdiff-run: PPC_POKE=a1+0x960=1,a1+0x970=1,a1+0x944=1
// ppcdiff-run: PPC_POKE=a1+0x960=1,a1+0x970=0,a1+0x944=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000b00
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000700
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000700
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x80=0x92100000,0x921000f0=0x92200000,0x92200008=0x00000b00
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3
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
struct Node { char pad0[0xde]; U8 index; };
extern "C" {
void fn_800939F8(Creature*, int);
void fn_800B5820(Creature*, Vec3f*);
void fn_800B5F04(Creature*);
void fn_800D31D8(Creature*, Vec3f*, float, float);
int fn_801C0BFC(const char*, Vec3f*, int);      // sound at position
Node* fn_8023B9F8(Creature*, const char*);       // find node
Vec3f fn_8023BE98(Creature*, int);               // node position
}
// Phase step of a creature's pounce attack. While busy (+0x960): the hit test runs when armed (+0x970) and the
// animation event +0x944 plays the attack sound. Otherwise phase 0 starts the jump (animation 0xc00 after 0xb00,
// else 0x800; action 1), phase 1 moves to the landing point +0x90c and plays 0x900 (action 5), phase 5 either
// plays the recover animation 0x700 or, when that has been playing, makes a shock wave 0.25 below the named node
// (radius 2.5, 1.5) and goes to state 0xf. Each step marks the creature busy since now.
extern "C" void fn_800C1974(Creature* p)
{
    if (p->running) {
        if (p->armed) fn_800939F8(p, 1);
        if (p->event == 1) {
            p->event = 0;
            fn_801C0BFC("warrior_mace_hit", &p->pos, 0);
        }
        return;
    }
    switch (p->phase) {
    case 0:
        p->event = 0;
        p->armed = 0;
        if (p->model->anim->id == 0xb00) fn_8023B8C8(p, 0xc00, 1, 0, 0);
        else fn_8023B8C8(p, 0x800, 1, 0, 0);
        fn_800B6808(p, 1);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    case 1: {
        PORT_TEMP0(Vec3f, v);
    v = p->goal;
        fn_800B5820(p, &v);
        p->aimYaw = p->goalYaw;
        p->aimPitch = 0.2f;
        p->turnOn = 1;
        fn_8023B8C8(p, 0x900, 0, 0, 0);
        fn_800B6808(p, 5);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    }
    case 5:
        if (p->model->anim->id == 0x700) {
            Vec3f v;
            v = fn_8023BE98(p, fn_8023B9F8(p, "club3")->index);
            Vec3f& r = v;
            r.y -= 0.25f;
            fn_800B5F04(p);
            fn_800D31D8(p, &v, 2.5f, 1.5f);
            fn_800B65C8(p, 0xf);
            p->running = 1;
            p->since = lbl_803D527C[0];
        } else {
            fn_8023B8C8(p, 0x700, 0, 0, 0);
            p->aimYaw = p->yaw;
            p->aimPitch = 0.25f;
            p->turnOn = 1;
            p->aimOn = 1;
            p->running = 1;
            p->since = lbl_803D527C[0];
        }
        break;
    }
}
