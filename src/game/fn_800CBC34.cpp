// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=1,a1+0x944=0,a1+0x948=0x41200000,a1+0x38=0x40000000,a1+0x918=0x41200000,a1+0x500=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=1,a1+0x934=0,a1+0x944=1,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x3f800000,a1+0x500=0
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=0,a1+0x944=0,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=1,a1+0x934=2,a1+0x944=1,a1+0x948=0x3f800000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=1
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=2,a1+0x944=0,a1+0x948=0x3f800000,a1+0x38=0x41a00000,a1+0x918=0x3f800000,a1+0x500=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x3f800000,a1+0x500=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=0,a1+0x944=1,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=1
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=0,a1+0x944=1,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=1
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=1,a1+0x944=0,a1+0x948=0x3f800000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=0
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=1,a1+0x934=5,a1+0x944=0,a1+0x948=0x41200000,a1+0x38=0x40000000,a1+0x918=0x3f800000,a1+0x500=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=2,a1+0x944=1,a1+0x948=0x3f800000,a1+0x38=0x40000000,a1+0x918=0x3f800000,a1+0x500=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=0,a1+0x944=0,a1+0x948=0x3f800000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=1,a1+0x944=0,a1+0x948=0x3f800000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=0,a1+0x944=0,a1+0x948=0x3f800000,a1+0x38=0x40000000,a1+0x918=0x3f800000,a1+0x500=1
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=5,a1+0x944=1,a1+0x948=0x41200000,a1+0x38=0x40000000,a1+0x918=0x41200000,a1+0x500=1
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=1,a1+0x944=0,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x3f800000,a1+0x500=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=0,a1+0x944=0,a1+0x948=0x3f800000,a1+0x38=0x40000000,a1+0x918=0x3f800000,a1+0x500=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=0,a1+0x944=0,a1+0x948=0x41200000,a1+0x38=0x40000000,a1+0x918=0x41200000,a1+0x500=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=5,a1+0x944=1,a1+0x948=0x3f800000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x948=0x41200000,a1+0x38=0x40000000,a1+0x918=0x41200000,a1+0x500=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=0,a1+0x944=0,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=0
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=0,a1+0x944=1,a1+0x948=0x3f800000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=0
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=5,a1+0x944=1,a1+0x948=0x41200000,a1+0x38=0x40000000,a1+0x918=0x41200000,a1+0x500=0
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=1,a1+0x944=1,a1+0x948=0x3f800000,a1+0x38=0x40000000,a1+0x918=0x3f800000,a1+0x500=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=5,a1+0x944=0,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x3f800000,a1+0x500=0
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=5,a1+0x944=1,a1+0x948=0x41200000,a1+0x38=0x40000000,a1+0x918=0x3f800000,a1+0x500=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=1,a1+0x934=1,a1+0x944=1,a1+0x948=0x41200000,a1+0x38=0x40000000,a1+0x918=0x41200000,a1+0x500=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=5,a1+0x944=0,a1+0x948=0x3f800000,a1+0x38=0x40000000,a1+0x918=0x41200000,a1+0x500=0
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=5,a1+0x944=1,a1+0x948=0x3f800000,a1+0x38=0x41a00000,a1+0x918=0x3f800000,a1+0x500=0
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=1,a1+0x934=5,a1+0x944=1,a1+0x948=0x3f800000,a1+0x38=0x40000000,a1+0x918=0x3f800000,a1+0x500=0
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=1,a1+0x934=5,a1+0x944=0,a1+0x948=0x3f800000,a1+0x38=0x40000000,a1+0x918=0x41200000,a1+0x500=1
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=1,a1+0x944=0,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x3f800000,a1+0x500=1
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=1,a1+0x934=5,a1+0x944=1,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=1
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=5,a1+0x944=0,a1+0x948=0x41200000,a1+0x38=0x40000000,a1+0x918=0x3f800000,a1+0x500=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=0x803D527C=0x41200000,a1+0x960=0,a1+0x934=5,a1+0x944=0,a1+0x948=0x41200000,a1+0x38=0x41a00000,a1+0x918=0x41200000,a1+0x500=0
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
    F32 baseY; S32 m94c; F32 stateTime;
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
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Enemy "leap over" state: phase 0 faces the target and plays the take-off animation; phase 1 first launches at 20
// along its own up axis without gravity, tops out 5 above the start height (+0x948), and chases the target at
// speed 6 until it is within 2; phase 5 turns gravity back on and keeps chasing until landed (+0x500), then
// returns to state 1.
extern "C" void fn_800CBC34(Creature* p)
{
    Vec3f v;
    if (p->running) return;
    switch (p->phase) {
    case 0:
        p->turnOn = 1;
        p->event = 0;
        p->baseY = p->pos.y;
        p->aimYaw = p->yaw;
        p->aimOn = 1;
        p->aimPitch = 0.0f;
        fn_8023B8C8(p, 0x300, 1, 0, 0);
        fn_800B6808(p, 1);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    case 1:
        if (p->event == 0) {
            Zero(v);
            SetY(v, 20.0f);
            p->event = 1;
            p->m534 = 0.0f;
            v = v * p->Rot();
            p->vel = v;
            break;
        }
        if (!(Y(p->pos) < p->baseY + 5.0f)) {
            SetY(p->pos, p->baseY + 5.0f);
            Zero(v);
            p->vel = v;
        }
        if (!(p->dist <= 2.0f)) {
            p->turnOn = 1;
            p->aimOn = 1;
            p->aimYaw = p->yaw;
            p->aimPitch = 0.0f;
            p->moveOn = 1;
            p->speed = 6.0f;
        } else {
            p->event = 0;
            fn_800B6808(p, 5);
        }
        break;
    case 5:
        if (p->event == 0) {
            p->event = 1;
            p->m534 = -9.81f;
            break;
        }
        if (p->m500) {
            fn_800B65C8(p, 1);
            p->running = 1;
            p->since = lbl_803D527C[0];
        } else {
            p->turnOn = 1;
            p->aimOn = 1;
            p->aimYaw = p->yaw;
            p->aimPitch = 0.0f;
            p->moveOn = 1;
            p->speed = 6.0f;
        }
        break;
    }
}
