#include "port/types.h"
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Creature;
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x21c - 0x40]; F32 m21c; const Vec3f& Pos() const { return pos; } };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x10]; U32 flags; char track[4]; };
struct Hit { GP(Creature) from0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature {
    U32 type; char pad4[0x30]; Vec3f pos;  // +0x34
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
    char pad938[0x944 - 0x938]; GP(void) timerFx; // +0x944
    F32 baseY; GP(Creature) attacker; F32 stateTime;
    Vec3f effectPos; S32 running; F32 since, until;  // +0x954
    S32 held; S32 armed; U32 flags;        // +0x96c
    char pad978[0x984 - 0x978]; F32 goalYaw;
    char pad988[8]; GP(char) trail; char pad994[0xa20 - 0x994]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[0xc]; char ma84[0xac4 - 0xa84]; S32 mac4;
    int Is(const TypeId& t) const { return (type & t.mask) == t.value; }
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
struct Clock { char pad[0x20]; F32 time; };
extern "C" {
extern Clock gTime;                              // game clock
extern F32 lbl_803D527C[];                              // game time
extern TypeId kClass_Avatar[];                             // player type
void fn_8007B054(Creature*, Vec3f* pos, Creature* victim);
void CEnemy_SetState(Creature*, int);                       // set state
void fn_800B6808(Creature*, int);                       // set action
void fn_800CA9FC(Creature*, float, float, float, float);
void fn_800CAA10(Creature*, float, float);
void CMover_MoveForward(Creature*, float);
int CActor_StartAnimation(Creature*, int, int, int, int);         // play animation
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
void* ParticleEmitter_Create(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);
int ParticleEmitter_Kill(void*);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Enemy caught by a "MERV" charge: rises slowly (0.9 up, no gravity) inside the "MERVTimer" effect for 2 seconds with a body-type
// animation, hangs for 2 more, then the effect ends with "MERVExp", its attacker (+0xa38, when of type kClass_Avatar)
// is credited through fn_8007B054, and the enemy is finished (health 0, state 5, flag 2 of +0x974).
extern "C" void fn_800CAAE4(Creature* p)
{
    Vec3f v;
    p->held = 1;
    Zero(v);
    if (p->running) return;
    CMover_MoveForward(p, 0.0f);
    p->moveOn = 0;
    switch (p->phase) {
    case 0:
        switch (p->stance) {
        case 0: CActor_StartAnimation(p, 0x1e00, 0, 0, 0); break;
        case 2: CActor_StartAnimation(p, 0xa00, 0, 0, 0); break;
        case 3: CActor_StartAnimation(p, 0xf00, 0, 0, 0); break;
        case 5: CActor_StartAnimation(p, 0x1300, 0, 0, 0); break;
        }
        p->attacker = p->hit.from0;
        p->m500 = 0;
        p->model->flags &= ~0x10000000;
        SetY(v, 0.9f);
        p->m534 = 0.0f;
        p->vel = v;
        fn_800CA9FC(p, 0.05f, 0.15f, 0.4f, -0.4f);
        p->timerFx = ParticleEmitter_Create("MERVTimer", &p->pos, 0, 0, 0, 0, 0, 0, -1);
        p->until = lbl_803D527C[0] + 2.0f;
        fn_800B6808(p, 3);
        break;
    case 3: {
        fn_800CAA10(p, 0.2f, 0.2f);
        Clock* clock = &gTime;
        if (!(clock->time <= p->until)) {
            p->vel = v;
            p->until = clock->time + 2.0f;
            fn_800B6808(p, 1);
        }
        break;
    }
    case 1:
        fn_800CAA10(p, 0.2f, 0.2f);
        if (!(lbl_803D527C[0] <= p->until)) {
            if (p->timerFx) ParticleEmitter_Kill(p->timerFx);
            ParticleEffect_Spawn("MERVExp", &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            if (p->attacker->Is(kClass_Avatar[0])) fn_8007B054(p->attacker, &p->pos, p);
            fn_800B6808(p, 5);
        }
        break;
    case 5:
        p->health = 0.0f;
        p->held = 0;
        CEnemy_SetState(p, 5);
        p->flags |= 2;
        break;
    }
}
