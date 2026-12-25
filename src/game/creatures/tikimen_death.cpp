// ENEMY_STATE_DEAD of the tikimen: the warrior, the shaman and the grunt fly off, fall apart and wait to be
// removed. While a shaman of the group lives, the pieces stay on the ground, because it can bring them back (ENEMY_STATE_RESPAWN).
#include "game/functions.h"
#include "game/enemy.h"
#include "game/events.h"

extern "C" {
extern Vec3f kZeroVector;              // zero
}

// Reads b.y and b.z first.
static inline Vec3f Sub(const Vec3f& a, const Vec3f& b)
{
    float y = b.y, z = b.z;
    return Vec3f(a.x - b.x, a.y - y, a.z - z);
}

// Warrior: its helpers fall off (gunkHits is their number), the body bursts in the next step, and after two seconds it is removed.
extern "C" void CEnemy__WarriorDeath(CEnemy* self)
{
    if (self->busy != 0) return;
    Vec3f v;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->gunkHits > 0) {
            for (int i = 0; i < 5; i++) {
                if (self->trails[i] != 0) {
                    Attacher__FreeById((U32)self->trails[i]);
                    self->trails[i] = 0;
                }
            }
            do {
                CEnemy* helper = self->helpers[--self->gunkHits];
                CActor__StartAnimation(helper, 0x1600, 1, 0, 0);
                AnimPlayer__SetRate(helper->ts->players, 1.0f);
                helper->rot.Assign(self->rot);
                Vec3f push;
                ZeroVec(push);
                SetY(push, 3.0f);
                SetZ(push, -3.0f);
                push.x = RANDOM(-3.0f, 3.0f);
                push = push * helper->rot;
                SetVel(helper, push);
            } while (self->gunkHits > 0);
        }
        self->wantedYaw = self->targetYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        CEnemy__SetPhase(self, kPhaseRun);
        self->respawnTime = gTime.prevTime + 2.0f;
        break;
    case kPhaseRun:
        self->Hide(1);
        v = CActor__GetBonePos(self, CActor__GetBoneIdByName(self, "spine1"));
        SpawnEnemyEffect("BeavChew", &v);
        v = CActor__GetBonePos(self, CActor__GetBoneIdByName(self, "head"));
        SpawnEnemyEffect("BeavChew", &v);
        v = CActor__GetBonePos(self, CActor__GetBoneIdByName(self, "handright"));
        SpawnEnemyEffect("BeavChew", &v);
        v = CActor__GetBonePos(self, CActor__GetBoneIdByName(self, "handleft"));
        SpawnEnemyEffect("BeavChew", &v);
        Sfx__Play3DAtPos("warrior_explode", &self->CActor::pos, 0);
        CEnemy__DropPickup(self);
        CEnemy__BreakApart(self, 1.0f);
        CProtagonist__DisableCollision(self);
        ZeroVec(v);
        self->vel = v;
        if (self->percentSubmerged > 0.1f) self->CActor::pos = self->home;
        CEnemy__SetPhase(self, kPhaseEnd);
        break;
    case kPhaseEnd:
        if (self->respawnTime < gTime.prevTime) {
            if (self->group != 0) {
                int shamans = EnemyGroup__CountKind(self->group, ENEMY_SHAMAN);
                if (shamans - EnemyGroup__CountInState(self->group, ENEMY_STATE_DEAD, ENEMY_SHAMAN) > 0) break;
            }
            CEnemy__ReleaseBodyParts(self, 1.0f);
            CActor__MarkForDeath(self, 0.0f);
        }
        break;
    }
}

