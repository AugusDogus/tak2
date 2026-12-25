// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=0,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=0,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=4,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=4,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=1,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=2,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=2,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=3,a1+0xa3c=0,a1+0xa44=0,a1+0xa48=0,a1+0x830=0x3e800000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x40a00000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=0,a1+0xa48=1,a1+0x830=0x3e800000
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=1
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=5
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x8dc=0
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
void fn_800D0A18(Creature*, int, Vec3f*, Vec3f*);     // take damage
void fn_801C0E70(S32*);
int fn_80294BF0(void*);
}
// Variant of fn_800C29E4 (hit state of another creature kind): no repositioning or initial hit report; animation
// 0xd00; an ordinary hit costs 0.34 of the health (+0x830), a strong one (kind 1 with +0xa44, or kind 2) costs 1,
// kind 4 kills.
extern "C" void fn_800C32EC(Creature* p)
{
    if (p->running) return;
    switch (p->phase) {
    case 0:
        fn_8023B8C8(p, 0xd00, 1, 0, 0);
        fn_801C0E70(&p->sound1);
        fn_801C0E70(&p->sound2);
        if (p->effect) {
            fn_80294BF0(p->effect);
            p->effect = 0;
        }
        p->m534 = -9.0f;
        if (p->hit.strength) {
            if (p->hit.type && p->hit.strength == 4) {
                p->health = 0.0f;
                fn_800D0A18(p, 3, &p->hit.dir, &p->hit.from);
            } else if (p->hit.type && p->hit.mc && p->hit.strength == 1) {
                p->health -= 1.0f;
                fn_800D0A18(p, 2, &p->hit.dir, &p->hit.from);
            } else if (p->hit.type && p->hit.strength == 2) {
                p->health -= 1.0f;
                fn_800D0A18(p, 2, &p->hit.dir, &p->hit.from);
            } else if (p->hit.type && p->hit.m10) {
                p->health -= 0.34f;
                fn_800D0A18(p, 1, &p->hit.dir, &p->hit.from);
            } else {
                p->health -= 0.34f;
                fn_800D0A18(p, 1, &p->hit.dir, &p->hit.from);
            }
        }
        if (!(p->health > 0.0f)) {
            fn_800B65C8(p, 5);
        } else {
            fn_800B6808(p, 1);
            p->running = 1;
            p->since = lbl_803D527C[0];
        }
        break;
    case 1:
        fn_800B6808(p, 5);
        break;
    case 5:
        p->mac4 = 0;
        p->m24c = 0;
        fn_800B65C8(p, 1);
        break;
    }
}
