// Enemy states: rising again, a shaman that casts on another enemy, and what the weapons do: stunned, pulled by a grapnel bola,
// lifted by a MERV bola, bound by a juju bola.
#include "game/functions.h"
#include "game/enemy.h"
#include "game/effect.h"
#include "game/events.h"
#include "game/exploder.h"
#include "game/pickups.h"

enum { kPhaseRise = 3 };                    // CEnemy::statePhase of a MERV bola

// Stars around the head for the next four seconds; `up` is not used. Also a macro: a function gives other code for the vectors.
#define START_STUN_EFFECT(self)                                                        \
    {                                                                                  \
        self->busyUntil = gTime.prevTime + 4.0f;                                       \
        Vec3f up;                                                                      \
        ZeroVec(up);                                                                   \
        SetY(up, 1.0f);                                                                \
        if (self->effects[1] != 0) ParticleEmitter__Kill(self->effects[1]);                      \
        Vec3f head;                                                                    \
        head = CActor__GetBonePos(self, CActor__GetBoneIdByName(self, "head"));         \
        self->effects[1] = ParticleEmitter__Create("WoodyStunned", &head, 0, 0, 0, 0, 1, 0, -1); \
    }

// ENEMY_STATE_RESPAWN, an enemy rises from its pieces: for two seconds they are pulled to it, then it is whole again.
extern "C" void CEnemy__StateRespawn(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->isStationary) self->CActor::pos = self->home;
        self->ignoreInterface = 0;
        self->ignoreActor = 0;
        self->ignoredActor = 0;
        CActor__PlaceOnGround(self, 0.0f);
        // There are no breaks here: a grunt gets the effects of all three.
        switch (self->kind) {
        case ENEMY_GRUNT:
            self->respawnTime = gTime.prevTime + 2.0f;
            Sfx__Play3DAtPos("grunt_respawn", &self->CActor::pos, 0);
            SpawnEnemyEffect("WoodyResSM", &self->CActor::pos);
            CEnemy__SetPhase(self, kPhaseRun);
        case ENEMY_SHAMAN:
            self->respawnTime = gTime.prevTime + 2.0f;
            Sfx__Play3DAtPos("shaman_respawn", &self->CActor::pos, 0);
            SpawnEnemyEffect("shaman_respawn", &self->CActor::pos);
            CEnemy__SetPhase(self, kPhaseRun);
        case ENEMY_WARRIOR:
            self->respawnTime = gTime.prevTime + 2.0f;
            Sfx__Play3DAtPos("warrior_respawn", &self->CActor::pos, 0);
            SpawnEnemyEffect("warrior_respawn", &self->CActor::pos);
            CEnemy__SetPhase(self, kPhaseRun);
            break;
        }
        break;
    case kPhaseRun:
        switch (self->kind) {
        case ENEMY_GRUNT:
        case ENEMY_WARRIOR:
        case ENEMY_SHAMAN:
            if (gTime.prevTime >= self->respawnTime) CEnemy__SetPhase(self, kPhaseEnd);
            for (EnemyPiece* piece = self->pieces; piece; piece = piece->next) {
                if (piece->body->Pos().y < self->Pos().y - 3.0f) SetY(piece->body->pos, self->Pos().y);
                if (piece->pullTime < gTime.prevTime + 1.0f) {
                    Vec3f v;
                    v = self->CActor::pos - piece->body->pos;
                    Mtx33& rot = piece->body->rot;
                    rot.SetRotY(YawN(v));
                    ZeroVec(v);
                    // Mostly sideways, so that it circles around the enemy.
                    if (piece->pullTime < gTime.prevTime) {
                        SetZ(v, 3.5f);
                        v.x = 9.0f;
                    } else {
                        SetZ(v, 3.5f - (piece->pullTime - gTime.prevTime));
                        v.x = 4.0f;
                    }
                    v = v * piece->body->Rot();
                    float dy = piece->body->pos.y - Y(self->CActor::pos);
                    if (dy < 1.0f) {
                        // The first test is always true.
                        if (dy < 1.5f) SetY(v, 0.5f);
                        else SetY(v, 1.0f);
                    }
                    piece->body->vel = v;
                    piece->body->UpdateInstanceMatrix();
                    piece->body->OnMoved();
                }
            }
            break;
        }
        break;
    case kPhaseEnd:
        self->Hide(0);
        CProtagonist__EnableCollision(self);
        CEnemy__ReleaseBodyParts(self, 0.0f);
        self->health = 1.0f;
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        switch (self->kind) {
        case ENEMY_WARRIOR:
            break;
        case ENEMY_SHAMAN:
            CEnemy__ShowEffects(self);
            CSimple__AddShadow(self, 0.5f, 0.8f);
            break;
        case ENEMY_GRUNT:
            CSimple__AddShadow(self, 0.5f, 0.8f);
            CActor__StartAnimation(self, 0x900, 0, 0, 0);
            CEnemy__ShowEffects(self);
            WaitForAnimation(self);
            break;
        }
        break;
    }
}