// Shaman: gives up its attack point and is thrown away from the hit, bursts in the next step.
extern "C" void CEnemy__ShamanDeath(CEnemy* self)
{
    if (self->busy != 0) return;
    Vec3f v;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->group != 0) EnemyGroup__ReleaseAttackPoint(self->group, self);
        CEnemy__HideEffects(self);
        CSimple__DestroyShadow(self);
        v = CActor__GetBonePos(self, CActor__GetBoneIdByName(self, "head"));
        SpawnEnemyEffect("GotSpirit", &v);
        ZeroVec(v);
        v = self->Pos() - self->hit.from;
        NormFast(v);
        v = v * 2.5f;
        SetY(v, 5.0f);
        self->vel = v;
        self->respawnTime = gTime.prevTime + 2.0f;
        CEnemy__SetPhase(self, kPhaseRun);
        if (self->stateFlags & ENEMY_HAS_BURST) {
            CEnemy__SetPhase(self, kPhaseEnd);
            self->vel = kZeroVector;
            self->busy = 0;
        }
        break;
    case kPhaseRun:
        self->Hide(1);
        CEnemy__DropPickup(self);
        Sfx__Play3DDefault("shaman_explode", self, 0);
        CEnemy__BreakApart(self, 1.0f);
        CProtagonist__DisableCollision(self);
        ZeroVec(v);
        self->vel = v;
        if (self->percentSubmerged > 0.1f) self->CActor::pos = self->home;
        CEnemy__SetPhase(self, kPhaseEnd);
        break;
    case kPhaseEnd:
        if (self->respawnTime < gTime.prevTime) {
            if (self->group != 0) {
                int shamans = EnemyGroup__CountKind(self->group, ENEMY_SHAMAN);
                if (shamans - EnemyGroup__CountInState(self->group, ENEMY_STATE_DEAD, ENEMY_SHAMAN) > 0) break;
            }
            CEnemy__ReleaseBodyParts(self, 1.0f);
            CActor__MarkForDeath(self, 0.0f);
        }
        break;
    }
}

// Grunt: thrown away from the hit and bursts when the animation is over. A hit by a warrior or ENEMY_BURST_NOW makes it
// burst at once. stateValue is the force of the burst.
extern "C" void CEnemy__GruntDeath(CEnemy* self)
{
    float force = 1.0f;
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->group) EnemyGroup__ReleaseAttackPoint(self->group, self);
        self->stateValue = 0.0f;
        if (self->stateFlags & ENEMY_BURST_NOW) {
            force = 2.25f;
            Sfx__Play3DAtPos("woody_explode", &self->CActor::pos, 0);
            Vec3f center;
            center = self->CActor::pos;
            AddY(center, 1.0f);
            SpawnEnemyEffect("wGruntDie", &center);
            self->stateValue = force;
            CEnemy__SetPhase(self, kPhaseRun);
        } else {
            self->stateValue = force;
            self->respawnTime = gTime.prevTime + 2.0f;
            Vec3f v;
            v = Sub(self->CActor::pos, self->hit.from);
            NormFast(v);
            v = v * 2.5f;
            self->gravity = -15.0f;
            SetY(v, 8.0f);
            self->vel = v;
            AddY(self->CActor::pos, 0.75f);
            CActor* by = self->hit.by;
            if (by != 0 && IsType(by, kClass_Enemy) && ((CEnemy*)by)->kind == ENEMY_WARRIOR) {
                ZeroVec(v);
                self->vel = v;
                CEnemy__SetPhase(self, kPhaseRun);
            } else {
                CActor__StartAnimation(self, 0x700, 1, 0, 0);
                CEnemy__SetPhase(self, kPhaseRun);
                WaitForAnimation(self);
            }
        }
        break;
    case kPhaseRun: {
        CEnemy__HideEffects(self);
        self->gravity = -9.81f;
        self->Hide(1);
        float burst = self->stateValue;
        CEnemy__DropPickup(self);
        CEnemy__BreakApart(self, burst);
        CProtagonist__DisableCollision(self);
        CSimple__DestroyShadow(self);
        Vec3f v;
        ZeroVec(v);
        self->vel = v;
        if (self->percentSubmerged > 0.1f) self->CActor::pos = self->home;
        CEnemy__SetPhase(self, kPhaseEnd);
        break;
    }
    case kPhaseEnd:
        if (self->respawnTime < gTime.prevTime) {
            if (self->group) {
                int shamans = EnemyGroup__CountKind(self->group, ENEMY_SHAMAN);
                // Goes on without a shaman, or when the only one is dead.
                if (EnemyGroup__CountInState(self->group, ENEMY_STATE_DEAD, ENEMY_SHAMAN) > 0 ? shamans != 1 : shamans != 0) break;
            }
            if (self->stateValue > 2.0f) CEnemy__ReleaseBodyParts(self, 3.5f);
            else CEnemy__ReleaseBodyParts(self, 1.0f);
            CActor__MarkForDeath(self, 0.0f);
        }
        break;
    }
}
