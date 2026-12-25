// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=4,a1+0xa3c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=4,a1+0xa3c=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa4c=1,a1+0xa3c=1,a1+0xa44=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_CMPVALS=1 PPC_FEWVALS=3
// ppcdiff-sweep: poke=a1+0x934 PPC_POKE=a1+0x960=0 PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x21c - 0x40]; F32 m21c; const Vec3f& Pos() const { return pos; } };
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
    char pad988[8]; GP(char) trail; char pad994[0xa20 - 0x994]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[0xc]; char ma84[0xac4 - 0xa84]; S32 mac4;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
extern F32 lbl_803D5278[], lbl_803D527C[], lbl_803D5280[];   // frame time, game times
int fn_8023B8C8(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void fn_800B65C8(Creature*, int);                       // set state
void fn_800B5820(Creature*, const Vec3f&);                    // move to
void fn_800D0A18(Creature*, int, Vec3f*, Vec3f*);        // take damage
int fn_80294BF0(void*);
int fn_80287308(char*);
void fn_801E8AE8(Creature*, float);
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Bouncing-object state machine (+0x934: 0 start, 3 land, 5 wait); once +0x960 is set only the slide-out of the
// velocity at +0x64 (state 3) is run.
extern "C" void fn_800C2C54(Creature* p)
{
    Vec3f v(0.0f, 0.0f, 0.0f);
    p->moveOn = 0;
    if (p->running) {
        if (p->phase != 3) return;
        v = p->vel;
        SetY(v, 0.0f);
        float k = lbl_803D5278[0] * 8.0f;
        v.Normalize();
        v = p->vel - v * k;
        if (p->event == 0) SetY(v, Y(p->vel) - lbl_803D5278[0]);
        else if (p->event == 1) SetY(v, Y(p->vel) - lbl_803D5278[0] * -2.0f);
        p->vel = v;
        return;
    }
    switch (p->phase) {
    case 0: {
        fn_800B5820(p, Vec3f(p->hit.pos));
        if (p->effect) fn_80294BF0(p->effect);
        if (p->trail) fn_80287308(p->trail);
        p->aimYaw = p->goalYaw;
        p->aimPitch = 0.25f;
        p->turnOn = 1;
        p->aimOn = 1;
        fn_8023B8C8(p, 0x300, 1, 0, 0);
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
            p->vel = v;
            fn_800B65C8(p, 5);
        } else {
            v = p->Pos() - p->target->Pos();
            if (!(Y(v) >= 0.2f)) p->event = 0; else p->event = 1;
            SetY(v, 0.0f);
            v.Normalize();
            v *= 8.0f;
            if (p->event == 0) SetY(v, 2.0f);
            else if (p->event == 1) SetY(v, -3.0f);
            p->vel = v;
            fn_800B6808(p, 3);
            p->running = 1;
            p->since = lbl_803D527C[0];
        }
        break;
    }
    case 3:
        p->m24c = 0;
        p->vel = v;
        fn_801E8AE8(p, 0.0f);
        p->until = lbl_803D5280[0] + 1.0f;
        fn_800B6808(p, 5);
        break;
    case 5:
        if (!(p->until <= lbl_803D5280[0])) fn_800B65C8(p, 1);
        break;
    }
}
