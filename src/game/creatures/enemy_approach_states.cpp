// Enemy states: coming near the target, no place in the group, backing away, and going to help a partner.
#include "game/functions.h"
#include "math/geom.h"
#include "game/enemy.h"
#include "game/query.h"

static inline const Vec3f& Aim(const CEnemy* self) { return self->aim; }
static inline void Stop(CEnemy* self) { self->vel = Vec3f(0.0f, 0.0f, 0.0f); }

extern "C" {
// ENEMY_STATE_APPROACH: comes near enough to the target to attack.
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
    case ENEMY_SPIDER_ANG: CEnemy__ApproachSpiderAngler(self); break;
    case ENEMY_HAPPY: CEnemy__ApproachHappy(self); break;
    }
}

// Happy: goes to the point it aims at. One that attacks (bHappyAttacks) aims half a unit above the target.
void CEnemy__ApproachHappy(CEnemy* self)
{
    if (self->busy) return;
    Vec3f d;
    switch (self->statePhase) {
    case kPhaseStart:
        CActor__StartAnimation(self, 0x100, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->teleportPoints) {
            Vec3f above = self->goal;
            above.y = Y(self->goal) + 0.5f;
            CEnemy__AimAt(self, above);
            if (self->targetDistSq > self->alertDistSq * 1.25) {
                CEnemy__SetState(self, ENEMY_STATE_IDLE);
                return;
            }
        }
        if (LenSq(self->aim - self->Pos()) > self->attackRangeSq) {
            d = self->aim - self->CActor::pos;
            d.Normalize();
            SetVel(self, d * 3.0f);
            CSimple__RotateToYAngle(self, self->aimYaw, 1.0f, 0.0f);
        } else {
            CEnemy__SetPhase(self, kPhaseEnd);
            d.Set(0.0f, 0.0f, 0.0f);
            self->vel = d;
        }
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        break;
    }
}

// Angler: turns to the target and walks to it; stands while the way is blocked.
void CEnemy__ApproachAngler(CEnemy* self)
{
    if (self->busy) return;
    CEnemy__AimAt(self, self->goal);
    switch (self->statePhase) {
    case kPhaseStart:
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        self->turnTime = Abs(self->aimTurn) * 0.125f;
        CActor__StartAnimation(self, 0x400, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun:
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
            self->weaponPart = kPartNeck6;
            CActor__StartAnimation(self, 0x700, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseEnd);
            WaitForAnimation(self);
        }
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        break;
    }
}

