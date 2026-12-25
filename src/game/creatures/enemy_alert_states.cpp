// State "alert" of the enemies: the avatar came near, each kind reacts in its own way before it approaches or attacks.
#define OWNS_800BA2A8
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/floater.h"

// CEnemy::state, the ones used here.
enum {
    kStateIdle = 1,
    kStateAlert = 2,
    kStateApproach = 7,
    kStateSpecialAttack = 16
};

// CEnemy::stateFlags of an alert puffer.
enum { kPufferRises = 4 };

extern "C" {
extern S32 lbl_80405F88;                // random seed

void TurnToward(CEnemy* self, Vec3f point) asm("CEnemy__TurnToward");
int PlaySoundOn(const char* name, CActor* actor, int slot) asm("Sfx__Play3DDefault");

void CEnemy__AlertSpiderAngler(CEnemy* self);
void CEnemy__AlertHappy(CEnemy* self);
void CEnemy__AlertSpider(CEnemy* self);
void CEnemy__AlertOctopus(CEnemy* self);
void CEnemy__AlertGrunt(CEnemy* self);
void CEnemy__AlertWarrior(CEnemy* self);
void CEnemy__AlertStalker(CEnemy* self);
void CEnemy__AlertImp(CEnemy* self);
void CEnemy__AlertAngler(CEnemy* self);
void CEnemy__AlertPuffer(CEnemy* self);
void CEnemy__AlertSpawner(CEnemy* self);
}

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, lo, hi)
static inline Vec3f& Pos(CEnemy* self) { return self->CActor::pos; }

// Runs the state for the kind of the enemy.
extern "C" void CEnemy__UpdateAlert(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_NONE:
        break;
    case ENEMY_GRUNT:
        CEnemy__AlertGrunt(self);
        break;
    case ENEMY_SHAMAN:
        if (!self->isStationary) CEnemy__SetState(self, kStateApproach);
        else CEnemy__SetState(self, kStateIdle);
        break;
    case ENEMY_WARRIOR:
        CEnemy__AlertWarrior(self);
        break;
    case ENEMY_STALKER:
        CEnemy__AlertStalker(self);
        break;
    case ENEMY_IMP:
        CEnemy__AlertImp(self);
        break;
    case ENEMY_ANGLER:
        CEnemy__AlertAngler(self);
        break;
    case ENEMY_SPAWNER:
        CEnemy__AlertSpawner(self);
        break;
    case ENEMY_PUFFER:
        CEnemy__AlertPuffer(self);
        break;
    case ENEMY_OCTOPUS:
        CEnemy__AlertOctopus(self);
        break;
    case ENEMY_SPIDER:
        CEnemy__AlertSpider(self);
        break;
    case ENEMY_SPIDER_ANG:
        CEnemy__AlertSpiderAngler(self);
        break;
    case ENEMY_HAPPY:
        CEnemy__AlertHappy(self);
        break;
    default:
        CEnemy__SetState(self, kStateIdle);
        break;
    }
}

// Angler spider.
extern "C" void CEnemy__AlertSpiderAngler(CEnemy* self) { CEnemy__SetState(self, kStateApproach); }

// Happy: floats behind the head of the avatar and looks for circuit gunk every 5 seconds.
extern "C" void CEnemy__AlertHappy(CEnemy* self)
{
    if (self->busy) return;
    Vec3f v;
    Vec3f jitter;
    switch (self->statePhase) {
    case 0:
        CActor__StartAnimation(self, 0x100, 0, 0, 0);
        CEnemy__SetPhase(self, 1);
        v = self->CActor::pos;
        TurnToward(self, v);
        self->busyUntil = gTime.prevTime + 5.0f;
        break;
    case 1:
        if (LenSq(self->Pos() - self->home) > self->alertDistSq + 50.0f) {
            CEnemy__SetState(self, kStateIdle);
            return;
        }
        if (gTime.prevTime > self->busyUntil) {
            self->busyUntil = gTime.prevTime + 5.0f;
            if (CEnemy__FindCircuitGunk(self)) {
                CEnemy__SetPhase(self, 5);
                return;
            }
        }
        v.Set(0.0f, 2.75f, -3.0f);
        v = v * self->target->rot;
        v = v + self->target->pos;
        if (LenSq(v - self->CActor::pos) > 0.1) {
            ZeroVec(jitter);
            jitter.x = RANDOM(-1.5f, 1.5f);
            jitter.y = RANDOM(-1.5f, 1.5f);
            jitter.z = RANDOM(-1.5f, 1.5f);
            jitter.Normalize();
            jitter *= 0.2f;
            v = v + jitter;
            TurnToward(self, v);
        }
        v = self->aim - self->CActor::pos;
        v.Normalize();
        if (LenSq(self->aim - self->CActor::pos) > 1.0f) v *= 5.0f;
        else v *= 0.5f;
        self->vel = v;
        CSimple__RotateToYAngle(self, self->aimYaw, 1.0f, 0.0f);
        break;
    case 5:
        CEnemy__SetState(self, kStateApproach);
        break;
    }
}

