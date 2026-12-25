// States 7 to 10 of the enemies: coming near the target, no place in the group, backing away, and going to help a partner.
#define OWNS_800BCB3C
#include "game/functions.h"
#include "math/geom.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/query.h"
#include "game/script.h"

// CEnemy::state
enum {
    kEnemyIdle = 1,
    kEnemyAlert = 2,
    kEnemyAttack = 3,
    kEnemyDead = 5,
    kEnemyNoPlace = 8,              // the group has no free place around the target
    kEnemyBackAway = 9,
    kEnemyCast = 12,                // a shaman acts on its partner, CEnemy::event says how
    kEnemyTeleport = 16             // CEnemy::event is the state that follows
};

// CEnemy::event in kEnemyCast
enum { kCastShield = 0, kCastRevive = 3 };

extern "C" {
extern S32 lbl_80405F88;            // seed of the random numbers

void* CreateEmitter(const char* name, Vec3f* pos, Vec3f* vel, Vec3f* accel, int, int, int, int, int) asm("ParticleEmitter__Create");

void CEnemy__ApproachHappy(CEnemy* self);
void CEnemy__ApproachAngler(CEnemy* self);
void CEnemy__ApproachSpiderAng(CEnemy* self);
void CEnemy__ApproachSpider(CEnemy* self);
void CEnemy__ApproachSpawner(CEnemy* self);
void CEnemy__ApproachOctopus(CEnemy* self);
void CEnemy__ApproachPuffer(CEnemy* self);
void CEnemy__ApproachGrunt(CEnemy* self);
void CEnemy__ApproachStalker(CEnemy* self);
void CEnemy__ApproachShaman(CEnemy* self);
void CEnemy__ApproachWarrior(CEnemy* self);
void CEnemy__BackAwayShaman(CEnemy* self);
void CEnemy__BackAwaySpawner(CEnemy* self);
}

// Nothing happens in the state until the animation that was started sends its event.
static inline void WaitForAnimation(CEnemy* self)
{
    self->busy = 1;
    self->busySince = gTime.prevTime;
}
static inline CAvatar* Target(CEnemy* self) { return (CAvatar*)(CActor*)self->target; }
static inline int CurrentAnim(CEnemy* self) { return self->ts->threads[TS_THREAD_ANIM]->label; }
static inline const Vec3f& Aim(const CEnemy* self) { return self->aim; }
static inline void SetVel(CEnemy* self, const Vec3f& vel) { self->vel = vel; }
static inline void Stop(CEnemy* self) { self->vel = Vec3f(0.0f, 0.0f, 0.0f); }

extern "C" {
// State 7: comes near enough to the target to attack.
void CEnemy__Approach(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_SHAMAN: CEnemy__ApproachShaman(self); break;
    case ENEMY_WARRIOR: CEnemy__ApproachWarrior(self); break;
    case ENEMY_STALKER: CEnemy__ApproachStalker(self); break;
    case ENEMY_GRUNT:
    case ENEMY_IMP: CEnemy__ApproachGrunt(self); break;
    case ENEMY_PUFFER: CEnemy__ApproachPuffer(self); break;
    case ENEMY_OCTOPUS: CEnemy__ApproachOctopus(self); break;
    case ENEMY_SPAWNER: CEnemy__ApproachSpawner(self); break;
    case ENEMY_SPIDER: CEnemy__ApproachSpider(self); break;
    case ENEMY_ANGLER: CEnemy__ApproachAngler(self); break;
    case ENEMY_SPIDER_ANG: CEnemy__ApproachSpiderAng(self); break;
    case ENEMY_HAPPY: CEnemy__ApproachHappy(self); break;
    }
}