// Angler spider: walks to the target. When the way is blocked, and at random while it is more than 6 units away, it goes
// over to its special move: it shoots and disappears to the next named point.
void CEnemy__ApproachSpiderAngler(CEnemy* self)
{
    if (self->busy) return;
    CEnemy__AimAt(self, self->goal);
    switch (self->statePhase) {
    case kPhaseStart:
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        self->turnTime = Abs(self->aimTurn) * 0.125f;
        CActor__StartAnimation(self, 0x800, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun:
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        self->turnTime = 0.0f;
        self->turnOn = 1;
        self->wantedSpeed = 3.0f;
        if (CActor__IsWayAheadBlocked(self, 1.0f)) {
            CEnemy__SetState(self, ENEMY_STATE_SPECIAL);
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            return;
        }
        CActor__StartAnimation(self, 0xA00, 0, 0, 0);
        if (self->targetDistSq > 36.0f && RANDOM(0.0f, 100.0f) < 5.0f) {
            CEnemy__SetState(self, ENEMY_STATE_SPECIAL);
            return;
        }
        if (self->targetDistSq <= self->attackRangeSq) {
            self->weaponPart = kPartNeck3;
            CFighter__SelectWeapon(self, kWeaponClaws);
            CActor__StartAnimation(self, 0xC00, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseEnd);
            WaitForAnimation(self);
        }
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        break;
    }
}

// Spider: runs at the target after two animations, half transparent unless the target is in the form of the boar.
void CEnemy__ApproachSpider(CEnemy* self)
{
    if (self->busy) return;
    CEnemy__AimAt(self, self->goal);
    switch (self->statePhase) {
    case kPhaseStart:
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        self->turnTime = Abs(self->aimTurn) * 0.125f;
        CActor__StartAnimation(self, 0xA00, 0, 0, 0);
        CEnemy__SetPhase(self, 4);
        WaitForAnimation(self);
        break;
    case 4:
        CActor__StartAnimation(self, 0xB00, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        if (TargetAvatar(self)->inventory->guise != AVATAR_ITEM_BOAR) CEnemy__StartPhasing(self, ENEMY_HALF);
        break;
    case kPhaseRun:
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        self->wantedSpeed = 3.0f;
        if (self->targetDistSq <= self->attackRangeSq) {
            self->moveOn = 0;
            self->wantedSpeed = 0.0f;
            CFighter__SelectWeapon(self, kWeaponClaws);
            self->weaponPart = kPartJaw;
            CActor__StartAnimation(self, 0xD00, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseEnd);
            WaitForAnimation(self);
        } else if (CActor__IsWayAheadBlocked(self, 1.0f) || self->targetDistSq > self->nearDistSq + 4.0f) {
            CEnemy__SetState(self, ENEMY_STATE_ALERT);
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
        }
        break;
    case kPhaseEnd:
        CFighter__SelectWeapon(self, kWeaponClaws);
        CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        break;
    }
}

// Spawner: lifts off (phase 3), throws aside an avatar that it hits meanwhile, then hovers to the target. It lands (kPhaseEnd)
// when the target is too far away or when it has fewer than three helpers left.
void CEnemy__ApproachSpawner(CEnemy* self)
{
    if (self->busy) return;
    self->wantedYaw = self->targetYaw;
    self->turnAbsolute = 1;
    switch (self->statePhase) {
    case kPhaseStart:
        self->moveOn = 0;
        self->turnOn = 0;
        self->event = 0;
        self->wantedSpeed = 0.0f;
        self->turnTime = 0.0f;
        if (!self->effects[0]) {
            self->effects[0] = ParticleEmitter__Create("OctoHover", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
            Sound__StopHandle(&self->loopSounds[0]);
            Sfx__Play3D("spawner_rumble_loop", self, 0.0f, 0.0f, &self->loopSounds[0]);
            Sound__StopHandle(&self->loopSounds[1]);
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
            CEnemy__SetPhase(self, kPhaseRun);
            self->envActiveLocked = 0;
        } else if (self->event) {
            self->event = 0;
            Vec3f p;
            ZeroVec(p);
            SetX(p, -8.0f);
            SetY(p, 1.0f);
            p = p * self->Rot();
            CAvatar* avatar = TargetAvatar(self);
            p = p + self->goal;
            CAvatar__JumpToAboveGoal(avatar, p, Y(p) + 1.0f);
            CAvatar__JumpToAboveBoth(avatar, p, 0.75f);
            if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
        }
        break;
    case kPhaseRun:
        if (!self->flightStarted) CEnemy__StartFlightClock(self);
        if (self->targetDistSq > self->farDistSq + 50.0f) {
            CEnemy__SetPhase(self, kPhaseEnd);
        } else if (self->targetDistSq > self->farDistSq) {
            CEnemy__ForgetDeadHelpers(self);
            if (self->gunkHits <= 2) {
                CEnemy__SetPhase(self, kPhaseEnd);
                return;
            }
            self->turnTime = 0.2f;
            if (Abs(self->targetTurn) < Rad(90.0f)) CEnemy__Accelerate(self, 3.0f, 0.1f, CEnemy__GetFlightTime(self));
            else CEnemy__Decelerate(self, 1.0f, 0.5f, CEnemy__GetFlightTime(self));
        } else if (self->targetDistSq > self->nearDistSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) CEnemy__Accelerate(self, 2.0f, 0.1f, CEnemy__GetFlightTime(self));
            else CEnemy__Decelerate(self, 1.0f, 0.75f, CEnemy__GetFlightTime(self));
            CEnemy__ScaleTurnTime(self, 0.75f, 4.0f);
        } else if (self->targetDistSq > self->attackRangeSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) CEnemy__Accelerate(self, 6.0f, 0.05f, CEnemy__GetFlightTime(self));
            else CEnemy__Decelerate(self, 3.0f, 0.75f, CEnemy__GetFlightTime(self));
            CEnemy__ScaleTurnTime(self, 0.75f, 6.0f);
        } else if (Abs(self->targetTurn) > Rad(45.0f)) {
            CEnemy__Accelerate(self, 6.0f, 0.5f, CEnemy__GetFlightTime(self));
            self->turnTime = 0.25f;
        } else {
            CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        }
        if (self->vel.y > 0.1f) self->gravity = -9.0f;
        break;
    case kPhaseEnd:
        CEnemy__SetBox(self, 0.9f, 1.0f, 0.9f, 0.45f);
        self->moveOn = 0;
        self->turnOn = 0;
        self->gravity = -9.0f;
        CMover__MoveForward(self, 0.0f);
        Sound__StopHandle(&self->loopSounds[0]);
        Sound__StopHandle(&self->loopSounds[1]);
        RemoveEffect(self->effects[0]);
        self->startPos = self->CActor::pos;
        CEnemy__StopWeapon(self);
        CActor__StartAnimation(self, 0xC00, 0, 0, 0);
        CEnemy__SetState(self, ENEMY_STATE_ALERT);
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
    case kPhaseStart:
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->targetDistSq > self->farDistSq) {
            CActor__StartAnimation(self, 0xD00, 0, 0, 0);
            WaitForAnimation(self);
            CEnemy__SetState(self, ENEMY_STATE_ALERT);
            return;
        }
        if (self->targetDistSq > self->nearDistSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) CEnemy__Accelerate(self, 2.0f, 0.05f, CEnemy__GetFlightTime(self));
            else CEnemy__Decelerate(self, 1.5f, 0.75f, CEnemy__GetFlightTime(self));
            CEnemy__ScaleTurnTime(self, 1.0f, 3.0f);
        } else if (self->targetDistSq > self->attackRangeSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) CEnemy__Accelerate(self, 5.0f, 0.05f, CEnemy__GetFlightTime(self));
            else CEnemy__Decelerate(self, 2.0f, 0.7f, CEnemy__GetFlightTime(self));
            CEnemy__ScaleTurnTime(self, 1.0f, 5.0f);
        } else if (Abs(self->targetTurn) > Rad(45.0f)) {
            CEnemy__Accelerate(self, 6.0f, 0.5f, CEnemy__GetFlightTime(self));
            self->turnTime = 0.25f;
        } else {
            CEnemy__SetPhase(self, kPhaseEnd);
        }
        if (self->vel.y > 0.1f) self->gravity = -9.0f;
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        break;
    }
}

