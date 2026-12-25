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
int PlaySoundOnActor(const char* name, CActor* actor, void*) asm("Sfx__Play3DDefault");
}

// A macro: as a function it would load the constants in another order.
#define SpawnEffect(name, pos) ParticleEffect__Spawn(name, pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0)
// Reads b.y and b.z first.
static inline Vec3f Sub(const Vec3f& a, const Vec3f& b)
{
    float y = b.y, z = b.z;
    return Vec3f(a.x - b.x, a.y - y, a.z - z);
}
static inline void SetVel(CActor* actor, const Vec3f& v) { actor->vel = v; }

// Warrior: its helpers fall off first (iGunkHits is their number), after two seconds the body bursts.
extern "C" void CEnemy__WarriorDeath(CEnemy* self)
{
    if (self->busy != 0) return;
    Vec3f v;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->gunkHits > 0) {
            for (int i = 0; i < 5; i++) {
                if (self->trails[i] != 0) {
                    Attacher__FreeById(self->trails[i]);
                    self->trails[i] = 0;
                }
            }
            do {
                CEnemy* helper = self->helpers[--self->gunkHits];
                CActor__StartAnimation(helper, 0x1600, 1, 0, 0);
                AnimPlayer__SetRate((char*)helper->ts->players, 1.0f);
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
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        CEnemy__SetPhase(self, kPhaseBurst);
        self->respawnTime = gTime.prevTime + 2.0f;
        break;
    case kPhaseBurst:
        self->Actor_v11(1);
        v = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "spine1"));
        SpawnEffect("BeavChew", &v);
        v = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "head"));
        SpawnEffect("BeavChew", &v);
        v = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "handright"));
        SpawnEffect("BeavChew", &v);
        v = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "handleft"));
        SpawnEffect("BeavChew", &v);
        Sfx__Play3DAtPos("warrior_explode", &self->CActor::pos, 0);
        CEnemy__DropPickup(self);
        CEnemy__BreakApart(self, 1.0f);
        CProtagonist__DisableCollision(self);
        ZeroVec(v);
        self->vel = v;
        if (self->percentSubmerged > 0.1f) self->CActor::pos = self->home;
        CEnemy__SetPhase(self, kPhaseWait);
        break;
    case kPhaseWait:
        if (self->respawnTime < gTime.prevTime) {
            if (self->group != 0) {
                int shamans = EnemyGroup__CountKind((char*)self->group, ENEMY_SHAMAN);
                if (shamans - EnemyGroup__CountInState((char*)self->group, kStateDead, ENEMY_SHAMAN) > 0) break;
            }
            CEnemy__ReleaseBodyParts(self, 1.0f);
            CActor__MarkForDeath(self, 0.0f);
        }
        break;
    }
}

// Shaman: leaves its group and is thrown away from the hit, bursts in the next step.
extern "C" void CEnemy__ShamanDeath(CEnemy* self)
{
    if (self->busy != 0) return;
    Vec3f v;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->group != 0) EnemyGroup__ReleaseAttackPoint(self->group, self);
        CEnemy__HideEffects((char*)self);
        CSimple__DestroyShadow(self);
        v = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "head"));
        SpawnEffect("GotSpirit", &v);
        ZeroVec(v);
        v = self->Pos() - self->hit.from;
        NormFast(v);
        v = v * 2.5f;
        SetY(v, 5.0f);
        self->vel = v;
        self->respawnTime = gTime.prevTime + 2.0f;
        CEnemy__SetPhase(self, kPhaseBurst);
        if (self->stateFlags & kDeathAlreadyBurst) {
            CEnemy__SetPhase(self, kPhaseWait);
            self->vel = lbl_803D613C;
            self->busy = 0;
        }
        break;
    case kPhaseBurst:
        self->Actor_v11(1);
        CEnemy__DropPickup(self);
        PlaySoundOnActor("shaman_explode", self, 0);
        CEnemy__BreakApart(self, 1.0f);
        CProtagonist__DisableCollision(self);
        ZeroVec(v);
        self->vel = v;
        if (self->percentSubmerged > 0.1f) self->CActor::pos = self->home;
        CEnemy__SetPhase(self, kPhaseWait);
        break;
    case kPhaseWait:
        if (self->respawnTime < gTime.prevTime) {
            if (self->group != 0) {
                int shamans = EnemyGroup__CountKind((char*)self->group, ENEMY_SHAMAN);
                if (shamans - EnemyGroup__CountInState((char*)self->group, kStateDead, ENEMY_SHAMAN) > 0) break;
            }
            CEnemy__ReleaseBodyParts(self, 1.0f);
            CActor__MarkForDeath(self, 0.0f);
        }
        break;
    }
}

// Grunt: thrown away from the hit and bursts when the animation is over. A hit by a warrior or a kDeathBig makes it
// burst at once. stateValue is the force of the burst.
extern "C" void CEnemy__GruntDeath(CEnemy* self)
{
    float force = 1.0f;
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->group) EnemyGroup__ReleaseAttackPoint(self->group, self);
        self->stateValue = 0.0f;
        if (self->stateFlags & kDeathBig) {
            force = 2.25f;
            Sfx__Play3DAtPos("woody_explode", &self->CActor::pos, 0);
            Vec3f center;
            center = self->CActor::pos;
            AddY(center, 1.0f);
            SpawnEffect("wGruntDie", &center);
            self->stateValue = force;
            CEnemy__SetPhase(self, kPhaseBurst);
        } else {
            self->stateValue = force;
            self->respawnTime = gTime.prevTime + 2.0f;
            Vec3f v;
            v = Sub(self->CActor::pos, self->hit.from);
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
                CEnemy__SetPhase(self, kPhaseBurst);
            } else {
                CActor__StartAnimation(self, 0x700, 1, 0, 0);
                CEnemy__SetPhase(self, kPhaseBurst);
                self->busy = 1;
                self->busySince = gTime.prevTime;
            }
        }
        break;
    case kPhaseBurst: {
        CEnemy__HideEffects((char*)self);
        self->gravity = -9.81f;
        self->Actor_v11(1);
        float burst = self->stateValue;
        CEnemy__DropPickup(self);
        CEnemy__BreakApart(self, burst);
        CProtagonist__DisableCollision(self);
        CSimple__DestroyShadow(self);
        Vec3f v;
        ZeroVec(v);
        self->vel = v;
        if (self->percentSubmerged > 0.1f) self->CActor::pos = self->home;
        CEnemy__SetPhase(self, kPhaseWait);
        break;
    }
    case kPhaseWait:
        if (self->respawnTime < gTime.prevTime) {
            if (self->group) {
                int shamans = EnemyGroup__CountKind((char*)self->group, ENEMY_SHAMAN);
                // Goes on without a shaman, or when the only one is dead.
                if (EnemyGroup__CountInState((char*)self->group, kStateDead, ENEMY_SHAMAN) > 0 ? shamans != 1 : shamans != 0) break;
            }
            if (self->stateValue > 2.0f) CEnemy__ReleaseBodyParts(self, 3.5f);
            else CEnemy__ReleaseBodyParts(self, 1.0f);
            CActor__MarkForDeath(self, 0.0f);
        }
        break;
    }
}