// Spider: approaches a near avatar; for one farther off it plays an animation first and then shoots if that one stays away.
// The original adds 25 to the square of the distance.
extern "C" void CEnemy__AlertSpider(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        self->startPos = self->CActor::pos;
        if (self->targetDistSq > self->nearDistSq) {
            if (self->targetDistSq > self->alertDistSq + 25.0f) CEnemy__SetState(self, kStateIdle);
            else CEnemy__SetPhase(self, 1);
        } else {
            CEnemy__SetState(self, kStateApproach);
        }
        break;
    case 1:
        if (self->event == 0) {
            CEnemy__StartPhasing(self, 0);
            CActor__StartAnimation(self, 0x1200, 0, 0, 0);
            self->event = 1;
            self->busy = 1;
            self->busySince = gTime.prevTime;
        } else {
            CEnemy__SetPhase(self, 5);
        }
        break;
    case 5:
        if (self->effects[0]) {
            ParticleEmitter__Kill((void*)self->effects[0]);
            self->effects[0] = 0;
        }
        if (self->targetDistSq <= self->nearDistSq) {
            CEnemy__SetState(self, kStateApproach);
        } else {
            self->event = 0;
            CEnemy__SetState(self, kStateSpecialAttack);
        }
        break;
    }
}

// Octopus: takes off and spins towards the avatar. CEnemy::event set while it rises throws the avatar to its side.
extern "C" void CEnemy__AlertOctopus(CEnemy* self)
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
        if (self->effects[0] == 0) {
            self->effects[0] = (U32)ParticleEmitter__Create("OctoHover", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
            SfxLoop__Stop(&self->loopSounds[0]);
            Sfx__Play3D("octopus_rumble_loop", self, 0.0f, 0.0f, &self->loopSounds[0]);
            SfxLoop__Stop(&self->loopSounds[1]);
            Sfx__Play3D("octopus_spin_loop", self, 0.0f, 0.0f, &self->loopSounds[1]);
        }
        CActor__StartAnimation(self, 0xB00, 0, 0, 0);
        self->envActive = 1;
        self->envActiveLocked = 1;
        CSimple__UpdateCollisionMask(self);
        CEnemy__SetPhase(self, 3);
        self->busy = 1;
        self->busySince = gTime.prevTime;
        break;
    case 3:     // rises
        if (CEnemy__RiseToHeight(self, 0.5f)) {
            CEnemy__SetBox(self, 0.9f, 2.0f, 0.9f, 0.2f);
            CMover__SetStepUpHeight(self, 0.15f);
            CEnemy__SetPhase(self, 1);
            self->envActiveLocked = 0;
        } else if (self->event) {
            self->event = 0;
            Vec3f to;
            ZeroVec(to);
            SetX(to, -8.0f);
            SetY(to, 1.0f);
            to = to * self->Rot();
            CAvatar* avatar = (CAvatar*)self->target;
            to = to + self->goal;
            CAvatar__JumpToAboveGoal(avatar, &to, Y(to) + 1.0f);
            CAvatar__JumpToAboveBoth(avatar, &to, 0.75f);
            if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
        }
        break;
    case 1:     // flies
        if (self->flightStarted == 0) CEnemy__StartFlightClock(self);
        if (self->targetDistSq > self->alertDistSq + 25.0f) {
            CActor__StartAnimation(self, 0xD00, 0, 0, 0);
            CEnemy__SetPhase(self, 5);
            self->busy = 1;
            self->busySince = gTime.prevTime;
        } else if (self->targetDistSq > self->farDistSq - 25.0f) {
            self->turnTime = 0.1f;
            if (Abs(self->targetTurn) < lbl_80406F88 * 90.0f) CEnemy__Accelerate(self, 3.0f, 0.1f, CEnemy__GetFlightTime(self));
            else CEnemy__Decelerate(self, 1.0f, 0.5f, CEnemy__GetFlightTime(self));
            if (self->vel.y > 0.1f) self->gravity = -9.0f;
        } else {
            CEnemy__SetState(self, kStateApproach);
        }
        break;
    case 5:     // has landed
        self->moveOn = 0;
        self->gravity = -9.0f;
        CMover__MoveForward(self, 0.0f);
        self->startPos = self->CActor::pos;
        CEnemy__SetState(self, kStateIdle);
        break;
    }
}

