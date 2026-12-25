// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=5,a1+0x944=0,a1+0x538=0,a1+0x918=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=0,a1+0x944=0,a1+0x538=0,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=5,a1+0x824=0,a1+0x944=0,a1+0x538=1,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=0,a1+0x944=1,a1+0x538=1,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=1,a1+0x824=0,a1+0x944=0,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=3,a1+0x944=1,a1+0x538=0,a1+0x918=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=3,a1+0x944=0,a1+0x538=0,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=5,a1+0x824=3,a1+0x944=0,a1+0x538=1,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=5,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=0,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=0,a1+0x944=1,a1+0x538=1,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=0,a1+0x944=1,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=3,a1+0x944=1,a1+0x538=1,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=3,a1+0x944=1,a1+0x538=1,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=1,a1+0x824=5,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=3,a1+0x944=1,a1+0x538=1,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=0,a1+0x944=0,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=5,a1+0x944=1,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=5,a1+0x944=0,a1+0x538=1,a1+0x918=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=1,a1+0x824=5,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=5,a1+0x944=0,a1+0x538=1,a1+0x918=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=3,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=3,a1+0x944=1,a1+0x538=1,a1+0x918=0x40000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=5,a1+0x824=5,a1+0x944=1,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=2,a1+0x824=3,a1+0x944=0,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=1,a1+0x824=0,a1+0x944=1,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=5,a1+0x944=1,a1+0x538=1,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=2,a1+0x824=3,a1+0x944=0,a1+0x538=0,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=1,a1+0x934=5,a1+0x824=3,a1+0x944=0,a1+0x538=0,a1+0x918=0x40000000
// ppcdiff-run: PPC_POKE=a1+0x80=0x92100000,a1+0x960=0,a1+0x934=1,a1+0x824=0,a1+0x944=0,a1+0x538=1,a1+0x918=0x41200000 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,a1+0x824=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,a1+0x824=0
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,a1+0x824=5 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x80=0x92100000,a1+0x824=5
// ppcdiff-plain: off in phase 0 the original passes an uninitialised register as the animation id for body types other than 0 and 5; the steered runs keep phase 0 to those two types
#include "port/types.h"
#include "math/vec.h"
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x21c - 0x40]; F32 m21c; const Vec3f& Pos() const { return pos; } };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x10]; U32 flags; char track[4]; };
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature {
    char pad0[0x34]; Vec3f pos;            // +0x34
    Mtx33 rot; Vec3f vel;    // +0x64
    char pad70[0x10]; GP(Model) model;
    char pad84[0x24c - 0x84]; S32 m24c;
    char pad250[0x410 - 0x250]; S32 m410;
    char pad414[0x4b0 - 0x414]; S32 m4b0;
    char pad4b4[0x4f0 - 0x4b4]; S32 gravityOff;   // +0x4f0
    char pad4f4[0x500 - 0x4f4]; S32 m500; char pad504[0x534 - 0x504]; F32 m534;
    S32 chargeHit; char pad53c[0x77c - 0x53c]; S32 hold;  // +0x77c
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
    char pad988[8]; GP(char) trail; char pad994[0xa20 - 0x994]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[0xc]; char ma84[0xac4 - 0xa84]; S32 mac4;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
extern F32 lbl_803D527C[];                              // game time
int fn_8023B8C8(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void fn_800B65C8(Creature*, int);                       // set state
int fn_801C0BD0(const char*, Creature*, float, float, int);   // sound on an object
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Enemy state 14 (charge, body types 0 and 5): phase 0 starts the charge sound and animation (0xb00 / 0xd00) facing
// +0x91c; phase 1 waits for the charge to connect (+0x538), then, once it is released or the target is within 5,
// stops, flags the model (0x10000000) and plays the recover animation; phase 5 stops and returns to state 1.
// For other body types the original leaves the phase-0 animation id uninitialised.
extern "C" void fn_800CA758(Creature* p)
{
    Vec3f v;
    Vec3f dir;    // unused, only shows in the frame size
    int anim;
    if (p->running) return;
    if (!(p->turn >= 1.5f)) {
        switch (p->stance) {
        case 0: anim = 0xb00; break;
        case 5: anim = 0xd00; break;
        }
    } else {
        switch (p->stance) {
        case 0: anim = 0xb00; break;
        case 5: anim = 0xd00; break;
        }
    }
    switch (p->phase) {
    case 0:
        if (p->stance == 0) fn_801C0BD0("Grunt_Grapnel", p, 1.0f, 1.0f, 0);
        else if (p->stance == 5) fn_801C0BD0("Imp_Grapnel", p, 1.0f, 1.0f, 0);
        p->aimYaw = p->yaw;
        p->aimPitch = 0.0f;
        p->turnOn = 1;
        p->aimOn = 1;
        fn_8023B8C8(p, anim, 1, 0, 0);
        fn_800B6808(p, 1);
        p->until = lbl_803D527C[0];
        p->event = 0;
        break;
    case 1:
        if (p->event == 0) {
            if (p->chargeHit) p->event = 1;
            break;
        }
        if (!(p->dist >= 5.0f)) p->chargeHit = 0;
        if (p->chargeHit) break;
        Zero(v);
        p->vel = v;
        p->m500 = 1;
        p->model->flags |= 0x10000000;
        if (p->stance == 0) fn_8023B8C8(p, 0x1900, 0, 0, 0);
        if (p->stance == 5) fn_8023B8C8(p, 0xe00, 0, 0, 0);
        fn_800B6808(p, 5);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    case 5:
        Zero(v);
        p->vel = v;
        fn_800B65C8(p, 1);
        break;
    }
}
