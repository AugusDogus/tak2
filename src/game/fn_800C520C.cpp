#include "port/types.h"
#include "math/vec.h"
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x21c - 0x40]; F32 m21c; const Vec3f& Pos() const { return pos; } };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x10]; U32 flags; char track[4]; };
struct TypeId { U32 bits, mask; };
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
extern "C" {
extern F32 lbl_803D527C[];                              // game time
extern TypeId kClass_Fighter[];
int CActor_StartAnimation(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void CEnemy_SetState(Creature*, int);                       // set state
void CEnemy_TurnToward(Creature*, Vec3f*);                    // turn to
void fn_800D0A18(Creature*, int, Vec3f*, Vec3f*);        // drop loot
int Sfx_Play3DAtPos(const char*, Vec3f*, int);              // sound at position
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
}
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline int IsType(const Attacker* a, const TypeId* t) { return (a->type & t->mask) == t->bits; }
// Small enemy hit reaction (same scheme as fn_800C563C). Special case: a hit of kind 6 by an object of type 0x29 whose
// model has flag 0x2000 kills it outright, with a sound and an effect at its marker.
extern "C" void fn_800C520C(Creature* p)
{
    Vec3f v;
    if (p->running) return;
    switch (p->phase) {
    case 0:
        if (p->hit.kind == 6 && p->hit.by && IsType(p->hit.by, kClass_Fighter) && p->hit.by->id == 0x29 &&
            (p->hit.by->model->flags & 0x2000)) {
            Sfx_Play3DAtPos("bamboo_gate_smash", &p->pos, 0);
            ParticleEffect_Spawn("BarrelExp", p->marker, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            CEnemy_SetState(p, 5);
            break;
        }
        if (p->hit.strength == 0) {
            fn_800B6808(p, 1);
            break;
        }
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
        if (!(p->health > 0.0f)) {
            CEnemy_SetState(p, 5);
        } else {
            {
                Vec3f src = p->hit.pos;
                CEnemy_TurnToward(p, &src);
            }
            CActor_StartAnimation(p, 0x700, 1, 0, 0);
            fn_800B6808(p, 1);
            v = p->Pos() - p->hit.pos;
            NormFast(v);
            v = v * 2.5f;
            if (p->hit.kind != 6 && p->hit.kind != 0x36) p->vel = v;
            p->running = 1;
            p->since = lbl_803D527C[0];
        }
        break;
    case 1:
        fn_800B6808(p, 5);
        break;
    case 5:
        if (p->m86c) CEnemy_SetState(p, 1);
        else CEnemy_SetState(p, 9);
        p->m24c = 0;
        break;
    }
}