// Happy: goes to the point it aims at. One that attacks (bHappyAttacks) aims half a unit above the target.
void CEnemy__ApproachHappy(CEnemy* self)
{
    if (self->busy) return;
    Vec3f d;
    switch (self->statePhase) {
    case 0:
        CActor__StartAnimation(self, 0x100, 0, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (self->teleportPoints) {
            Vec3f above = self->goal;
            above.y = Y(self->goal) + 0.5f;
            Vec3f p(above);
            CEnemy__TurnToward(self, &p);
            if (self->targetDistSq > self->alertDistSq * 1.25) {
                CEnemy__SetState(self, kEnemyIdle);
                return;
            }
        }
        if (LenSq(self->aim - self->Pos()) > self->attackRangeSq) {
            d = self->aim - self->CActor::pos;
            d.Normalize();
            SetVel(self, d * 3.0f);
            CSimple__RotateToYAngle(self, self->aimYaw, 1.0f, 0.0f);
        } else {
            CEnemy__SetPhase(self, 5);
            d.Set(0.0f, 0.0f, 0.0f);
            self->vel = d;
        }
        break;
    case 5:
        CEnemy__SetState(self, kEnemyAttack);
        break;
    }
}

// Angler: turns to the target and walks to it; stands while the way is blocked.
void CEnemy__ApproachAngler(CEnemy* self)
{
    if (self->busy) return;
    Vec3f p;
    p = self->goal;
    CEnemy__TurnToward(self, &p);
    switch (self->statePhase) {
    case 0:
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        self->turnTime = Abs(self->aimTurn) * 0.125f;
        CActor__StartAnimation(self, 0x400, 0, 0, 0);
        CEnemy__SetPhase(self, 1);
        WaitForAnimation(self);
        break;
    case 1:
        self->wantedYaw = self->aimYaw;
        self->turnTime = Abs(self->aimTurn) * 0.125f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        self->wantedSpeed = 3.0f;
        if (!CActor__IsWayAheadBlocked(self, 1.0f)) {
            CActor__StartAnimation(self, 0x500, 0, 0, 0);
        } else {
            CActor__StartAnimation(self, 0x100, 0, 0, 0);
            CMover__MoveForward(self, 0.0f);
            self->moveOn = 0;
        }
        if (self->targetDistSq <= self->attackRangeSq) {
            self->weaponPart = 22;
            CActor__StartAnimation(self, 0x700, 0, 0, 0);
            CEnemy__SetPhase(self, 5);
            WaitForAnimation(self);
        }
        break;
    case 5:
        CEnemy__SetState(self, kEnemyAttack);
        break;
    }
}

// Angler spider: walks to the target. It teleports when the way is blocked, and at random while it is more than 6 units away.
void CEnemy__ApproachSpiderAng(CEnemy* self)
{
    if (self->busy) return;
    Vec3f p;
    p = self->goal;
    CEnemy__TurnToward(self, &p);
    switch (self->statePhase) {
    case 0:
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        self->turnTime = Abs(self->aimTurn) * 0.125f;
        CActor__StartAnimation(self, 0x800, 0, 0, 0);
        CEnemy__SetPhase(self, 1);
        WaitForAnimation(self);
        break;
    case 1:
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        self->turnTime = 0.0f;
        self->turnOn = 1;
        self->wantedSpeed = 3.0f;
        if (CActor__IsWayAheadBlocked(self, 1.0f)) {
            CEnemy__SetState(self, kEnemyTeleport);
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            return;
        }
        CActor__StartAnimation(self, 0xA00, 0, 0, 0);
        if (self->targetDistSq > 36.0f && RandRange(&lbl_80405F88, 0.0f, 100.0f) < 5.0f) {
            CEnemy__SetState(self, kEnemyTeleport);
            return;
        }
        if (self->targetDistSq <= self->attackRangeSq) {
            self->weaponPart = 21;
            CFighter__SelectWeapon(self, 0x19);
            CActor__StartAnimation(self, 0xC00, 0, 0, 0);
            CEnemy__SetPhase(self, 5);
            WaitForAnimation(self);
        }
        break;
    case 5:
        CEnemy__SetState(self, kEnemyAttack);
        break;
    }
}

// Spider: runs at the target after two animations, half transparent unless the target is the guardian.
void CEnemy__ApproachSpider(CEnemy* self)
{
    if (self->busy) return;
    Vec3f p;
    p = self->goal;
    CEnemy__TurnToward(self, &p);
    switch (self->statePhase) {
    case 0:
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        self->turnTime = Abs(self->aimTurn) * 0.125f;
        CActor__StartAnimation(self, 0xA00, 0, 0, 0);
        CEnemy__SetPhase(self, 4);
        WaitForAnimation(self);
        break;
    case 4:
        CActor__StartAnimation(self, 0xB00, 0, 0, 0);
        CEnemy__SetPhase(self, 1);
        if (Target(self)->inventory->guise != GUISE_GUARDIAN) CEnemy__StartPhasing(self, 2);
        break;
    case 1:
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        self->wantedSpeed = 3.0f;
        if (self->targetDistSq <= self->attackRangeSq) {
            self->moveOn = 0;
            self->wantedSpeed = 0.0f;
            CFighter__SelectWeapon(self, 0x19);
            self->weaponPart = 13;
            CActor__StartAnimation(self, 0xD00, 0, 0, 0);
            CEnemy__SetPhase(self, 5);
            WaitForAnimation(self);
        } else if (CActor__IsWayAheadBlocked(self, 1.0f) || self->targetDistSq > self->nearDistSq + 4.0f) {
            CEnemy__SetState(self, kEnemyAlert);
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
        }
        break;
    case 5:
        CFighter__SelectWeapon(self, 0x19);
        CEnemy__SetState(self, kEnemyAttack);
        break;
    }
}

// Spawner: lifts off (phase 3), throws aside an avatar that it hits meanwhile, then hovers to the target. It lands (phase 5)
// when the target is too far away or when it has fewer than three helpers left.
void CEnemy__ApproachSpawner(CEnemy* self)
{
    if (self->busy) return;
    self->wantedYaw = self->targetYaw;
    self->turnAbsolute = 1;
    switch (self->statePhase) {
    case 0:
        self->moveOn = 0;
        self->turnOn = 0;
        self->event = 0;
        self->wantedSpeed = 0.0f;
        self->turnTime = 0.0f;
        if (!self->effects[0]) {
            self->effects[0] = (U32)CreateEmitter("OctoHover", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
            SfxLoop__Stop(&self->loopSounds[0]);
            Sfx__Play3D("spawner_rumble_loop", self, 0.0f, 0.0f, &self->loopSounds[0]);
            SfxLoop__Stop(&self->loopSounds[1]);
            Sfx__Play3D("spawner_spin_loop", self, 0.0f, 0.0f, &self->loopSounds[1]);
        }
        CActor__StartAnimation(self, 0xA00, 0, 0, 0);
        self->envActive = 1;
        self->envActiveLocked = 1;
        CSimple__UpdateCollisionMask(self);
        CEnemy__SetPhase(self, 3);
        WaitForAnimation(self);
        break;
    case 3:
        if (CEnemy__RiseToHeight(self, 0.5f)) {
            CEnemy__SetBox(self, 0.9f, 1.5f, 0.9f, 0.2f);
            CMover__SetStepUpHeight(self, 0.1f);
            CEnemy__SetPhase(self, 1);
            self->envActiveLocked = 0;
        } else if (self->event) {
            self->event = 0;
            Vec3f p;
            ZeroVec(p);
            SetX(p, -8.0f);
            SetY(p, 1.0f);
            p = p * self->Rot();
            CAvatar* avatar = Target(self);
            p = p + self->goal;
            CAvatar__JumpToAboveGoal(avatar, &p, Y(p) + 1.0f);
            CAvatar__JumpToAboveBoth(avatar, &p, 0.75f);
            if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
        }
        break;
    case 1:
        if (!self->flightStarted) CEnemy__StartFlightClock(self);
        if (self->targetDistSq > self->farDistSq + 50.0f) {
            CEnemy__SetPhase(self, 5);
        } else if (self->targetDistSq > self->farDistSq) {
            CEnemy__ForgetDeadHelpers(self);
            if (self->gunkHits <= 2) {
                CEnemy__SetPhase(self, 5);
                return;
            }
            self->turnTime = 0.2f;
            if (Abs(self->targetTurn) < Rad(90.0f)) CEnemy__Accelerate(self, 3.0f, 0.1f, CEnemy__GetFlightTime(self));
            else CEnemy__Decelerate(self, 1.0f, 0.5f, CEnemy__GetFlightTime(self));
        } else if (self->targetDistSq > self->nearDistSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) CEnemy__Accelerate(self, 2.0f, 0.1f, CEnemy__GetFlightTime(self));
            else CEnemy__Decelerate(self, 1.0f, 0.75f, CEnemy__GetFlightTime(self));
            CEnemy__ScaleTurnRate(self, 0.75f, 4.0f);
        } else if (self->targetDistSq > self->attackRangeSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) CEnemy__Accelerate(self, 6.0f, 0.05f, CEnemy__GetFlightTime(self));
            else CEnemy__Decelerate(self, 3.0f, 0.75f, CEnemy__GetFlightTime(self));
            CEnemy__ScaleTurnRate(self, 0.75f, 6.0f);
        } else if (Abs(self->targetTurn) > Rad(45.0f)) {
            CEnemy__Accelerate(self, 6.0f, 0.5f, CEnemy__GetFlightTime(self));
            self->turnTime = 0.25f;
        } else {
            CEnemy__SetState(self, kEnemyAttack);
        }
        if (self->vel.y > 0.1f) self->gravity = -9.0f;
        break;
    case 5:
        CEnemy__SetBox(self, 0.9f, 1.0f, 0.9f, 0.45f);
        self->moveOn = 0;
        self->turnOn = 0;
        self->gravity = -9.0f;
        CMover__MoveForward(self, 0.0f);
        SfxLoop__Stop(&self->loopSounds[0]);
        SfxLoop__Stop(&self->loopSounds[1]);
        if (self->effects[0]) {
            ParticleEmitter__Kill((void*)self->effects[0]);
            self->effects[0] = 0;
        }
        self->startPos = self->CActor::pos;
        CEnemy__StopWeapon(self);
        CActor__StartAnimation(self, 0xC00, 0, 0, 0);
        CEnemy__SetState(self, kEnemyAlert);
        WaitForAnimation(self);
        break;
    }
}