// ENEMY_STATE_CAST, a shaman casts on its partner: a shield, or back to life. For another shaman it waits a second first.
extern "C" void CEnemy__StateShamanCast(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart: {
        if (self->kind != ENEMY_SHAMAN) return;
        CEnemy* partner = self->partner;
        Vec3f d;
        d = partner->Pos() - self->Pos();
        self->wantedYaw = YawN(d);
        self->turnAbsolute = 1;
        self->turnOn = 1;
        self->turnTime = 0.0f;
        if (partner->kind == ENEMY_SHAMAN && self->stateTime + 1.0f > gTime.prevTime) return;
        CActor__StartAnimation(self, 0x800, 1, 0, 0);
        switch (self->event) {
        case ENEMY_CAST_REVIVE: SpawnEnemyEffect("WoodyResDR_Spell", &self->CActor::pos); break;
        case ENEMY_CAST_SHIELD: SpawnEnemyEffect("WoodyResDR_Spell", &self->CActor::pos); break;
        }
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    }
    case kPhaseRun:
        switch (self->event) {
        case ENEMY_CAST_REVIVE: CEnemy__SetState(self->partner, ENEMY_STATE_RESPAWN); break;
        case ENEMY_CAST_SHIELD: CEnemy__GiveShield(self->partner); break;
        }
        CEnemy__SetPhase(self, kPhaseEnd);
        WaitForAnimation(self);
        break;
    case kPhaseEnd:
        if (self->kind == ENEMY_SHAMAN) CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// ENEMY_STATE_STUNNED and ENEMY_STATE_BOLA_STUNNED, stunned for four seconds. The plain bola binds the enemy,
// anything else makes it see stars.
extern "C" void CEnemy__StateStunned(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_SHAMAN: CEnemy__ShamanStunned(self); break;
    case ENEMY_GRUNT: CEnemy__GruntStunned(self); break;
    case ENEMY_IMP: CEnemy__ImpStunned(self); break;
    case ENEMY_STALKER: CEnemy__StalkerStunned(self); break;
    case ENEMY_SPIDER: CEnemy__SpiderStunned(self); break;
    case ENEMY_ANGLER: CEnemy__AnglerStunned(self); break;
    case ENEMY_SPIDER_ANG: CEnemy__SpiderAnglerStunned(self); break;
    }
}