// Puffer: flies to a point 2 units above the target, then stays above it for a second.
// It leaves alone a target that holds something.
void CEnemy__ApproachPuffer(CEnemy* self)
{
    if (self->targetDistSq > 1000000.0f) {
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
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
    if (TargetAvatar(self)->held) {
        CEnemy__SetState(self, ENEMY_STATE_ALERT);
        return;
    }
    switch (self->statePhase) {
    case kPhaseStart:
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
            CEnemy__SetPhase(self, kPhaseRun);
            CActor__StartAnimation(self, 0x700, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 1.0f;
            if (self->effects[0]) ParticleEmitter__Kill(self->effects[0]);
            self->effects[0] = ParticleEmitter__Create("PufferTrail", &self->CActor::pos, 0, &trailAccel, 0, 0, 0, 0, -1);
        }
        break;
    case kPhaseRun:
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
            if (self->effects[0]) ParticleEmitter__Kill(self->effects[0]);
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            ZeroVec(v);
            SetVel(self, v);
            CEnemy__SetPhase(self, kPhaseEnd);
        }
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_ATTACK);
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
            CEnemy__SetState(self, ENEMY_STATE_NO_PLACE);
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
    CEnemy__AimAt(self, t);
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = 0;
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        if (self->kind != ENEMY_GRUNT) {
            CEnemy__SetPhase(self, kPhaseRun);
            break;
        }
        self->turnTime = Abs(self->aimTurn) * 0.11111111f;
        CActor__StartAnimation(self, 0x400, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun:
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
                CEnemy__SetState(self, ENEMY_STATE_ATTACK);
                t.Set(0.0f, 0.0f, 0.0f);
                self->vel = t;
                self->moveOn = 0;
            } else {
                CActor__StartAnimation(self, 0x1700, 0, 0, 0);
                t.Set(0.0f, 0.0f, 0.0f);
                self->vel = t;
                self->moveOn = 0;
                CEnemy__SetPhase(self, kPhaseEnd);
                WaitForAnimation(self);
            }
        } else if (self->targetDistSq > 250.0f) {
            if (self->group) EnemyGroup__ReleaseAttackPoint(self->group, self);
            self->wantedSpeed = 0.0f;
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            self->startPos = self->home;
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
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
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_ATTACK);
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
            CEnemy__SetState(self, ENEMY_STATE_NO_PLACE);
            return;
        }
        EnemyGroup__GetAttackPoint(self->group, self, &t);
    } else {
        t = self->goal;
    }
    if (LenSq(self->Pos() - t) <= 1.0f) t = self->goal;
    CEnemy__AimAt(self, t);
    switch (self->statePhase) {
    case kPhaseStop: break;
    case kPhaseStart:
        self->wantedYaw = self->aimYaw;
        self->turnTime = Abs(self->aimTurn) * 0.125f;
        self->turnAbsolute = 1;
        CActor__StartAnimation(self, 0x800, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun:
        self->turnAbsolute = 1;
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->wantedSpeed = 1.0f;
        self->turnOn = 1;
        if (!CActor__IsWayAheadBlocked(self, 1.0f)) {
            if (!self->effects[0])
                self->effects[0] = ParticleEmitter__Create("NMStalkerMove", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
            CActor__StartAnimation(self, 0x900, 0, 0, 0);
        } else {
            RemoveEffect(self->effects[0]);
            CActor__StartAnimation(self, 0x100, 0, 0, 0);
            CMover__MoveForward(self, 0.0f);
        }
        if (self->targetDistSq < 42.25f) {
            if (self->targetDistSq > self->attackRangeSq) {
                if (self->phasingState == ENEMY_OPAQUE) CEnemy__StartPhasing(self, ENEMY_HALF);
            }
        } else if (self->phasingState == ENEMY_HALF) {
            CEnemy__StartPhasing(self, ENEMY_OPAQUE);
        }
        if (self->targetDistSq <= self->attackRangeSq) {
            RemoveEffect(self->effects[0]);
            CActor__StartAnimation(self, 0xA00, 0, 0, 0);
            CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        } else if (self->targetDistSq > 110.0f) {
            self->startPos = self->CActor::pos;
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
        }
        break;
    }
}

// Shaman: goes to the point 10 units from the target in the direction of its place in the group. It teleports when that point is more
// than 5 units away, and backs away when the target comes nearer than 2. Without a group the point is 5 units behind the target,
// seen from the shaman, so it always teleports.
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
            CEnemy__SetState(self, ENEMY_STATE_ATTACK);
            return;
        } else {
            self->event = ENEMY_STATE_ATTACK;
            CEnemy__SetState(self, ENEMY_STATE_SPECIAL);
            return;
        }
    }
    if (self->group) {
        if (!EnemyGroup__ReserveAttackPoint(self->group, self, 0)) {
            CEnemy__SetState(self, ENEMY_STATE_NO_PLACE);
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
    CEnemy__AimAt(self, t);
    if (LenSq(t.Ref() - self->Pos()) > 25.0f) {
        self->event = ENEMY_STATE_ATTACK;
        CEnemy__SetState(self, ENEMY_STATE_SPECIAL);
        return;
    }
    switch (self->statePhase) {
    case kPhaseStart:
        if (LenSq(self->Pos() - t.Ref()) < 2.0f) {
            CEnemy__SetPhase(self, kPhaseEnd);
        } else {
            self->wantedYaw = self->aimYaw;
            self->turnTime = 0.0f;
            self->turnAbsolute = 1;
            self->turnOn = 1;
            CActor__StartAnimation(self, 0x300, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseRun);
        }
        break;
    case kPhaseRun:
        if (CActor__IsWayAheadBlocked(self, 1.0f) || LenSq(self->Pos() - t.Ref()) < 2.0f) {
            CActor__StartAnimation(self, 0x400, 1, 0, 0);
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, kPhaseEnd);
            WaitForAnimation(self);
        } else if (self->targetDistSq < 4.0f) {
            CEnemy__SetState(self, ENEMY_STATE_BACK_AWAY);
        } else {
            self->turnTime = 0.0f;
            self->wantedYaw = self->aimYaw;
            self->wantedSpeed = 4.5f;
            self->turnAbsolute = 1;
            self->turnOn = 1;
            self->moveOn = 1;
        }
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        break;
    }
}