// Octopus: hovers to the target. It speeds up while the target is within 90 degrees of its front, and brakes otherwise.
void CEnemy__ApproachOctopus(CEnemy* self)
{
    if (self->busy) return;
    self->turnAbsolute = 1;
    self->wantedYaw = self->targetYaw;
    switch (self->statePhase) {
    case 0:
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (self->targetDistSq > self->farDistSq) {
            CActor__StartAnimation(self, 0xD00, 0, 0, 0);
            WaitForAnimation(self);
            CEnemy__SetState(self, kEnemyAlert);
            return;
        }
        if (self->targetDistSq > self->nearDistSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) CEnemy__Accelerate(self, 2.0f, 0.05f, CEnemy__GetFlightTime(self));
            else CEnemy__Decelerate(self, 1.5f, 0.75f, CEnemy__GetFlightTime(self));
            CEnemy__ScaleTurnRate(self, 1.0f, 3.0f);
        } else if (self->targetDistSq > self->attackRangeSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) CEnemy__Accelerate(self, 5.0f, 0.05f, CEnemy__GetFlightTime(self));
            else CEnemy__Decelerate(self, 2.0f, 0.7f, CEnemy__GetFlightTime(self));
            CEnemy__ScaleTurnRate(self, 1.0f, 5.0f);
        } else if (Abs(self->targetTurn) > Rad(45.0f)) {
            CEnemy__Accelerate(self, 6.0f, 0.5f, CEnemy__GetFlightTime(self));
            self->turnTime = 0.25f;
        } else {
            CEnemy__SetPhase(self, 5);
        }
        if (self->vel.y > 0.1f) self->gravity = -9.0f;
        break;
    case 5:
        CEnemy__SetState(self, kEnemyAttack);
        break;
    }
}