// Shaman. It is not stopped and has no animation for waking up.
extern "C" void CEnemy__ShamanStunned(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        if (self->event == kWeaponBola) {
            CActor__StartAnimation(self, 0xD00, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 4.0f;
            CEnemy__SetPhase(self, kPhaseRun);
        } else {
            START_STUN_EFFECT(self);
            CActor__StartAnimation(self, 0xA00, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseRun);
        }
        break;
    case kPhaseRun:
        if (gTime.prevTime > self->busyUntil) {
            if (self->event != kWeaponBola && self->effects[1] != 0) ParticleEmitter__Kill(self->effects[1]);
            CEnemy__SetPhase(self, kPhaseEnd);
        }
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// Grunt.
extern "C" void CEnemy__GruntStunned(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover__MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        if (self->event == kWeaponBola) {
            CActor__StartAnimation(self, 0x1D00, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 4.0f;
            CEnemy__SetPhase(self, kPhaseRun);
        } else {
            START_STUN_EFFECT(self);
            CActor__StartAnimation(self, 0x1E00, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseRun);
        }
        break;
    case kPhaseRun: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            if (self->event == kWeaponBola) {
                CEnemy__SetPhase(self, kPhaseEnd);
            } else {
                if (self->effects[1] != 0) ParticleEmitter__Kill(self->effects[1]);
                CActor__StartAnimation(self, 0x1F00, 0, 0, 0);
                CEnemy__SetPhase(self, kPhaseEnd);
                self->busy = 1;
                self->busySince = clock->prevTime;
            }
        }
        break;
    }
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// Imp. It has no animation for waking up.
extern "C" void CEnemy__ImpStunned(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover__MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        if (self->event == kWeaponBola) {
            CActor__StartAnimation(self, 0x1100, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 4.0f;
            CEnemy__SetPhase(self, kPhaseRun);
        } else {
            START_STUN_EFFECT(self);
            CActor__StartAnimation(self, 0x1300, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseRun);
        }
        break;
    case kPhaseRun:
        if (gTime.prevTime > self->busyUntil) {
            if (self->event != kWeaponBola && self->effects[1] != 0) ParticleEmitter__Kill(self->effects[1]);
            CEnemy__SetPhase(self, kPhaseEnd);
        }
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// Stalker.
extern "C" void CEnemy__StalkerStunned(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover__MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        if (self->event == kWeaponBola) {
            CActor__StartAnimation(self, 0xE00, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 4.0f;
            CEnemy__SetPhase(self, kPhaseRun);
        } else {
            START_STUN_EFFECT(self);
            CActor__StartAnimation(self, 0xF00, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseRun);
        }
        break;
    case kPhaseRun: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            if (self->event == kWeaponBola) {
                CEnemy__SetPhase(self, kPhaseEnd);
            } else {
                if (self->effects[1] != 0) ParticleEmitter__Kill(self->effects[1]);
                CActor__StartAnimation(self, 0x1000, 0, 0, 0);
                CEnemy__SetPhase(self, kPhaseEnd);
                self->busy = 1;
                self->busySince = clock->prevTime;
            }
        }
        break;
    }
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// Spider. It is fully visible while it is stunned.
extern "C" void CEnemy__SpiderStunned(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover__MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        CEnemy__StartPhasing(self, ENEMY_OPAQUE);
        self->event = self->hit.kind;
        if (self->event == kWeaponBola) {
            CActor__StartAnimation(self, 0xF00, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 4.0f;
            CEnemy__SetPhase(self, kPhaseRun);
        } else {
            START_STUN_EFFECT(self);
            CActor__StartAnimation(self, 0x1000, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseRun);
        }
        break;
    case kPhaseRun: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            CEnemy__StartPhasing(self, ENEMY_HALF);
            if (self->event == kWeaponBola) {
                CEnemy__SetPhase(self, kPhaseEnd);
            } else {
                if (self->effects[1] != 0) ParticleEmitter__Kill(self->effects[1]);
                CActor__StartAnimation(self, 0x1100, 0, 0, 0);
                CEnemy__SetPhase(self, kPhaseEnd);
                self->busy = 1;
                self->busySince = clock->prevTime;
            }
        }
        break;
    }
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_ALERT);
        break;
    }
}

// Angler. The bola does not bind it.
extern "C" void CEnemy__AnglerStunned(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover__MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        START_STUN_EFFECT(self);
        CActor__StartAnimation(self, 0x1100, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            if (self->effects[1] != 0) ParticleEmitter__Kill(self->effects[1]);
            CActor__StartAnimation(self, 0x1200, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseEnd);
            self->busy = 1;
            self->busySince = clock->prevTime;
        }
        break;
    }
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// Spider angler. The bola does not bind it.
extern "C" void CEnemy__SpiderAnglerStunned(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover__MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        START_STUN_EFFECT(self);
        CActor__StartAnimation(self, 0xF00, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            if (self->effects[1] != 0) ParticleEmitter__Kill(self->effects[1]);
            CActor__StartAnimation(self, 0x1000, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseEnd);
            self->busy = 1;
            self->busySince = clock->prevTime;
        }
        break;
    }
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// ENEMY_STATE_GRAPPLED, hit by a grapnel bola: a grunt or an imp flies along its ballistic path until it lands or is near the target.
extern "C" void CEnemy__StateGrapnel(CEnemy* self)
{
    Vec3f v;
    Vec3f unused;                   // not used, only takes room in the stack frame
    int anim;                       // not set for the other kinds
    if (self->busy) return;
    // Both ways are the same.
    if (self->targetTurn < 1.5f) {
        switch (self->kind) {
        case ENEMY_GRUNT: anim = 0xB00; break;
        case ENEMY_IMP: anim = 0xD00; break;
        }
    } else {
        switch (self->kind) {
        case ENEMY_GRUNT: anim = 0xB00; break;
        case ENEMY_IMP: anim = 0xD00; break;
        }
    }
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->kind == ENEMY_GRUNT) Sfx__Play3D("Grunt_Grapnel", self, 1.0f, 1.0f, 0);
        else if (self->kind == ENEMY_IMP) Sfx__Play3D("Imp_Grapnel", self, 1.0f, 1.0f, 0);
        self->wantedYaw = self->targetYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        CActor__StartAnimation(self, anim, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        self->busyUntil = gTime.prevTime;
        self->event = 0;
        break;
    case kPhaseRun:
        // event: the flight has begun
        if (self->event == 0) {
            if (self->ballistic.active) self->event = 1;
            break;
        }
        if (self->targetDistSq < 5.0f) self->ballistic.active = 0;
        if (self->ballistic.active) break;
        ZeroVec(v);
        self->vel = v;
        self->onGround = 1;
        self->ts->scriptFlags |= kScriptOnGround;
        if (self->kind == ENEMY_GRUNT) CActor__StartAnimation(self, 0x1900, 0, 0, 0);
        if (self->kind == ENEMY_IMP) CActor__StartAnimation(self, 0xE00, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseEnd);
        WaitForAnimation(self);
        break;
    case kPhaseEnd:
        ZeroVec(v);
        self->vel = v;
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// Starts the swinging of an enemy that hangs in the air.
extern "C" void CEnemy__StartSwing(CEnemy* self, float pitch, float roll, float pitchRate, float rollRate)
{
    self->swingPitch = pitch;
    self->swingRoll = roll;
    self->swingPitchRate = pitchRate;
    self->swingRollRate = rollRate;
}

// One frame of the swinging: each angle turns back at its limit.
extern "C" void CEnemy__UpdateSwing(CEnemy* self, float maxPitch, float maxRoll)
{
    maxPitch = Abs(maxPitch);
    maxRoll = Abs(maxRoll);
    float pitch = gTime.dt * self->swingPitchRate + self->swingPitch;
    self->swingPitch = pitch;
    self->swingRoll = gTime.dt * self->swingRollRate + self->swingRoll;
    if (pitch > maxPitch || pitch < -maxPitch) self->swingPitchRate = -self->swingPitchRate;
    if (self->swingRoll > maxRoll || self->swingRoll < -maxRoll) self->swingRollRate = -self->swingRollRate;
    CSimple__RotateToXAngle(self, self->swingPitch, 0.0f, 0.0f);
    CSimple__RotateToZAngle(self, self->swingRoll, 0.0f, 0.0f);
}

// ENEMY_STATE_MERV, hit by a MERV bola: the enemy rises for two seconds, hangs for two more and dies in an explosion, from which
// an avatar as the attacker fires at up to three others.
extern "C" void CEnemy__StateMerv(CEnemy* self)
{
    Vec3f v;
    self->stateLocked = 1;
    ZeroVec(v);
    if (self->busy) return;
    CMover__MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        switch (self->kind) {
        case ENEMY_GRUNT: CActor__StartAnimation(self, 0x1E00, 0, 0, 0); break;
        case ENEMY_SHAMAN: CActor__StartAnimation(self, 0xA00, 0, 0, 0); break;
        case ENEMY_STALKER: CActor__StartAnimation(self, 0xF00, 0, 0, 0); break;
        case ENEMY_IMP: CActor__StartAnimation(self, 0x1300, 0, 0, 0); break;
        }
        // Here partner is the attacker and event the id of the emitter.
        self->partner = (CEnemy*)self->hit.by;
        self->onGround = 0;
        self->ts->scriptFlags &= ~kScriptOnGround;
        SetY(v, 0.9f);
        self->gravity = 0.0f;
        self->vel = v;
        CEnemy__StartSwing(self, 0.05f, 0.15f, 0.4f, -0.4f);
        self->event = ParticleEmitter__Create("MERVTimer", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
        self->busyUntil = gTime.prevTime + 2.0f;
        CEnemy__SetPhase(self, kPhaseRise);
        break;
    case kPhaseRise: {
        CEnemy__UpdateSwing(self, 0.2f, 0.2f);
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            self->vel = v;
            self->busyUntil = clock->prevTime + 2.0f;
            CEnemy__SetPhase(self, kPhaseRun);
        }
        break;
    }
    case kPhaseRun:
        CEnemy__UpdateSwing(self, 0.2f, 0.2f);
        if (gTime.prevTime > self->busyUntil) {
            if (self->event) ParticleEmitter__Kill(self->event);
            SpawnEnemyEffect("MERVExp", &self->CActor::pos);
            if (IsType(self->partner, kClass_Avatar)) Merv__FireTripleShot((CAvatar*)self->partner, &self->CActor::pos, self);
            CEnemy__SetPhase(self, kPhaseEnd);
        }
        break;
    case kPhaseEnd:
        self->health = 0.0f;
        self->stateLocked = 0;
        CEnemy__SetState(self, ENEMY_STATE_DEAD);
        self->stateFlags |= ENEMY_BURST_NOW;
        break;
    }
}

// ENEMY_STATE_BOUND, hit by a juju bola: the enemy is bound for four seconds, with a puff at every third of the time that is left,
// and dies. stateValue is the time of the next puff, partner the generator of the swooshes around it.
extern "C" void CEnemy__StateBolaBound(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover__MoveForward(self, 0.0f);
    self->moveOn = 0;
    self->turnOn = 0;
    self->turnAbsolute = 0;
    switch (self->statePhase) {
    case kPhaseStart: {
        switch (self->kind) {
        case ENEMY_GRUNT: CActor__StartAnimation(self, 0x1D00, 0, 0, 0); break;
        case ENEMY_SHAMAN: CActor__StartAnimation(self, 0xD00, 0, 0, 0); break;
        case ENEMY_STALKER: CActor__StartAnimation(self, 0xE00, 0, 0, 0); break;
        case ENEMY_IMP: CActor__StartAnimation(self, 0x1100, 0, 0, 0); break;
        }
        self->bindSwoosh = SwooshGenerator__Create("BolaBind", &self->CActor::pos, 1);
        Clock* clock = &gTime;
        self->busyUntil = clock->prevTime + 4.0f;
        self->stateValue = (self->busyUntil - clock->prevTime) * 0.33333334f + clock->prevTime;
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    }
    case kPhaseRun: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->stateValue) {
            SpawnEnemyEffect("BindTimer", &self->CActor::pos);
            self->stateValue = (self->busyUntil - clock->prevTime) * 0.33333334f + clock->prevTime;
        }
        if (clock->prevTime > self->busyUntil) {
            if (self->bindSwoosh != 0) SwooshGenerator__Remove(self->bindSwoosh);
            SpawnEnemyEffect("BindExp", &self->CActor::pos);
            CEnemy__SetPhase(self, kPhaseEnd);
        }
        break;
    }
    case kPhaseEnd:
        self->health = 0.0f;
        CEnemy__SetState(self, ENEMY_STATE_DEAD);
        if (self->kind == ENEMY_GRUNT) self->stateFlags &= ENEMY_BURST_NOW;
        break;
    }
}
