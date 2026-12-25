#include "port/types.h"
#include "math/vec.h"
struct Info { S16 id; U16 flags; };
struct Target { char pad0[0x34]; Vec3f pos; char pad40[0x40]; GP(Info) info; char pad84[0x21c - 0x84]; F32 m21c; const Vec3f& Pos() const { return pos; } };
struct Anim { char pad0[0xa]; S16 id; };
struct Model { char pad0[0xf0]; GP(Anim) anim; char padf4[0x14]; char track[4]; };
struct Hit { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos, from, dir; const Vec3f& Pos() const { return pos; } };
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
    U32 move; S32 state, prevState, m930, phase;   // +0x928
    char pad938[0x944 - 0x938]; S32 event; // +0x944
    char pad948[4]; S32 m94c; F32 stateTime;
    Vec3f effectPos; S32 running; F32 since, until;  // +0x954
    char pad96c[4]; S32 armed;             // +0x970
    char pad974[4]; Vec3f from;             // +0x978
    F32 goalYaw;
    char pad988[8]; GP(char) trail; char pad994[0xa20 - 0x994]; S32 moveOn, aimOn, turnOn; F32 speed, aimYaw, aimPitch;
    Hit hit;                               // +0xa38
    char pada78[0xc]; char ma84[0xac4 - 0xa84]; S32 mac4;
    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    void Stop() { vel = Vec3f(0.0f, 0.0f, 0.0f); }
    void SetVel(const Vec3f& v) { vel = v; }
};
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
extern "C" {
extern F32 lbl_803D527C[];                              // game time
int CActor_StartAnimation(Creature*, int, int, int, int);         // play animation
void fn_800B6808(Creature*, int);                       // set action
void CEnemy_SetState(Creature*, int);                       // set state
void CEnemy_TurnToward(Creature*, const Vec3f&);              // move to
void fn_800D0A18(Creature*, int, Vec3f*, Vec3f*);        // take damage
}
// Enemy takes a hit (third variant of fn_800C563C / fn_800C2154): flinch animations 0x400 / 0x1100 / 0x200, flat
// knock-back; in state 1 a second flinch (0x200 or 0x300 by the current animation) and a push away from o+0x978, also
// marking the hit as taken; state 5 recovers into state 1 or 3 depending on what hit it.
extern "C" void fn_800C4118(Creature* p)
{
    Vec3f v;
    if (p->running) return;
    switch (p->phase) {
    case 0:
        {
            PORT_TEMP(Vec3f, at)(p->hit.pos);
            CEnemy_TurnToward(p, at);
        }
        if (p->hit.strength == 0) {
            fn_800B6808(p, 1);
            break;
        }
        if (p->hit.type && p->hit.strength == 4) {
            CActor_StartAnimation(p, 0x400, 1, 0, 0);
            v = p->pos - p->hit.pos;
            NormFast(v);
            v = v * 5.0f;
            SetY(v, 0.0f);
            p->health = 0.0f;
            fn_800D0A18(p, 3, &p->hit.dir, &p->hit.from);
        } else if (p->hit.type && p->hit.mc && p->hit.strength == 1) {
            CActor_StartAnimation(p, 0x1100, 1, 0, 0);
            v = p->pos - p->hit.pos;
            NormFast(v);
            v = v * 5.0f;
            SetY(v, 0.0f);
            p->health -= 1.0f;
            fn_800D0A18(p, 2, &p->hit.dir, &p->hit.from);
        } else if (p->hit.type && p->hit.strength == 2) {
            CActor_StartAnimation(p, 0x1100, 1, 0, 0);
            v = p->pos - p->hit.pos;
            NormFast(v);
            v = v * 5.0f;
            SetY(v, 0.0f);
            p->health -= 1.0f;
            fn_800D0A18(p, 2, &p->hit.dir, &p->hit.from);
        } else if (p->hit.type && p->hit.m10) {
            CActor_StartAnimation(p, 0x200, 1, 0, 0);
            v = p->pos - p->hit.pos;
            NormFast(v);
            v = v * 4.0f;
            SetY(v, 0.0f);
            p->health -= 0.34f;
            fn_800D0A18(p, 1, &p->hit.dir, &p->hit.from);
        } else {
            p->health -= 0.34f;
            fn_800D0A18(p, 1, &p->hit.dir, &p->hit.from);
            fn_800B6808(p, 1);
            break;
        }
        if (p->health <= 0.0f) {
            CEnemy_SetState(p, 5);
            break;
        }
        p->aimYaw = p->goalYaw;
        p->aimPitch = 0.0f;
        p->turnOn = 1;
        p->aimOn = 1;
        if (p->hit.strength && p->hit.kind != 6 && p->hit.kind != 0x36) p->vel = v;
        fn_800B6808(p, 5);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    case 1:
        if (!(p->health > 0.0f)) {
            CEnemy_SetState(p, 5);
            break;
        }
        if (p->hit.type) {
            switch (p->move) {
            case 0x3e01:
                CActor_StartAnimation(p, 0x300, 1, 0, 0);
                break;
            case 0x3e02:
                CActor_StartAnimation(p, 0x200, 1, 0, 0);
                break;
            case 0x3e04:
                CActor_StartAnimation(p, 0x200, 1, 0, 0);
                break;
            default:
                CActor_StartAnimation(p, 0x300, 1, 0, 0);
                break;
            }
        } else {
            CActor_StartAnimation(p, 0x300, 1, 0, 0);
        }
        {
            PORT_TEMP(Vec3f, at)(p->hit.pos);
            CEnemy_TurnToward(p, at);
        }
        p->aimYaw = p->goalYaw;
        p->aimPitch = 0.0f;
        p->turnOn = 1;
        p->aimOn = 1;
        v = p->Pos() - p->from;
        NormFast(v);
        v = v * 2.5f;
        SetY(v, 0.0f);
        if (p->hit.strength && p->hit.kind != 6 && p->hit.kind != 0x36) p->vel = v;
        fn_800B6808(p, 5);
        p->running = 1;
        p->since = lbl_803D527C[0];
        break;
    case 5:
        p->m24c = 0;
        if (p->hit.kind == 0x36) {
            CEnemy_SetState(p, 1);
        } else {
            CEnemy_SetState(p, 3);
        }
        break;
    }
}