// Grunt: alerts the idle grunts and shamans of its group and approaches after up to a second.
extern "C" void CEnemy__AlertGrunt(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        if (self->group) {
            EnemyGroup__SetStateOf((char*)self->group, kStateAlert, ENEMY_GRUNT, kStateIdle);
            EnemyGroup__SetStateOf((char*)self->group, kStateAlert, ENEMY_SHAMAN, kStateIdle);
        }
        {
            float now = gTime.prevTime;
            float delay = RANDOM(0.0f, 1.0f);
            self->busyUntil = now + delay;
        }
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (gTime.prevTime > self->busyUntil) CEnemy__SetPhase(self, 5);
        break;
    case 5:
        CEnemy__SetState(self, kStateApproach);
        break;
    }
}

// Warrior: turns to the avatar, winds up and holds its effect until the avatar is in reach or leaves. A stationary one
// starts over when the avatar gets out of its front or its range.
extern "C" void CEnemy__AlertWarrior(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        if (self->targetDistSq > self->alertDistSq) {
            CEnemy__SetState(self, kStateIdle);
            return;
        }
        TurnToward(self, self->goal);
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        self->turnTime = Abs(self->aimTurn) * 0.125f;
        CActor__StartAnimation(self, 0x600, 0, 0, 0);
        CEnemy__SetPhase(self, 1);
        self->busy = 1;
        self->busySince = gTime.prevTime;
        break;
    case 1:
        CEnemy__StartClubTrail((char*)self);
        CActor__StartAnimation(self, 0xF00, 0, 0, 0);
        CEnemy__SetPhase(self, 5);
        break;
    case 5:
        if (!self->isStationary) {
            TurnToward(self, self->goal);
            self->wantedYaw = self->aimYaw;
            self->turnAbsolute = 1;
            self->turnTime = 0.0f;
            self->turnOn = 1;
            if (self->targetDistSq <= self->attackRangeSq) {
                CEnemy__SetState(self, kStateApproach);
            } else if (self->targetDistSq > self->alertDistSq + 3.0f) {
                CEnemy__StopClubTrail(self);
                CActor__StartAnimation(self, 0x1200, 0, 0, 0);
                CEnemy__SetState(self, kStateIdle);
                self->busy = 1;
                self->busySince = gTime.prevTime;
            }
        } else if (Abs(self->targetTurn) > 0.5f || self->targetDistSq > self->alertDistSq) {
            CEnemy__SetPhase(self, 0);
        }
        break;
    }
}

// Stalker: alerts the idle stalkers of its group and approaches at once.
extern "C" void CEnemy__AlertStalker(CEnemy* self)
{
    EnemyGroup* group = self->group;
    if (group) EnemyGroup__SetStateOf((char*)group, kStateAlert, ENEMY_STALKER, kStateIdle);
    CEnemy__SetState(self, kStateApproach);
}

// Imp: alerts the idle imps of its group and approaches after up to a second.
extern "C" void CEnemy__AlertImp(CEnemy* self)
{
    switch (self->statePhase) {
    case 0:
        if (self->group) EnemyGroup__SetStateOf((char*)self->group, kStateAlert, ENEMY_IMP, kStateIdle);
        {
            float now = gTime.prevTime;
            float delay = RANDOM(0.0f, 1.0f);
            self->busyUntil = now + delay;
        }
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (gTime.prevTime > self->busyUntil) CEnemy__SetPhase(self, 5);
        break;
    case 5:
        CEnemy__SetState(self, kStateApproach);
        break;
    }
}