// Warrior: walks to the target. When the way is blocked it stands, or leaves the state if the target is far away or not in
// front of it. The events of the animation switch moveOn.
void CEnemy__ApproachWarrior(CEnemy* self)
{
    Vec3f unused;                   // not used, only takes room in the stack frame
    CEnemy__AimAt(self, self->goal);
    switch (self->statePhase) {
    case kPhaseStart:
        self->wantedSpeed = 2.5f;
        CActor__StartAnimation(self, 0xB00, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        if (CActor__IsWayAheadBlocked(self, 2.0f)) {
            if (self->targetDistSq > self->alertDistSq) {
                CEnemy__SetState(self, ENEMY_STATE_IDLE);
            } else if (Abs(self->targetTurn) > Rad(30.0f)) {
                CEnemy__StopClubTrail(self);
                CEnemy__SetState(self, ENEMY_STATE_ALERT);
            } else {
                CEnemy__StopClubTrail(self);
                CActor__StartAnimation(self, 0x100, 0, 0, 0);
            }
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
        } else if (self->targetDistSq <= self->attackRangeSq) {
            CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        } else if (self->targetDistSq > self->alertDistSq) {
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
        }
        break;
    }
}

// ENEMY_STATE_NO_PLACE: the group had no place for it.
void CEnemy__NoGroupPlace(CEnemy* self)
{
    CEnemy__SetState(self, ENEMY_STATE_IDLE);
}

// ENEMY_STATE_HELP_PARTNER: a shaman revives its partner, or gives it a shield if it is not dead.
void CEnemy__HelpPartner(CEnemy* self)
{
    Vec3f unused;                   // not used, only takes room in the stack frame
    if (self->partner->state == ENEMY_STATE_DEAD) {
        self->event = ENEMY_CAST_REVIVE;
        CEnemy__SetState(self, ENEMY_STATE_CAST);
    } else {
        self->event = ENEMY_CAST_SHIELD;
        CEnemy__SetState(self, ENEMY_STATE_CAST);
    }
}

// ENEMY_STATE_BACK_AWAY: backs away from the target.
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
        self->event = ENEMY_STATE_IDLE;
        CEnemy__SetState(self, ENEMY_STATE_SPECIAL);
        return;
    }
    switch (self->statePhase) {
    case kPhaseStart:
        CActor__StartAnimation(self, 0x300, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->targetDistSq < 81.0f) {
            Vec3f d;
            d = self->Pos() - self->goal;
            d.Normalize();
            d = d * 10.0f;
            d = d + self->goal;
            CEnemy__AimAt(self, d);
            self->moveOn = 1;
            self->turnOn = 1;
            self->wantedYaw = self->aimYaw;
            self->turnTime = 0.0f;
            self->wantedSpeed = 4.5f;
            self->turnAbsolute = 1;
        } else {
            CActor__StartAnimation(self, 0x400, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseEnd);
            WaitForAnimation(self);
        }
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// Spawner: jumps away from the target until the target is farther than its near distance or within its attack range.
void CEnemy__BackAwaySpawner(CEnemy* self)
{
    Vec3f away, vel;
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        CActor__StartAnimation(self, 0x500, 1, 0, 0);
        away = self->Pos() - self->goal;
        away.Normalize();
        away = away * 10.0f;
        away = away + self->goal;
        CEnemy__AimAt(self, away);
        self->moveOn = 0;
        self->wantedSpeed = 0.0f;
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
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
            if (AnimPlayer__GetFrame(&self->ts->players[0]) > 25) CEnemy__SetPhase(self, kPhaseEnd);
        }
        break;
    case kPhaseEnd:
        if (self->targetDistSq > self->nearDistSq) {
            CMover__MoveForward(self, 0.0f);
            CActor__StartAnimation(self, 0x600, 0, 0, 0);
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
        } else if (self->targetDistSq < self->attackRangeSq) {
            CMover__MoveForward(self, 0.0f);
            CActor__StartAnimation(self, 0x600, 0, 0, 0);
            CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        } else {
            CEnemy__SetPhase(self, kPhaseStart);
        }
        break;
    }
}
}
