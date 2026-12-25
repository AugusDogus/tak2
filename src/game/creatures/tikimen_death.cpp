// Deaths of the Tikimen (state 5 of CEnemy): the warrior, the shaman and the grunt fly off, fall apart and wait to be
// removed. While a shaman of the group lives, the pieces stay on the ground, because it can bring them back (state 6).
#define OWNS_800C8128
#include "game/functions.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/script.h"

// CEnemy::statePhase of these states.
enum {
    kPhaseStart = 0,
    kPhaseBurst = 1,
    kPhaseWait = 5
};

enum { kStateDead = 5 };        // CEnemy::state

// CEnemy::stateFlags of a dying enemy.
enum {
    kDeathAlreadyBurst = 1,     // it fell apart before it came into the state
    kDeathBig = 2               // the grunt bursts at once and with more force
};

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern Vec3f lbl_803D613C;              // zero
int PlaySoundOnActor(const char* name, CActor* actor, void*) asm("fn_801C0BA4");
}

// A macro: as a function it would load the constants in another order.
#define SpawnEffect(name, pos) ParticleEffect_Spawn(name, pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0)
// Reads b.y and b.z first.
static inline Vec3f Sub(const Vec3f& a, const Vec3f& b)
{
    float y = b.y, z = b.z;
    return Vec3f(a.x - b.x, a.y - y, a.z - z);
}
static inline void SetVel(CActor* actor, const Vec3f& v) { actor->vel = v; }

// Warrior: its helpers fall off first (iGunkHits is their number), after two seconds the body bursts.
extern "C" void fn_800C8128(CEnemy* self)
{
    if (self->busy != 0) return;
    Vec3f v;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->gunkHits > 0) {
            for (int i = 0; i < 5; i++) {
                if (self->trails[i] != 0) {
                    fn_80287308(self->trails[i]);
                    self->trails[i] = 0;
                }
            }
            do {
                CEnemy* helper = self->helpers[--self->gunkHits];
                CActor_StartAnimation(helper, 0x1600, 1, 0, 0);
                fn_802B01AC((char*)helper->ts->players, 1.0f);
                helper->rot.Assign(self->rot);
                Vec3f push;
                ZeroVec(push);
                SetY(push, 3.0f);
                SetZ(push, -3.0f);
                push.x = RandRange(&lbl_80405F88, -3.0f, 3.0f);
                push = push * helper->rot;
                SetVel(helper, push);
            } while (self->gunkHits > 0);
        }
        self->wantedYaw = self->targetYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        fn_800B6808(self, kPhaseBurst);
        self->respawnTime = gTime.prevTime + 2.0f;
        break;
    case kPhaseBurst:
        self->Actor_v11(1);
        v = CActor_GetBonePos(self, CActor_GetBoneMatrixAlt(self, "spine1"));
        SpawnEffect("BeavChew", &v);
        v = CActor_GetBonePos(self, CActor_GetBoneMatrixAlt(self, "head"));
        SpawnEffect("BeavChew", &v);
        v = CActor_GetBonePos(self, CActor_GetBoneMatrixAlt(self, "handright"));
        SpawnEffect("BeavChew", &v);
        v = CActor_GetBonePos(self, CActor_GetBoneMatrixAlt(self, "handleft"));
        SpawnEffect("BeavChew", &v);
        Sfx_Play3DAtPos("warrior_explode", &self->CActor::pos, 0);
        fn_800D0928(self);
        fn_800D16B4(self, 1.0f);
        fn_80252418(self);
        ZeroVec(v);
        self->vel = v;
        if (self->percentSubmerged > 0.1f) self->CActor::pos = self->home;
        fn_800B6808(self, kPhaseWait);
        break;
    case kPhaseWait:
        if (self->respawnTime < gTime.prevTime) {
            if (self->group != 0) {
                int shamans = fn_800D8010((char*)self->group, ENEMY_SHAMAN);
                if (shamans - fn_800DA568((char*)self->group, kStateDead, ENEMY_SHAMAN) > 0) break;
            }
            fn_800D2E30(self, 1.0f);
            CActor_MarkForDeath(self, 0.0f);
        }
        break;
    }
}

