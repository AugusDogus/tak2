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
int CActor_StartAnimation(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void CEnemy_SetState(Creature*, int);                       // set state
void CEnemy_TurnToward(Creature*, Vec3f*);                    // move to
void fn_800D0A18(Creature*, int, Vec3f*, Vec3f*);        // take damage
void SfxLoop_Stop(S32*);
int ParticleEmitter_Kill(void*);
}
// Phase step of a creature's hit state (not while +0x960 is set). Phase 0: move to the hit position +0xa54, play
// animation 0xf00, apply the hit (fn_800D0A18 with the two vectors +0xa6c/+0xa60), stop both sounds and the effect
// +0x8dc, set +0x534 to -9, then take health +0x830 off by the kind of hit (+0xa4c with the flags +0xa3c/+0xa44/
// +0xa48: kind 4 kills, 1 or 2 cost 1, a weak hit 0.34) and report it; with health left the creature flinches
// (action 1, busy since now), else it goes to state 5. Phase 1 sets action 5; phase 5 clears +0x24c/+0xac4 and
// returns to state 1.
extern "C" void fn_800C29E4(Creature* p)
{
    if (p->running) return;
    switch (p->phase) {
    case 0: {
        PORT_TEMP0(Vec3f, v);
        v = p->hit.pos;
        CEnemy_TurnToward(p, &v);
        CActor_StartAnimation(p, 0xf00, 1, 0, 0);
        fn_800D0A18(p, 1, &p->hit.dir, &p->hit.from);
        SfxLoop_Stop(&p->sound1);
        SfxLoop_Stop(&p->sound2);
        if (p->effect) {
            ParticleEmitter_Kill(p->effect);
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
                p->health -= 1.0f;
                fn_800D0A18(p, 1, &p->hit.dir, &p->hit.from);
            }
        }
        if (!(p->health > 0.0f)) {
            CEnemy_SetState(p, 5);
        } else {
            fn_800B6808(p, 1);
            p->running = 1;
            p->since = lbl_803D527C[0];
        }
        break;
    }
    case 1:
        fn_800B6808(p, 5);
        break;
    case 5:
        p->mac4 = 0;
        p->m24c = 0;
        CEnemy_SetState(p, 1);
        break;
    }
}
