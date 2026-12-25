#include "port/types.h"
#include "math/vec.h"
struct Creature;
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x21c - 0x40]; F32 m21c; char pad220[0x32c - 0x220]; S32 m32c; const Vec3f& Pos() const { return pos; } };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x10]; U32 flags; char track[4]; };
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature {
    char pad0[0x34]; Vec3f pos;            // +0x34
    Mtx33 rot; Vec3f vel;                  // +0x40, +0x64
    char pad70[0x10]; GP(Model) model;     // +0x80
    char pad84[0x24c - 0x84]; S32 m24c, m250;
    char pad254[0x534 - 0x254]; F32 m534;
    char pad538[0x77c - 0x538]; S32 hold;  // +0x77c
    char pad780[0x824 - 0x780]; S32 stance;
    char pad828[8]; F32 health; F32 m834, giveUp, m83c, far;  // +0x830
    char pad844[0x850 - 0x844]; F32 reach; // +0x850
    char pad854[0x868 - 0x854]; S32 m868, m86c, m870;
    char pad874[0x898 - 0x874]; S32 m898; char pad89c[0x8dc - 0x89c]; GP(void) effect;   // +0x8dc
    char pad8e0[0x908 - 0x8e0]; GP(Target) target;
    Vec3f goal;                            // +0x90c
    F32 dist;                              // +0x918
    F32 yaw, turn;                         // +0x91c
    char pad924[4]; S32 state, prevState, m930, phase;   // +0x928
    char pad938[0x944 - 0x938]; S32 event; // +0x944
    F32 volume; GP(Creature) partner; F32 stateTime;     // +0x948
    Vec3f effectPos; S32 running; F32 since, until;      // +0x954
    char pad96c[4]; S32 armed; char pad974[4];           // +0x970
    Vec3f grab; F32 goalYaw, goalTurn, goalDistSq;       // +0x978
    GP(char) trail; char pad994[0xa20 - 0x994]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[4]; GP(void) group; char pada80[4]; Vec3f home, startPos;   // +0xa7c, +0xa84, +0xa90
    char pada9c[0xac4 - 0xa9c]; S32 mac4;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    const Vec3f& Goal() const { return goal; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
extern "C" {
extern F32 lbl_803D5278[], lbl_803D527C[], lbl_803D5280[];   // frame time, game times
int CActor_StartAnimation(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void CEnemy_SetState(Creature*, int);                       // set state
}
extern "C" {
void CEnemy_TurnToward(Creature*, Vec3f*);              // face a point
void fn_800B6A34(Creature*, int);
int fn_800D5BC8(Creature*, float);
int fn_800D829C(void*, Creature*, int);
int fn_800DA1A0(void*, Creature*, Vec3f*);
void CMover_MoveForward(Creature*, float);
void* ParticleEmitter_Create(const char*, Vec3f*, int, int, int, int, int, int, int);   // looping effect
int ParticleEmitter_Kill(void*);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Stalker charge state: faces its group slot (o+0xa7c; state 8 when the group refuses) or, within 1 of it or without a
// group, the target point o+0x90c. Action 0 winds up (animation 0x800); action 1 runs (0x900 with a trailing effect,
// or 0x100 standing when fn_800D5BC8 says so), switches gait by distance (o+0x918 against 6.5^2), attacks inside
// o+0x850 (animation 0xa00, state 3) and gives up beyond 110 (state 1, position saved at o+0xa90).
extern "C" void fn_800BEAEC(Creature* p)
{
    PORT_TEMP(Vec3f, t)(0.0f, 0.0f, 0.0f);
    if (p->running) return;
    if (p->group) {
        if (!fn_800D829C(p->group, p, 1)) {
            CEnemy_SetState(p, 8);
            return;
        }
        fn_800DA1A0(p->group, p, &t);
    } else {
        t = p->goal;
    }
    if (!(LenSq(p->Pos() - t) > 1.0f)) t = p->goal;
    {
        PORT_TEMP(Vec3f, v)(t);
        CEnemy_TurnToward(p, &v);
    }
    switch (p->phase) {
    case 2: break;
    case 0:
        p->aimYaw = p->goalYaw;
        p->aimPitch = __builtin_fabsf(p->goalTurn) * 0.125f;
        p->turnOn = 1;
        CActor_StartAnimation(p, 0x800, 0, 0, 0);
        fn_800B6808(p, 1);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    case 1:
        p->turnOn = 1;
        p->aimYaw = p->goalYaw;
        p->aimPitch = 0.0f;
        p->speed = 1.0f;
        p->aimOn = 1;
        if (!fn_800D5BC8(p, 1.0f)) {
            if (!p->effect) p->effect = ParticleEmitter_Create("NMStalkerMove", &p->pos, 0, 0, 0, 0, 0, 0, -1);
            CActor_StartAnimation(p, 0x900, 0, 0, 0);
        } else {
            if (p->effect) {
                ParticleEmitter_Kill(p->effect);
                p->effect = 0;
            }
            CActor_StartAnimation(p, 0x100, 0, 0, 0);
            CMover_MoveForward(p, 0.0f);
        }
        if (!(p->dist >= 42.25f)) {
            if (!(p->dist <= p->reach)) {
                if (p->m898 == 0) fn_800B6A34(p, 2);
            }
        } else if (p->m898 == 2) {
            fn_800B6A34(p, 0);
        }
        if (!(p->dist > p->reach)) {
            if (p->effect) {
                ParticleEmitter_Kill(p->effect);
                p->effect = 0;
            }
            CActor_StartAnimation(p, 0xa00, 0, 0, 0);
            CEnemy_SetState(p, 3);
        } else if (!(p->dist <= 110.0f)) {
            p->startPos = p->pos;
            CEnemy_SetState(p, 1);
        }
        break;
    }
}