// Angler: approaches an avatar that is alive.
extern "C" void CEnemy__AlertAngler(CEnemy* self)
{
    if (((CAvatar*)self->target)->health <= 0.0f) CEnemy__SetState(self, kStateIdle);
    else CEnemy__SetState(self, kStateApproach);
}

// Puffer: stalks the avatar. It only advances while the avatar looks away, circles one that holds something, and
// bobs around 2 units above it. nearDist, farDist and alertDist are compared with the square of the distance.
extern "C" void CEnemy__AlertPuffer(CEnemy* self)
{
    if (self->targetDistSq > 1000000.0f) {
        CEnemy__SetState(self, kStateIdle);
        return;
    }
    Vec3f v(0.0f, 0.0f, 0.0f);
    self->vel = v;
    self->moveOn = 0;
    CMover__MoveForward(self, 0.0f);
    switch (self->statePhase) {
    case 0:
        CActor__StartAnimation(self, 0x100, 0, 0, 0);
        self->stateFlags = kPufferRises;
        CSimple__RotateToYAngle(self, self->targetYaw, 0.5f, 0.0f);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (self->targetDistSq < self->nearDist) {
            CEnemy__SetPhase(self, 5);
            return;
        }
        if (!self->rotatingToY) CSimple__RotateToYAngle(self, self->targetYaw, 0.0f, 0.0f);
        if (!((CAvatar*)self->target)->held) {
            Vec3f d = Pos(self) - self->goal;
            float turn = YawN(d);
            turn = WrapPiN(turn - ((CAvatar*)self->target)->yaw);
            if (Abs(turn) > lbl_80406F88 * 90.0f) {
                if (self->targetDistSq < self->farDist) {
                    CEnemy__SetPhase(self, 5);
                    return;
                }
                self->moveOn = 1;
                CMover__MoveForward(self, 3.0f);
                v = self->vel;
            } else {
                self->moveOn = 0;
            }
        } else {
            SetX(v, 1.0f);
            float range = self->alertDist * 0.5f;
            if (self->targetDistSq > range) SetZ(v, 1.0f);
            else if (self->targetDistSq < range - 3.0f) SetZ(v, -1.0f);
            if (self->targetDistSq < 1.0f) SetZ(v, -5.0f);
            if (self->wantedSpeed < 4.5f) self->wantedSpeed += gTime.dt * 1.5f;
            if (self->wantedSpeed > 4.5f) self->wantedSpeed = 4.5f;
            v = v * self->wantedSpeed;
            v = v * self->Rot();
            self->vel = v;
        }
        if (Pos(self).y < Y(self->goal) + 1.5f) self->stateFlags |= kPufferRises;
        else if (Pos(self).y > Y(self->goal) + 2.5f) self->stateFlags &= ~kPufferRises;
        if (self->stateFlags == kPufferRises) SetY(v, 0.5f);
        else SetY(v, -0.5f);
        self->vel = v;
        break;
    case 5:
        CEnemy__SetState(self, kStateApproach);
        break;
    }
}

// Spawner: summons helpers until it has three, then waits for the avatar to come near or leave.
extern "C" void CEnemy__AlertSpawner(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        if (self->gunkHits <= 2) {
            PlaySoundOn("spawner_spawn", self, 0);
            CEnemy__SpawnHelper((char*)self);
        } else {
            CEnemy__ForgetDeadHelpers(self);
            CActor__StartAnimation(self, 0xE00, 0, 0, 0);
            CEnemy__SetPhase(self, 1);
        }
        break;
    case 1: {
        float distSq = self->targetDistSq;
        if (distSq - 1.0f < self->farDistSq) CEnemy__SetState(self, kStateApproach);
        else if (distSq > self->alertDistSq) CEnemy__SetState(self, kStateIdle);
        else if (gTime.prevTime > self->respawnTime) CEnemy__SetPhase(self, 0);
        break;
    }
    }
}