// Puffer: flies to a point 2 units above the target, then stays above it for a second.
// It leaves alone a target that holds something.
void CEnemy__ApproachPuffer(CEnemy* self)
{
    if (self->targetDistSq > 1000000.0f) {
        CEnemy__SetState(self, kEnemyIdle);
        return;
    }
    Vec3f above;
    Vec3f v;
    ZeroVec(v);
    SetVel(self, v);
    self->moveOn = 0;
    CMover__MoveForward(self, 0.0f);
    Vec3f trailAccel;
    ZeroVec(trailAccel);
    SetY(trailAccel, -0.5f);
    if (self->busy) return;
    if (Target(self)->held) {
        CEnemy__SetState(self, kEnemyAlert);
        return;
    }
    switch (self->statePhase) {
    case 0:
        above = self->goal;
        AddY(above, 2.0f);
        v = above - self->CActor::pos;
        if (!self->rotatingToY) CSimple__RotateToYAngle(self, self->targetYaw, 0.0f, 0.0f);
        if (LenSq(v) > 0.1f) {
            NormFast(v);
            v = v * 10.0f;
            SetVel(self, v);
        } else {
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            ZeroVec(v);
            SetVel(self, v);
            self->rotatingToY = 0;
            CEnemy__SetPhase(self, 1);
            CActor__StartAnimation(self, 0x700, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 1.0f;
            if (self->effects[0]) ParticleEmitter__Kill((void*)self->effects[0]);
            self->effects[0] = (U32)CreateEmitter("PufferTrail", &self->CActor::pos, 0, &trailAccel, 0, 0, 0, 0, -1);
        }
        break;
    case 1:
        if (gTime.prevTime < self->busyUntil) {
            above = self->goal;
            AddY(above, 2.0f);
            v = above - self->CActor::pos;
            if (LenSq(v) > 0.1f) {
                NormFast(v);
                v = v * 8.0f;
                SetY(v, 0.7f);
                SetVel(self, v);
                // Has no effect: v is not used again.
                Vec3f targetVel = self->target->vel;
                float speedSq = LenSq(targetVel);
                if (speedSq > 64.0f) v *= speedSq * 0.125f;
            } else {
                v /= 2.0f;
                SetY(v, 0.7f);
                SetVel(self, v);
            }
        } else {
            if (self->effects[0]) ParticleEmitter__Kill((void*)self->effects[0]);
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            ZeroVec(v);
            SetVel(self, v);
            CEnemy__SetPhase(self, 5);
        }
        break;
    case 5:
        CEnemy__SetState(self, kEnemyAttack);
        break;
    }
}

// Grunt and imp: runs to its place in the group and from there to the target (event 1), or straight to the target
// without a group. Gives up when the target is almost 16 units away.
void CEnemy__ApproachGrunt(CEnemy* self)
{
    if (self->busy) return;
    Vec3f t;
    if (self->group && !self->event) {
        if (!EnemyGroup__ReserveAttackPoint(self->group, self, 1)) {
            CEnemy__SetState(self, kEnemyNoPlace);
            return;
        }
        EnemyGroup__GetAttackPoint(self->group, self, &t);
    } else {
        t = self->goal;
    }
    if (LenSq(self->Pos() - self->aim) <= 2.0f) {
        self->event = 1;
        t = self->goal;
    }
    {
        Vec3f p(t);
        CEnemy__TurnToward(self, &p);
    }
    switch (self->statePhase) {
    case 0:
        self->event = 0;
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        if (self->kind != ENEMY_GRUNT) {
            CEnemy__SetPhase(self, 1);
            break;
        }
        self->turnTime = Abs(self->aimTurn) * 0.11111111f;
        CActor__StartAnimation(self, 0x400, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        WaitForAnimation(self);
        break;
    case 1:
        if (!CActor__IsWayAheadBlocked(self, 1.0f)) {
            if (self->kind == ENEMY_GRUNT) {
                if (CurrentAnim(self) != 0x300) CActor__StartAnimation(self, 0x300, 0, 0, 0);
                self->moveOn = 1;
                self->wantedSpeed = 4.83f;
            } else {
                if (CurrentAnim(self) != 0x200) CActor__StartAnimation(self, 0x200, 0, 0, 0);
                self->moveOn = 1;
                self->wantedSpeed = 4.83f;
            }
        } else {
            if (self->kind == ENEMY_GRUNT) CActor__StartAnimation(self, 0x1C00, 0, 0, 0);
            else CActor__StartAnimation(self, 0x100, 0, 0, 0);
            CMover__MoveForward(self, 0.0f);
            self->moveOn = 0;
        }
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        self->turnTime = 0.0f;
        self->turnOn = 1;
        if (self->targetDistSq <= self->attackRangeSq) {
            if (self->kind != ENEMY_GRUNT) {
                CEnemy__SetState(self, kEnemyAttack);
                t.Set(0.0f, 0.0f, 0.0f);
                self->vel = t;
                self->moveOn = 0;
            } else {
                CActor__StartAnimation(self, 0x1700, 0, 0, 0);
                t.Set(0.0f, 0.0f, 0.0f);
                self->vel = t;
                self->moveOn = 0;
                CEnemy__SetPhase(self, 5);
                WaitForAnimation(self);
            }
        } else if (self->targetDistSq > 250.0f) {
            if (self->group) EnemyGroup__ReleaseAttackPoint(self->group, self);
            self->wantedSpeed = 0.0f;
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            self->startPos = self->home;
            CEnemy__SetState(self, kEnemyIdle);
        } else if (Abs(self->Pos().y - Aim(self).y) > 1.0f) {
            // Below or above the point it runs to: waits there.
            Vec3f a = self->CActor::pos;
            Vec3f b = self->aim;
            SetY(a, 0.0f);
            SetY(b, 0.0f);
            if (LenSq(a - b) <= self->attackRangeSq) {
                if (self->kind == ENEMY_GRUNT) CActor__StartAnimation(self, 0xD00, 0, 0, 0);
                else CActor__StartAnimation(self, 0x100, 0, 0, 0);
                CMover__MoveForward(self, 0.0f);
                self->moveOn = 0;
            }
        }
        break;
    case 5:
        CEnemy__SetState(self, kEnemyAttack);
        break;
    }
}

// Stalker: goes to its place in the group, or to the target, and becomes half transparent within 6.5 units of the target.
void CEnemy__ApproachStalker(CEnemy* self)
{
    Vec3f t(0.0f, 0.0f, 0.0f);
    if (self->busy) return;
    if (self->group) {
        if (!EnemyGroup__ReserveAttackPoint(self->group, self, 1)) {
            CEnemy__SetState(self, kEnemyNoPlace);
            return;
        }
        EnemyGroup__GetAttackPoint(self->group, self, &t);
    } else {
        t = self->goal;
    }
    if (LenSq(self->Pos() - t) <= 1.0f) t = self->goal;
    {
        Vec3f p(t);
        CEnemy__TurnToward(self, &p);
    }
    switch (self->statePhase) {
    case 2: break;
    case 0:
        self->wantedYaw = self->aimYaw;
        self->turnTime = Abs(self->aimTurn) * 0.125f;
        self->turnAbsolute = 1;
        CActor__StartAnimation(self, 0x800, 0, 0, 0);
        CEnemy__SetPhase(self, 1);
        WaitForAnimation(self);
        break;
    case 1:
        self->turnAbsolute = 1;
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->wantedSpeed = 1.0f;
        self->turnOn = 1;
        if (!CActor__IsWayAheadBlocked(self, 1.0f)) {
            if (!self->effects[0])
                self->effects[0] = (U32)CreateEmitter("NMStalkerMove", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
            CActor__StartAnimation(self, 0x900, 0, 0, 0);
        } else {
            if (self->effects[0]) {
                ParticleEmitter__Kill((void*)self->effects[0]);
                self->effects[0] = 0;
            }
            CActor__StartAnimation(self, 0x100, 0, 0, 0);
            CMover__MoveForward(self, 0.0f);
        }
        if (self->targetDistSq < 42.25f) {
            if (self->targetDistSq > self->attackRangeSq) {
                if (self->phasingState == 0) CEnemy__StartPhasing(self, 2);
            }
        } else if (self->phasingState == 2) {
            CEnemy__StartPhasing(self, 0);
        }
        if (self->targetDistSq <= self->attackRangeSq) {
            if (self->effects[0]) {
                ParticleEmitter__Kill((void*)self->effects[0]);
                self->effects[0] = 0;
            }
            CActor__StartAnimation(self, 0xA00, 0, 0, 0);
            CEnemy__SetState(self, kEnemyAttack);
        } else if (self->targetDistSq > 110.0f) {
            self->startPos = self->CActor::pos;
            CEnemy__SetState(self, kEnemyIdle);
        }
        break;
    }
}

// Shaman: keeps 5 units away from the target, or 10 in the direction of its place in the group. It teleports when that
// point is more than 5 units away, and backs away when the target comes nearer than 2.
// One with teleport points stays where it is and only teleports, when the target comes nearer than 5.
void CEnemy__ApproachShaman(CEnemy* self)
{
    Vec3f t;
    Segment unusedSegment;
    CQueryLine unusedQuery;         // never cast
    RayHit unusedHit;
    if (self->busy) return;
    if (self->teleportPoints) {
        if (!(self->targetDistSq < 25.0f)) {
            CEnemy__SetState(self, kEnemyAttack);
            return;
        } else {
            self->event = kEnemyAttack;
            CEnemy__SetState(self, kEnemyTeleport);
            return;
        }
    }
    if (self->group) {
        if (!EnemyGroup__ReserveAttackPoint(self->group, self, 0)) {
            CEnemy__SetState(self, kEnemyNoPlace);
            return;
        }
        EnemyGroup__GetAttackPoint(self->group, self, &t);
        t = t - self->goal;
        NormFast(t);
        t = t * 10.0f;
        t = t + self->goal;
        SetY(t, self->Pos().y);
    } else {
        t = self->goal - self->Pos();
        t.Normalize();
        t = t * 5.0f;
        t = t + self->goal;
        SetY(t, Y(self->Pos()));
    }
    {
        Vec3f p(t);
        CEnemy__TurnToward(self, &p);
    }
    if (LenSq(t.Ref() - self->Pos()) > 25.0f) {
        self->event = kEnemyAttack;
        CEnemy__SetState(self, kEnemyTeleport);
        return;
    }
    switch (self->statePhase) {
    case 0:
        if (LenSq(self->Pos() - t.Ref()) < 2.0f) {
            CEnemy__SetPhase(self, 5);
        } else {
            self->wantedYaw = self->aimYaw;
            self->turnTime = 0.0f;
            self->turnAbsolute = 1;
            self->turnOn = 1;
            CActor__StartAnimation(self, 0x300, 0, 0, 0);
            CEnemy__SetPhase(self, 1);
        }
        break;
    case 1:
        if (CActor__IsWayAheadBlocked(self, 1.0f) || LenSq(self->Pos() - t.Ref()) < 2.0f) {
            CActor__StartAnimation(self, 0x400, 1, 0, 0);
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, 5);
            WaitForAnimation(self);
        } else if (self->targetDistSq < 4.0f) {
            CEnemy__SetState(self, kEnemyBackAway);
        } else {
            self->turnTime = 0.0f;
            self->wantedYaw = self->aimYaw;
            self->wantedSpeed = 4.5f;
            self->turnAbsolute = 1;
            self->turnOn = 1;
            self->moveOn = 1;
        }
        break;
    case 5:
        CEnemy__SetState(self, kEnemyAttack);
        break;
    }
}

// Warrior: walks to the target. When the way is blocked it stands, or leaves the state if the target is far away or not in
// front of it. The events of the animation switch moveOn.
void CEnemy__ApproachWarrior(CEnemy* self)
{
    Vec3f unused;                   // reserves the stack frame
    Vec3f p;
    p = self->goal;
    CEnemy__TurnToward(self, &p);
    switch (self->statePhase) {
    case 0:
        self->wantedSpeed = 2.5f;
        CActor__StartAnimation(self, 0xB00, 0, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        if (CActor__IsWayAheadBlocked(self, 2.0f)) {
            if (self->targetDistSq > self->alertDistSq) {
                CEnemy__SetState(self, kEnemyIdle);
            } else if (Abs(self->targetTurn) > Rad(30.0f)) {
                CEnemy__StopClubTrail(self);
                CEnemy__SetState(self, kEnemyAlert);
            } else {
                CEnemy__StopClubTrail(self);
                CActor__StartAnimation(self, 0x100, 0, 0, 0);
            }
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
        } else if (self->targetDistSq <= self->attackRangeSq) {
            CEnemy__SetState(self, kEnemyAttack);
        } else if (self->targetDistSq > self->alertDistSq) {
            CEnemy__SetState(self, kEnemyIdle);
        }
        break;
    }
}

// State 8: the group had no place for it.
void CEnemy__NoGroupPlace(CEnemy* self)
{
    CEnemy__SetState(self, kEnemyIdle);
}

// State 10: a shaman revives its partner, or gives it a shield if it is not dead.
void CEnemy__HelpPartner(CEnemy* self)
{
    Vec3f unused;                   // reserves the stack frame
    if (self->partner->state == kEnemyDead) {
        self->event = kCastRevive;
        CEnemy__SetState(self, kEnemyCast);
    } else {
        self->event = kCastShield;
        CEnemy__SetState(self, kEnemyCast);
    }
}

// State 9: backs away from the target.
void CEnemy__BackAway(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_SHAMAN: CEnemy__BackAwayShaman(self); break;
    case ENEMY_SPAWNER: CEnemy__BackAwaySpawner(self); break;
    }
}

// Shaman: runs to a point 10 units away from the target until the target is 9 units away. One with teleport points
// teleports instead.
void CEnemy__BackAwayShaman(CEnemy* self)
{
    if (self->teleportPoints) {
        self->event = kEnemyIdle;
        CEnemy__SetState(self, kEnemyTeleport);
        return;
    }
    switch (self->statePhase) {
    case 0:
        CActor__StartAnimation(self, 0x300, 0, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (self->targetDistSq < 81.0f) {
            Vec3f d;
            d = self->Pos() - self->goal;
            d.Normalize();
            d = d * 10.0f;
            d = d + self->goal;
            {
                Vec3f p(d);
                CEnemy__TurnToward(self, &p);
            }
            self->moveOn = 1;
            self->turnOn = 1;
            self->wantedYaw = self->aimYaw;
            self->turnTime = 0.0f;
            self->wantedSpeed = 4.5f;
            self->turnAbsolute = 1;
        } else {
            CActor__StartAnimation(self, 0x400, 0, 0, 0);
            CEnemy__SetPhase(self, 5);
            WaitForAnimation(self);
        }
        break;
    case 5:
        CEnemy__SetState(self, kEnemyIdle);
        break;
    }
}

// Spawner: jumps away from the target until the target is farther than its near distance or within its attack range.
void CEnemy__BackAwaySpawner(CEnemy* self)
{
    Vec3f away, vel;
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        CActor__StartAnimation(self, 0x500, 1, 0, 0);
        away = self->Pos() - self->goal;
        away.Normalize();
        away = away * 10.0f;
        away = away + self->goal;
        {
            Vec3f p;
            p = away;
            CEnemy__TurnToward(self, &p);
        }
        self->moveOn = 0;
        self->wantedSpeed = 0.0f;
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        // The events of the animation switch moveOn while the spawner is off the ground.
        if (self->moveOn) {
            vel = self->Pos() - self->goal;
            vel.Normalize();
            vel = vel * 6.0f;
            self->frictionEnabled = 0;
            SetVel(self, vel);
        } else {
            self->frictionEnabled = 1;
            Stop(self);
            if ((unsigned)AnimPlayer__GetFrame((char*)&self->ts->players[0]) > 25) CEnemy__SetPhase(self, 5);
        }
        break;
    case 5:
        if (self->targetDistSq > self->nearDistSq) {
            CMover__MoveForward(self, 0.0f);
            CActor__StartAnimation(self, 0x600, 0, 0, 0);
            CEnemy__SetState(self, kEnemyIdle);
        } else if (self->targetDistSq < self->attackRangeSq) {
            CMover__MoveForward(self, 0.0f);
            CActor__StartAnimation(self, 0x600, 0, 0, 0);
            CEnemy__SetState(self, kEnemyAttack);
        } else {
            CEnemy__SetPhase(self, 0);
        }
        break;
    }
}
}
