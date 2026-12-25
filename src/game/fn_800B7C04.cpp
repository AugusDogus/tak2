#include "port/types.h"
#include "math/vec.h"
struct Effect; struct Creature;
extern "C" int ParticleEmitter_Kill(Effect*);     // stop an effect
struct AnimState { char p0[0xa]; S16 id; };
struct Model { U16 f0; U16 flags; char p4[0xf0 - 4]; GP(AnimState) st; };
struct Group;
struct Blast { S32 kind; S32 f4; Vec3f pos; F32 nearRange; F32 range; F32 strength; };
struct HitRecord { S32 m0; S32 type; S32 m8, mc, m10; S32 strength; S32 kind; Vec3f pos; };
struct Creature {
    char p0[0x34]; Vec3f pos; char p40[0x24]; Vec3f vel;   // +0x64
    char p70[0x10]; GP(Model) model;
    char p84[0x824 - 0x84]; S32 stance; char p828[8]; F32 health;      // +0x830
    char p834[0x878 - 0x834]; S32 f878;
    char p87c[0x898 - 0x87c]; S32 carry;
    char p89c[0x8dc - 0x89c]; GP(Effect) effect; GP(Effect) effect2; char p8e4[4]; S32 sound;
    char p8ec[0x920 - 0x8ec]; F32 bearing;
    char p924[4]; S32 state;
    char p92c[0x960 - 0x92c]; S32 busy; F32 busyStart;
    char p968[0xa20 - 0x968]; S32 moveOn; S32 aimOn; S32 turnOn; F32 speed; F32 aimYaw; F32 aimPitch;
    HitRecord hit;                                          // +0xa38
    char pa60[0xa7c - 0xa60]; GP(Group) group;
    const Vec3f& Pos() const { return pos; }
    void Damage(float d) { health -= d; }
    int Stance() { return stance; }
    int State() { return state; }
    int Anim() { return model->st->id; }
    void StopEffect() { if (effect != 0) { ParticleEmitter_Kill(effect); effect = 0; } }
    void StopEffect2() { if (effect2 != 0) { ParticleEmitter_Kill(effect2); effect2 = 0; } }
};
struct Clock { char p0[0x1c]; F32 dt; F32 time; F32 real; };
struct Level { S32 f0; S32 id; };
struct World { char p0[0x3a0]; GP(Level) level; };
extern "C" {
extern GP(World) gWorld;
extern Clock gTime;               // game time at +0x20
extern char gEvents[];              // message hub
extern F32 lbl_80406F68, lbl_80406F70;   // pi, half pi
void CEnemy_SetState(Creature*, int);        // set state
int ts_GetCurrentScript(Model*, int);            // current animation id
int CActor_StartAnimation(Creature*, int, int, int, int);   // play animation
void CEventDispatcher_Send(void*, int, void*, void*, int);
void fn_800B6A34(Creature*, int);
void SfxLoop_Stop(S32*);
int fn_800B6218(Creature*);
void fn_800B607C(Creature*);
void CMover_MoveForward(Creature*, float);
void fn_800DA1F0(Group*, Creature*);
float atan2f(float, float);         // atan2f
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
static inline void Normalize(Vec3f& v)
{
    float l = v.Ref().Length();
    v *= 1.0f / l;
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Reaction of an actor to a hit (hit: kind +0, position +8, near/far radii +0x14/+0x18, push +0x1c): decides from
// the actor's stance (+0x824), state (+0x928) and distance whether to ignore it, switch state, or knock the actor
// back (velocity at +0x64, state 5 when the health is spent). Returns 0 when the hit is too far away, 1 otherwise.
extern "C" int fn_800B7C04(Creature* self, Blast* hit)
{
    Vec3f d;
    d = self->Pos() - hit->pos;
    float len = d.Ref().Length();
    if (self->stance == 4 && self->state == 0x10) return 1;
    if (gWorld->level->id == 0xa && self->stance == 1 && hit->kind == 1 && !(len >= hit->range * 2.0f)) {
        self->health = 0.0f;
        CEnemy_SetState(self, 5);
        return 1;
    }
    if (self->stance == 9 && (S16)ts_GetCurrentScript(self->model, 0) == 0x1200) self->StopEffect();
    if (hit->kind == 3 && (self->stance == 4 || self->stance == 0xa)) return 1;
    if (!(len <= hit->range * 2.0f)) return 0;
    switch (self->state) {
    case 5:
    case 6:
        return 1;
    case 0x1a:
        self->StopEffect();
    case 0xd:
    case 0x1e:
        self->StopEffect2();
        break;
    case 0x1c:
        CActor_StartAnimation(self, 0x2100, 0, 0, 0);
        return 0;
    }
    if (self->state == 0x12) CEventDispatcher_Send(gEvents, 0x800d2, 0, self, 0);
    if (self->f878 != 0 && self->carry != 0) {
        if (self->stance != 9) self->f878 = 0;
        fn_800B6A34(self, 0);
        SfxLoop_Stop(&self->sound);
        if (self->stance == 3 || self->Stance() == 4 || self->stance == 0xa || self->Stance() == 9) CEnemy_SetState(self, 0xd);
        return 1;
    }
    switch (self->stance) {
    case 0:
        if (self->state == 0x10 || self->State() == 0x11) return 1;
        break;
    case 1:
        if (__builtin_fabsf(self->bearing) < lbl_80406F70) return 1;
        if (self->Anim() == 0x1400 || self->Anim() == 0x1500) return 1;
        break;
    case 7:
    case 8:
        return 1;
    }
    if (self->stance == 2 && (self->model->flags & 1)) return 1;
    if (fn_800B6218(self)) fn_800B607C(self);
    if (self->busy != 0) self->busy = 0;
    if (!(len > hit->nearRange)) {
        Normalize(d);
        d = d * 4.0f;
        if (self->stance == 0 || self->stance == 2 || self->stance == 5) SetY(d, 6.0f);
        else SetY(d, 0.0f);
        self->Damage(hit->strength * 2.0f);
    } else {
        Normalize(d);
        d = d * 2.0f;
        if (self->stance == 0 || self->stance == 2 || self->stance == 5) SetY(d, 3.0f);
        else SetY(d, 0.0f);
        self->Damage(hit->strength);
    }
    CMover_MoveForward(self, 0.0f);
    self->vel = d;
    self->hit.m0 = 0;
    self->hit.pos = hit->pos;
    self->hit.kind = 0x36;
    if (!(self->health > 0.0f)) {
        CEnemy_SetState(self, 5);
        return 1;
    }
    if (self->stance == 0) {
        CEnemy_SetState(self, 2);
        if (!(len >= hit->range)) {
            if (self->group != 0) fn_800DA1F0(self->group, self);
            d = hit->pos - self->Pos();
            float yaw = Yaw(d);
            self->turnOn = 1;
            self->aimOn = 1;
            self->aimYaw = yaw;
            self->aimPitch = 0.0f;
            CActor_StartAnimation(self, 0x1a00, 1, 0, 0);
            self->busy = 1;
            self->busyStart = gTime.time;
        }
    } else {
        if (self->stance == 6 && self->state == 0x10) return 1;
        CEnemy_SetState(self, 4);
    }
    return 1;
}
