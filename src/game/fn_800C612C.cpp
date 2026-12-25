#include "port/types.h"
#include "math/vec.h"
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x21c - 0x40]; F32 m21c; const Vec3f& Pos() const { return pos; } };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x10]; U32 flags; char track[4]; };
struct Attacker { U32 type; char pad4[0x80 - 4]; GP(Model) model; char pad84[0x1fc - 0x84]; S32 id; };
struct Hit { GP(Attacker) by; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; };
struct Creature {
    char pad0[0x34]; Vec3f pos;            // +0x34
    Mtx33 rot; Vec3f vel;                  // +0x64
    char pad70[0x10]; GP(Model) model;
    char pad84[0x15c - 0x84]; GP(Vec3f) marker;    // +0x15c
    char pad160[0x24c - 0x160]; S32 m24c, m250;
    char pad254[0x410 - 0x254]; S32 m410;
    char pad414[0x4b0 - 0x414]; S32 m4b0;
    char pad4b4[0x4f0 - 0x4b4]; S32 gravityOff;    // +0x4f0
    char pad4f4[0x534 - 0x4f4]; F32 gravity;
    char pad538[0x77c - 0x538]; S32 hold;  // +0x77c
    char pad780[0x824 - 0x780]; S32 stance;
    char pad828[8]; F32 health; F32 m834, giveUp, m83c, far;  // +0x830
    char pad844[0x86c - 0x844]; S32 m86c;
    char pad870[0x890 - 0x870]; F32 respawn;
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
    char pad96c[4]; S32 armed; U32 flags;  // +0x970
    char pad978[0x984 - 0x978]; F32 goalYaw;
    char pad988[0xa20 - 0x988]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[4]; GP(char) group;        // +0xa7c
    const Vec3f& Pos() const { return pos; }
    const Vec3f& Goal() const { return goal; }
    const Mtx33& Rot() const { return rot; }
    void SetVel(const Vec3f& v) { vel = v; }
};
struct Clock { char pad0[0x20]; F32 now; };
extern "C" {
extern F32 lbl_803D527C[];                              // game time
extern Clock gTime;                              // clock, now at +0x20
int CActor_StartAnimation(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
int fn_800D0928(Creature*);
void fn_800DA1F0(char*, Creature*);                     // leave group
int Sfx_Play3DAtPos(const char*, Vec3f*, int);              // sound at position
void CActor_MarkForDeath(Creature*, float);
int ParticleEmitter_Kill(void*);
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
// Stalker killed: leaves its group and is pushed 2.5 away from the goal; stance 3 falls (gravity, animation 0x400) and
// goes to phase 1, where it stops and bursts after 1.5 s (at once with flag 2).
extern "C" void fn_800C612C(Creature* p)
{
    Vec3f v;
    if (p->running) return;
    switch (p->phase) {
    case 0: {
        if (p->group) fn_800DA1F0(p->group, p);
        Clock* c = &gTime;
        p->respawn = c->now + 1.5f;
        v = p->Pos() - p->goal;
        NormFast(v);
        v = v * 2.5f;
        if (p->stance == 3) {
            if (p->effect) {
                ParticleEmitter_Kill(p->effect);
                p->effect = 0;
            }
            p->gravity = -9.8f;
            CActor_StartAnimation(p, 0x400, 1, 0, 0);
            fn_800B6808(p, 1);
            if (!(p->flags & 2)) {
                p->running = 1;
                p->since = c->now;
            }
        }
        p->vel = v;
        break;
    }
    case 1:
        Zero(v);
        p->vel = v;
        if (p->flags & 2) {
            Sfx_Play3DAtPos("stalker_explode", &p->pos, 0);
            ParticleEffect_Spawn("NMOctoDie", &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_800D0928(p);
            CActor_MarkForDeath(p, 0.0f);
        } else if (!(p->respawn >= lbl_803D527C[0])) {
            fn_800D0928(p);
            Sfx_Play3DAtPos("stalker_explode", &p->pos, 0);
            ParticleEffect_Spawn("NMOctoDie", &p->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            CActor_MarkForDeath(p, 0.0f);
        } else {
            Zero(v);
            p->vel = v;
        }
        break;
    }
}
