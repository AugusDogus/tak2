// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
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
void fn_800B5820(Creature*, Vec3f*);
void fn_801E8AE8(Creature*, float);
unsigned fn_802AFFB4(char*);
}
// Thrown-object state machine (p+0x934: 0 launch toward p+0x90c, 1 fly, 5 settle); p+0x960 locks it.
extern "C" void fn_800BFC74(Creature* p)
{
    Vec3f to, dir;
    if (p->running) return;
    switch (p->phase) {
    case 0:
        fn_8023B8C8(p, 0x500, 1, 0, 0);
        to = p->Pos() - p->goal;
        to.Normalize();
        to = to * 10.0f;
        to = to + p->goal;
        {
            PORT_TEMP0(Vec3f, t);
            t = to;
            fn_800B5820(p, &t);
        }
        p->moveOn = 0;
        p->speed = 0.0f;
        fn_800B6808(p, 1);
        break;
    case 1:
        if (p->moveOn) {
            dir = p->Pos() - p->goal;
            dir.Normalize();
            dir = dir * 6.0f;
            p->gravityOff = 0;
            p->SetVel(dir);
        } else {
            p->gravityOff = 1;
            p->Stop();
            if (fn_802AFFB4(p->model->track) > 0x19) fn_800B6808(p, 5);
        }
        break;
    case 5:
        if (!(p->dist <= p->far)) {
            fn_801E8AE8(p, 0.0f);
            fn_8023B8C8(p, 0x600, 0, 0, 0);
            fn_800B65C8(p, 1);
        } else if (!(p->dist >= p->reach)) {
            fn_801E8AE8(p, 0.0f);
            fn_8023B8C8(p, 0x600, 0, 0, 0);
            fn_800B65C8(p, 3);
        } else {
            fn_800B6808(p, 0);
        }
        break;
    }
}