// Shaman: leaves its group and is thrown away from the hit, bursts in the next step.
extern "C" void fn_800C86B0(CEnemy* self)
{
    if (self->busy != 0) return;
    Vec3f v;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->group != 0) fn_800DA1F0(self->group, self);
        fn_800D0D1C((char*)self);
        fn_8020B644(self);
        v = CActor_GetBonePos(self, CActor_GetBoneMatrixAlt(self, "head"));
        SpawnEffect("GotSpirit", &v);
        ZeroVec(v);
        v = self->Pos() - self->hit.point;
        NormFast(v);
        v = v * 2.5f;
        SetY(v, 5.0f);
        self->vel = v;
        self->respawnTime = gTime.prevTime + 2.0f;
        fn_800B6808(self, kPhaseBurst);
        if (self->stateFlags & kDeathAlreadyBurst) {
            fn_800B6808(self, kPhaseWait);
            self->vel = lbl_803D613C;
            self->busy = 0;
        }
        break;
    case kPhaseBurst:
        self->Actor_v11(1);
        fn_800D0928(self);
        PlaySoundOnActor("shaman_explode", self, 0);
        fn_800D16B4(self, 1.0f);
        fn_80252418(self);
        ZeroVec(v);
        self->vel = v;
        if (self->percentSubmerged > 0.1f) self->CActor::pos = self->home;
        fn_800B6808(self, kPhaseWait);
        break;
    case kPhaseWait:
        if (self->respawnTime < gTime.prevTime) {
            if (self->group != 0) {
                int shamans = fn_800D8010((char*)self->group, ENEMY_SHAMAN);
                if (shamans - fn_800DA568((char*)self->group, kStateDead, ENEMY_SHAMAN) > 0) break;
            }
            fn_800D2E30(self, 1.0f);
            CActor_MarkForDeath(self, 0.0f);
        }
        break;
    }
}

// Grunt: thrown away from the hit and bursts when the animation is over. A hit by a warrior or a kDeathBig makes it
// burst at once. unk_948 is the force of the burst.
extern "C" void fn_800C8AA8(CEnemy* self)
{
    float force = 1.0f;
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->group) fn_800DA1F0(self->group, self);
        self->unk_948 = 0.0f;
        if (self->stateFlags & kDeathBig) {
            force = 2.25f;
            Sfx_Play3DAtPos("woody_explode", &self->CActor::pos, 0);
            Vec3f center;
            center = self->CActor::pos;
            AddY(center, 1.0f);
            SpawnEffect("wGruntDie", &center);
            self->unk_948 = force;
            fn_800B6808(self, kPhaseBurst);
        } else {
            self->unk_948 = force;
            self->respawnTime = gTime.prevTime + 2.0f;
            Vec3f v;
            v = Sub(self->CActor::pos, self->hit.point);
            NormFast(v);
            v = v * 2.5f;
            SetY(v, 8.0f);
            self->gravity = -15.0f;
            self->vel = v;
            AddY(self->CActor::pos, 0.75f);
            CActor* by = self->hit.by;
            if (by != 0 && IsType(by, kClass_Enemy) && ((CEnemy*)by)->kind == ENEMY_WARRIOR) {
                ZeroVec(v);
                self->vel = v;
                fn_800B6808(self, kPhaseBurst);
            } else {
                CActor_StartAnimation(self, 0x700, 1, 0, 0);
                fn_800B6808(self, kPhaseBurst);
                self->busy = 1;
                self->busySince = gTime.prevTime;
            }
        }
        break;
    case kPhaseBurst: {
        fn_800D0D1C((char*)self);
        self->gravity = -9.81f;
        self->Actor_v11(1);
        float burst = self->unk_948;
        fn_800D0928(self);
        fn_800D16B4(self, burst);
        fn_80252418(self);
        fn_8020B644(self);
        Vec3f v;
        ZeroVec(v);
        self->vel = v;
        if (self->percentSubmerged > 0.1f) self->CActor::pos = self->home;
        fn_800B6808(self, kPhaseWait);
        break;
    }
    case kPhaseWait:
        if (self->respawnTime < gTime.prevTime) {
            if (self->group) {
                int shamans = fn_800D8010((char*)self->group, ENEMY_SHAMAN);
                // Goes on without a shaman, or when the only one is dead.
                if (fn_800DA568((char*)self->group, kStateDead, ENEMY_SHAMAN) > 0 ? shamans != 1 : shamans != 0) break;
            }
            if (self->unk_948 > 2.0f) fn_800D2E30(self, 3.5f);
            else fn_800D2E30(self, 1.0f);
            CActor_MarkForDeath(self, 0.0f);
        }
        break;
    }
}
