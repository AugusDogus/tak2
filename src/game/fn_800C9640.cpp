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
    F32 baseY; GP(Creature) ally; F32 stateTime;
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
struct Clock { char pad[0x20]; F32 time; };
extern "C" {
extern F32 lbl_80406F68;                                // pi
extern Clock gTime;                              // game clock
void fn_800B5FD8(Creature*);
void CEnemy_SetState(Creature*, int);                       // set state
void fn_800B6808(Creature*, int);                       // set action
float atan2f(float, float);                        // atan2
int CActor_StartAnimation(Creature*, int, int, int, int);         // play animation
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
// Enemy state 12 (a shaman, body type 2, acting on the ally +0x94c): phase 0 turns to the ally and, unless the ally
// is another shaman that was served less than a second ago (+0x950), plays the cast animation (with its effect
// for cast kinds 0 and 3, +0x944); phase 1 applies the cast (kind 0: fn_800B5FD8 on the ally, kind 3: ally to state
// 6); phase 5 returns a shaman to state 1. Phases 0 and 1 wait for the animation (+0x960).
extern "C" void fn_800C9640(Creature* p)
{
    if (p->running) return;
    switch (p->phase) {
    case 0: {
        if (p->stance != 2) return;
        Creature* t = p->ally;
        Vec3f d;
        d = t->Pos() - p->Pos();
        p->aimYaw = Yaw(d);
        p->turnOn = 1;
        p->aimOn = 1;
        p->aimPitch = 0.0f;
        if (t->stance == 2 && p->stateTime + 1.0f > gTime.time) return;
        CActor_StartAnimation(p, 0x800, 1, 0, 0);
        switch (p->event) {
        case 3: ParticleEffect_Spawn("WoodyResDR_Spell", &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0); break;
        case 0: ParticleEffect_Spawn("WoodyResDR_Spell", &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0); break;
        }
        fn_800B6808(p, 1);
        p->running = 1;
        p->since = gTime.time;
        break;
    }
    case 1:
        switch (p->event) {
        case 3: CEnemy_SetState(p->ally, 6); break;
        case 0: fn_800B5FD8(p->ally); break;
        }
        fn_800B6808(p, 5);
        p->running = 1;
        p->since = gTime.time;
        break;
    case 5:
        if (p->stance == 2) CEnemy_SetState(p, 1);
        break;
    }
}
