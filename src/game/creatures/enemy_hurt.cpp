// State 4 of CEnemy, the reaction to a hit: one function for each kind of enemy, in steps counted by statePhase.
#define OWNS_800C1FAC
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/offset.h"
#include "game/script.h"

// CEnemy::state, the values used here (descriptive names).
enum {
    kEnemyStateIdle = 1,
    kEnemyStateAlert = 2,
    kEnemyStateHurt = 4,
    kEnemyStateDying = 5,
    kEnemyStateSpecialA = 0x10      // of an angler: it has swallowed the avatar
};

// CEnemy::statePhase in this state. Nothing goes on while busy is set, except for the puffer and the warrior.
enum {
    kStepHit = 0,
    kStepFlinch = 1,
    kStepLand = 3,                  // puffer only
    kStepRecover = 5,
    kStepHitAgain = 10              // spider angler only: kStepHit without the turn
};

// EnemyHit::strength, from CAvatar::hitFlags. Hits by others than avatars have kStrengthNormal, acorns kStrengthNone.
enum {
    kStrengthNone = 0,
    kStrengthNormal = 1,
    kStrengthBig = 2,
    kStrengthDeadly = 4
};

// EnemyHit::kind, a WeaponDef::type. These two do not push most enemies.
enum {
    kHitAcorn = 6,
    kHitEgg = 0x36                  // also set for EVENT_BLAST, which has pushed the enemy already
};

// CEnemy::targetAnim, the animation that the target plays. The names follow the way in which the pieces fly.
enum {
    kTargetSwingRight = 0x3E01,
    kTargetSwingLeft = 0x3E02,
    kTargetSwingUp = 0x3E04
};

// CEnemy::event of a puffer in this state.
enum {
    kPufferKnockedUp = 0,
    kPufferKnockedDown = 1
};

// The position of the attacker and the point of the hit: EnemyHit has these two names the wrong way round.
#define HIT_FROM(enemy) (enemy)->hit.from
#define HIT_POINT(enemy) (enemy)->hit.point

extern "C" {
void TurnToward(CEnemy* self, const Vec3f& point) asm("CEnemy__TurnToward");

void CEnemy__HurtSpider(CEnemy* self);
void CEnemy__HurtOctopus(CEnemy* self);
void CEnemy__HurtPuffer(CEnemy* self);
void CEnemy__HurtSpawner(CEnemy* self);
void CEnemy__HurtAngler(CEnemy* self);
void CEnemy__HurtWarrior(CEnemy* self);
void CEnemy__HurtSpiderAngler(CEnemy* self);
void CEnemy__HurtStalker(CEnemy* self);
void CEnemy__HurtImp(CEnemy* self);
void CEnemy__HurtShaman(CEnemy* self);
void CEnemy__HurtGrunt(CEnemy* self);
}

static inline void ThrowPieces(CEnemy* self, int count) { CEnemy__ThrowMiniPickups(self, count, &HIT_POINT(self), &self->hit.normal); }

// The damage of a hit, for the enemies that react to every hit alike.
static inline void TakeHit(CEnemy* self) {
    if (self->hit.byAvatar && self->hit.strength == kStrengthDeadly) {
        self->health = 0.0f;
        ThrowPieces(self, 3);
    } else if (self->hit.byAvatar && self->hit.breaksShield && self->hit.strength == kStrengthNormal) {
        self->health -= 1.0f;
        ThrowPieces(self, 2);
    } else if (self->hit.byAvatar && self->hit.strength == kStrengthBig) {
        self->health -= 1.0f;
        ThrowPieces(self, 2);
    } else if (self->hit.byAvatar && self->hit.pushes) {
        self->health -= 0.34f;
        ThrowPieces(self, 1);
    } else {
        self->health -= 0.34f;
        ThrowPieces(self, 1);
    }
}

static inline void SetVel(CEnemy* self, const Vec3f& vel) { self->vel = vel; }

static inline void SetBusy(CEnemy* self) {
    self->busy = 1;
    self->busySince = gTime.prevTime;
}

static inline void StopLoops(CEnemy* self) {
    SfxLoop__Stop(&self->loopSounds[0]);
    SfxLoop__Stop(&self->loopSounds[1]);
    if (self->effects[0]) {
        ParticleEmitter__Kill((void*)self->effects[0]);
        self->effects[0] = 0;
    }
}

extern "C" {
// Update of a hurt enemy. All but the spawner and the octopus stop first. A happy enemy dies of any hit.
void CEnemy__UpdateHurt(CEnemy* self) {
    if (self->statePhase == kStepHit) {
        switch (self->kind) {
        case ENEMY_SPAWNER:
        case ENEMY_OCTOPUS:
            break;
        default:
            CMover__MoveForward(self, 0.0f);
            self->vel = Vec3f(0.0f, 0.0f, 0.0f);
            break;
        }
    }
    self->envActive = 1;
    self->envActiveLocked = 1;
    CSimple__UpdateCollisionMask(self);
    switch (self->kind) {
    case ENEMY_GRUNT: CEnemy__HurtGrunt(self); break;
    case ENEMY_SHAMAN: CEnemy__HurtShaman(self); break;
    case ENEMY_WARRIOR: CEnemy__HurtWarrior(self); break;
    case ENEMY_IMP: CEnemy__HurtImp(self); break;
    case ENEMY_STALKER: CEnemy__HurtStalker(self); break;
    case ENEMY_ANGLER: CEnemy__HurtAngler(self); break;
    case ENEMY_SPIDER_ANG: CEnemy__HurtSpiderAngler(self); break;
    case ENEMY_PUFFER: CEnemy__HurtPuffer(self); break;
    case ENEMY_SPIDER: CEnemy__HurtSpider(self); break;
    case ENEMY_HAPPY: CEnemy__SetState(self, kEnemyStateDying); break;
    case ENEMY_OCTOPUS: CEnemy__HurtOctopus(self); break;
    case ENEMY_SPAWNER: CEnemy__HurtSpawner(self); break;
    }
}

// Spider: pushed back along the ground. An acorn or a weak hit goes through kStepFlinch instead: an animation that depends
// on the swing, and a smaller push for the weak hit.
void CEnemy__HurtSpider(CEnemy* self) {
    Vec3f push;
    if (self->busy) return;
    switch (self->statePhase) {
    case kStepHit:
        { Vec3f from(HIT_FROM(self)); TurnToward(self, from); }
        if (self->hit.strength == kStrengthNone) {
            CEnemy__SetPhase(self, kStepFlinch);
            break;
        }
        if (self->hit.byAvatar && self->hit.strength == kStrengthDeadly) {
            CActor__StartAnimation(self, 0x500, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 0.0f);
            self->health = 0.0f;
            ThrowPieces(self, 3);
        } else if (self->hit.byAvatar && self->hit.breaksShield && self->hit.strength == kStrengthNormal) {
            CActor__StartAnimation(self, 0x800, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 0.0f);
            self->health -= 1.0f;
            ThrowPieces(self, 2);
        } else if (self->hit.byAvatar && self->hit.strength == kStrengthBig) {
            CActor__StartAnimation(self, 0x800, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 0.0f);
            self->health -= 1.0f;
            ThrowPieces(self, 2);
        } else if (self->hit.byAvatar && self->hit.pushes) {
            CActor__StartAnimation(self, 0x900, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 4.0f;
            SetY(push, 0.0f);
            self->health -= 0.34f;
            ThrowPieces(self, 1);
        } else {
            self->health -= 0.34f;
            CEnemy__SetPhase(self, kStepFlinch);
            ThrowPieces(self, 1);
            break;
        }
        if (self->health <= 0.0f) {
            CEnemy__SetState(self, kEnemyStateDying);
            break;
        }
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        if (self->hit.strength && self->hit.kind != kHitAcorn && self->hit.kind != kHitEgg) self->vel = push;
        CEnemy__SetPhase(self, kStepRecover);
        SetBusy(self);
        break;
    case kStepFlinch:
        if (!(self->health > 0.0f)) {
            CEnemy__SetState(self, kEnemyStateDying);
            break;
        }
        if (self->hit.byAvatar) {
            switch (self->targetAnim) {
            case kTargetSwingRight:
                CActor__StartAnimation(self, 0x700, 1, 0, 0);
                break;
            case kTargetSwingLeft:
                CActor__StartAnimation(self, 0x600, 1, 0, 0);
                break;
            case kTargetSwingUp:
                CActor__StartAnimation(self, 0x900, 1, 0, 0);
                break;
            default:
                CActor__StartAnimation(self, 0xE00, 1, 0, 0);
                break;
            }
        } else {
            CActor__StartAnimation(self, 0xE00, 1, 0, 0);
        }
        { Vec3f from(HIT_FROM(self)); TurnToward(self, from); }
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        push = self->Pos() - self->aim;
        NormFast(push);
        push = push * 2.5f;
        SetY(push, 0.0f);
        if (self->hit.strength && self->hit.kind != kHitAcorn && self->hit.kind != kHitEgg) self->vel = push;
        CEnemy__SetPhase(self, kStepRecover);
        break;
    case kStepRecover:
        self->envActiveLocked = 0;
        CEnemy__SetState(self, kEnemyStateAlert);
        break;
    }
}

// Octopus: is not pushed and throws one piece more. The weakest hit costs as much as a strong one.
void CEnemy__HurtOctopus(CEnemy* self) {
    if (self->busy) return;
    switch (self->statePhase) {
    case kStepHit:
        TurnToward(self, Vec3f(HIT_FROM(self)));
        CActor__StartAnimation(self, 0xF00, 1, 0, 0);
        ThrowPieces(self, 1);
        StopLoops(self);
        self->gravity = -9.0f;
        if (self->hit.strength) {
            if (self->hit.byAvatar && self->hit.strength == kStrengthDeadly) {
                self->health = 0.0f;
                ThrowPieces(self, 3);
            } else if (self->hit.byAvatar && self->hit.breaksShield && self->hit.strength == kStrengthNormal) {
                self->health -= 1.0f;
                ThrowPieces(self, 2);
            } else if (self->hit.byAvatar && self->hit.strength == kStrengthBig) {
                self->health -= 1.0f;
                ThrowPieces(self, 2);
            } else if (self->hit.byAvatar && self->hit.pushes) {
                self->health -= 0.34f;
                ThrowPieces(self, 1);
            } else {
                self->health -= 1.0f;
                ThrowPieces(self, 1);
            }
        }
        if (!(self->health > 0.0f)) {
            CEnemy__SetState(self, kEnemyStateDying);
        } else {
            CEnemy__SetPhase(self, kStepFlinch);
            SetBusy(self);
        }
        break;
    case kStepFlinch:
        CEnemy__SetPhase(self, kStepRecover);
        break;
    case kStepRecover:
        self->keepMoving = 0;
        self->envActiveLocked = 0;
        CEnemy__SetState(self, kEnemyStateIdle);
        break;
    }
}

// Puffer: flies off, down if it is at least 0.2 above its target, else up. In the air it slows down, by 8 per second
// along the ground, and its vertical speed changes by 2 per second or by -1.
void CEnemy__HurtPuffer(CEnemy* self) {
    Vec3f push(0.0f, 0.0f, 0.0f);
    self->moveOn = 0;
    if (self->busy) {
        if (self->statePhase != kStepLand) return;
        push = self->vel;
        SetY(push, 0.0f);
        float slowdown = gTime.dt * 8.0f;
        push.Normalize();
        push = self->vel - push * slowdown;
        if (self->event == kPufferKnockedUp) SetY(push, Y(self->vel) - gTime.dt);
        else if (self->event == kPufferKnockedDown) SetY(push, Y(self->vel) - gTime.dt * -2.0f);
        self->vel = push;
        return;
    }
    switch (self->statePhase) {
    case kStepHit:
        TurnToward(self, Vec3f(HIT_FROM(self)));
        if (self->effects[0]) ParticleEmitter__Kill((void*)self->effects[0]);
        if (self->trails[0]) Attacher__FreeById(self->trails[0]);
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.25f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        CActor__StartAnimation(self, 0x300, 1, 0, 0);
        if (self->hit.strength) TakeHit(self);
        if (!(self->health > 0.0f)) {
            self->vel = push;
            CEnemy__SetState(self, kEnemyStateDying);
        } else {
            push = self->Pos() - self->target->Pos();
            if (!(Y(push) >= 0.2f)) self->event = kPufferKnockedUp;
            else self->event = kPufferKnockedDown;
            SetY(push, 0.0f);
            push.Normalize();
            push *= 8.0f;
            if (self->event == kPufferKnockedUp) SetY(push, 2.0f);
            else if (self->event == kPufferKnockedDown) SetY(push, -3.0f);
            self->vel = push;
            CEnemy__SetPhase(self, kStepLand);
            SetBusy(self);
        }
        break;
    case kStepLand:
        self->envActiveLocked = 0;
        self->vel = push;
        CMover__MoveForward(self, 0.0f);
        self->busyUntil = gTime.time + 1.0f;
        CEnemy__SetPhase(self, kStepRecover);
        break;
    case kStepRecover:
        // The test is the wrong way round: it does not wait for the second that kStepLand sets.
        if (!(self->busyUntil <= gTime.time)) CEnemy__SetState(self, kEnemyStateIdle);
        break;
    }
}

// Spawner: is not pushed and does not turn.
void CEnemy__HurtSpawner(CEnemy* self) {
    if (self->busy) return;
    switch (self->statePhase) {
    case kStepHit:
        CActor__StartAnimation(self, 0xD00, 1, 0, 0);
        StopLoops(self);
        self->gravity = -9.0f;
        if (self->hit.strength) TakeHit(self);
        if (!(self->health > 0.0f)) {
            CEnemy__SetState(self, kEnemyStateDying);
        } else {
            CEnemy__SetPhase(self, kStepFlinch);
            SetBusy(self);
        }
        break;
    case kStepFlinch:
        CEnemy__SetPhase(self, kStepRecover);
        break;
    case kStepRecover:
        self->keepMoving = 0;
        self->envActiveLocked = 0;
        CEnemy__SetState(self, kEnemyStateIdle);
        break;
    }
}

// Angler. When its target is hidden, because it is swallowed, it goes back to the state for that.
void CEnemy__HurtAngler(CEnemy* self) {
    Vec3f push;
    if (self->busy) return;
    switch (self->statePhase) {
    case kStepHit:
        { Vec3f from(HIT_FROM(self)); TurnToward(self, from); }
        switch (self->targetAnim) {
        case kTargetSwingRight:
            CActor__StartAnimation(self, 0x200, 1, 0, 0);
            break;
        case kTargetSwingLeft:
            CActor__StartAnimation(self, 0x300, 1, 0, 0);
            break;
        case kTargetSwingUp:
            CActor__StartAnimation(self, 0x300, 1, 0, 0);
            break;
        }
        if (self->target->ts->flags & kInstanceHidden) {
            CEnemy__SetState(self, kEnemyStateSpecialA);
            CEnemy__SetPhase(self, kStepFlinch);
            break;
        }
        if (self->hit.strength == kStrengthNone) {
            CEnemy__SetPhase(self, kStepFlinch);
            break;
        }
        TakeHit(self);
        if (!(self->health > 0.0f)) {
            CEnemy__SetState(self, kEnemyStateDying);
            break;
        }
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        push = self->Pos() - HIT_FROM(self);
        NormFast(push);
        push = push * 2.5f;
        if (self->hit.kind != kHitAcorn && self->hit.kind != kHitEgg) self->vel = push;
        CEnemy__SetPhase(self, kStepFlinch);
        SetBusy(self);
        break;
    case kStepFlinch:
        CEnemy__SetPhase(self, kStepRecover);
        break;
    case kStepRecover:
        self->envActiveLocked = 0;
        CEnemy__SetState(self, kEnemyStateIdle);
        break;
    }
}

// Warrior. A hit while it still flinches from the last one throws it into the air. Then something explodes behind it,
// which hurts the target if that is near, and the last of the enemies that it carries is thrown off.
void CEnemy__HurtWarrior(CEnemy* self) {
    Vec3f unused;                   // only takes room in the stack frame
    Vec3f v;
    if (self->busy) {
        self->turnAbsolute = 1;
        self->wantedYaw = self->targetYaw;
        self->turnTime = 0.1f;
        return;
    }
    switch (self->statePhase) {
    case kStepHit:
        Sfx__Play3DAtPos("warrior_hit_voice", &self->CActor::pos, 0);
        v = HIT_FROM(self);
        CEnemy__TurnToward(self, &v);
        if (self->prevState != kEnemyStateHurt) {
            CActor__StartAnimation(self, 0x1100, 1, 0, 0);
        } else {
            self->gravity = -15.0f;
            ZeroVec(v);
            SetY(v, 3.0f);
            SetVel(self, v);
            AddY(self->CActor::pos, 0.15f);
            CActor__StartAnimation(self, 0x1400, 1, 0, 0);
        }
        if (self->hit.strength == kStrengthNone) {
            CEnemy__SetPhase(self, kStepFlinch);
            break;
        }
        if (self->hit.byAvatar && self->hit.strength == kStrengthDeadly) {
            Sfx__Play3DAtPos("warrior_hit_juju", &self->CActor::pos, 0);
            self->health = 0.0f;
            ThrowPieces(self, 5);
        } else if (self->hit.byAvatar && self->hit.breaksShield && self->hit.strength == kStrengthNormal) {
            Sfx__Play3DAtPos("warrior_hit_juju", &self->CActor::pos, 0);
            self->health -= 1.0f;
            ThrowPieces(self, 4);
        } else if (self->hit.byAvatar && self->hit.strength == kStrengthBig) {
            Sfx__Play3DAtPos("warrior_hit_big", &self->CActor::pos, 0);
            self->health -= 1.0f;
            ThrowPieces(self, 4);
        } else if (self->hit.byAvatar && self->hit.pushes) {
            Sfx__Play3DAtPos("warrior_hit_big", &self->CActor::pos, 0);
            self->health -= 0.34f;
            ThrowPieces(self, 3);
        } else {
            Sfx__Play3DAtPos("warrior_hit_big", &self->CActor::pos, 0);
            self->health -= 0.34f;
            ThrowPieces(self, 3);
        }
        if (!(self->health > 0.0f)) {
            CEnemy__SetState(self, kEnemyStateDying);
        } else {
            CEnemy__SetPhase(self, kStepFlinch);
            SetBusy(self);
        }
        break;
    case kStepFlinch:
        if (self->prevState == kEnemyStateHurt) {
            ZeroVec(v);
            SetZ(v, -0.5f);
            v = v * self->Rot();
            v = v + self->Pos();
            self->gravity = -9.8f;
            CEnemy__GroundBlow(self, &v, 4.5f, 2.5f);
            if (self->gunkHits > 0) CEnemy__ThrowHelper(self);
        }
        CEnemy__SetPhase(self, kStepRecover);
        SetBusy(self);
        break;
    case kStepRecover:
        self->envActiveLocked = 0;
        CEnemy__SetState(self, kEnemyStateAlert);
        break;
    }
}

// Spider angler: pushed straight away from the attacker.
void CEnemy__HurtSpiderAngler(CEnemy* self) {
    Vec3f push;
    if (self->busy) return;
    switch (self->statePhase) {
    case kStepHit:
        { Vec3f from(HIT_FROM(self)); TurnToward(self, from); }
        // fall through
    case kStepHitAgain:
        switch (self->targetAnim) {
        case kTargetSwingRight:
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            break;
        case kTargetSwingLeft:
        case kTargetSwingUp:
            CActor__StartAnimation(self, 0x500, 1, 0, 0);
            break;
        default:
            CActor__StartAnimation(self, 0xD00, 1, 0, 0);
            break;
        }
        if (self->hit.strength == kStrengthNone) {
            CEnemy__SetPhase(self, kStepFlinch);
            break;
        }
        TakeHit(self);
        if (!(self->health > 0.0f)) {
            CEnemy__SetState(self, kEnemyStateDying);
            break;
        }
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        push = self->Pos() - HIT_FROM(self);
        NormFast(push);
        push = push * 2.5f;
        if (self->hit.kind != kHitAcorn && self->hit.kind != kHitEgg) self->vel = push;
        CEnemy__SetPhase(self, kStepFlinch);
        SetBusy(self);
        break;
    case kStepFlinch:
        CEnemy__SetPhase(self, kStepRecover);
        break;
    case kStepRecover:
        self->envActiveLocked = 0;
        CEnemy__SetState(self, kEnemyStateIdle);
        break;
    }
}

// Stalker: as the spider, but it attacks at once (state 3) unless an egg or a blast hit it.
void CEnemy__HurtStalker(CEnemy* self) {
    Vec3f push;
    if (self->busy) return;
    switch (self->statePhase) {
    case kStepHit:
        { Vec3f from(HIT_FROM(self)); TurnToward(self, from); }
        if (self->hit.strength == kStrengthNone) {
            CEnemy__SetPhase(self, kStepFlinch);
            break;
        }
        if (self->hit.byAvatar && self->hit.strength == kStrengthDeadly) {
            CActor__StartAnimation(self, 0x400, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 0.0f);
            self->health = 0.0f;
            ThrowPieces(self, 3);
        } else if (self->hit.byAvatar && self->hit.breaksShield && self->hit.strength == kStrengthNormal) {
            CActor__StartAnimation(self, 0x1100, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 0.0f);
            self->health -= 1.0f;
            ThrowPieces(self, 2);
        } else if (self->hit.byAvatar && self->hit.strength == kStrengthBig) {
            CActor__StartAnimation(self, 0x1100, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 0.0f);
            self->health -= 1.0f;
            ThrowPieces(self, 2);
        } else if (self->hit.byAvatar && self->hit.pushes) {
            CActor__StartAnimation(self, 0x200, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 4.0f;
            SetY(push, 0.0f);
            self->health -= 0.34f;
            ThrowPieces(self, 1);
        } else {
            self->health -= 0.34f;
            ThrowPieces(self, 1);
            CEnemy__SetPhase(self, kStepFlinch);
            break;
        }
        if (self->health <= 0.0f) {
            CEnemy__SetState(self, kEnemyStateDying);
            break;
        }
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        if (self->hit.strength && self->hit.kind != kHitAcorn && self->hit.kind != kHitEgg) self->vel = push;
        CEnemy__SetPhase(self, kStepRecover);
        SetBusy(self);
        break;
    case kStepFlinch:
        if (!(self->health > 0.0f)) {
            CEnemy__SetState(self, kEnemyStateDying);
            break;
        }
        if (self->hit.byAvatar) {
            switch (self->targetAnim) {
            case kTargetSwingRight:
                CActor__StartAnimation(self, 0x300, 1, 0, 0);
                break;
            case kTargetSwingLeft:
                CActor__StartAnimation(self, 0x200, 1, 0, 0);
                break;
            case kTargetSwingUp:
                CActor__StartAnimation(self, 0x200, 1, 0, 0);
                break;
            default:
                CActor__StartAnimation(self, 0x300, 1, 0, 0);
                break;
            }
        } else {
            CActor__StartAnimation(self, 0x300, 1, 0, 0);
        }
        { Vec3f from(HIT_FROM(self)); TurnToward(self, from); }
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        push = self->Pos() - self->aim;
        NormFast(push);
        push = push * 2.5f;
        SetY(push, 0.0f);
        if (self->hit.strength && self->hit.kind != kHitAcorn && self->hit.kind != kHitEgg) self->vel = push;
        CEnemy__SetPhase(self, kStepRecover);
        SetBusy(self);
        break;
    case kStepRecover:
        self->envActiveLocked = 0;
        if (self->hit.kind == kHitEgg) {
            CEnemy__SetState(self, kEnemyStateIdle);
        } else {
            CEnemy__SetState(self, 3);
        }
        break;
    }
}

// Imp: thrown back and into the air.
void CEnemy__HurtImp(CEnemy* self) {
    Vec3f push;
    if (self->busy) return;
    switch (self->statePhase) {
    case kStepHit:
        self->moveOn = 0;
        CMover__MoveForward(self, 0.0f);
        { Vec3f from(HIT_FROM(self)); TurnToward(self, from); }
        if (self->hit.strength == kStrengthNone) {
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
        } else if (self->hit.byAvatar && self->hit.strength == kStrengthDeadly) {
            CActor__StartAnimation(self, 0xF00, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 5.0f);
            self->health = 0.0f;
            ThrowPieces(self, 3);
        } else if (self->hit.byAvatar && self->hit.breaksShield && self->hit.strength == kStrengthNormal) {
            CActor__StartAnimation(self, 0xF00, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 5.0f);
            self->health -= 1.0f;
            ThrowPieces(self, 2);
        } else if (self->hit.byAvatar && self->hit.strength == kStrengthBig) {
            CActor__StartAnimation(self, 0xF00, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 5.0f);
            self->health -= 1.0f;
            ThrowPieces(self, 2);
        } else if (self->hit.byAvatar && self->hit.pushes) {
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 4.0f;
            SetY(push, 1.0f);
            self->health -= 0.34f;
            ThrowPieces(self, 1);
        } else {
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            self->health -= 0.34f;
            ThrowPieces(self, 1);
        }
        if (!(self->health > 0.0f)) {
            CEnemy__SetState(self, kEnemyStateDying);
            break;
        }
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        if (self->hit.strength && self->hit.kind != kHitEgg) self->vel = push;
        CEnemy__SetPhase(self, kStepFlinch);
        SetBusy(self);
        break;
    case kStepFlinch:
        CEnemy__SetPhase(self, kStepRecover);
        break;
    case kStepRecover:
        self->envActiveLocked = 0;
        CEnemy__SetState(self, kEnemyStateIdle);
        break;
    }
}

// Shaman. An acorn from a squirrel with script flag 0x2000 kills it at once.
void CEnemy__HurtShaman(CEnemy* self) {
    Vec3f push;
    if (self->busy) return;
    switch (self->statePhase) {
    case kStepHit:
        if (self->hit.kind == kHitAcorn && self->hit.by && IsType(self->hit.by, kClass_Fighter) &&
            ((CFighter*)self->hit.by)->actorType == ACTOR_SQUIRREL && (self->hit.by->ts->scriptFlags & 0x2000)) {
            Sfx__Play3DAtPos("bamboo_gate_smash", &self->CActor::pos, 0);
            ParticleEffect__Spawn("BarrelExp", self->box.pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            CEnemy__SetState(self, kEnemyStateDying);
            break;
        }
        if (self->hit.strength == kStrengthNone) {
            CEnemy__SetPhase(self, kStepFlinch);
            break;
        }
        TakeHit(self);
        if (!(self->health > 0.0f)) {
            CEnemy__SetState(self, kEnemyStateDying);
        } else {
            { Vec3f from(HIT_FROM(self)); TurnToward(self, from); }
            CActor__StartAnimation(self, 0x700, 1, 0, 0);
            CEnemy__SetPhase(self, kStepFlinch);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 2.5f;
            if (self->hit.kind != kHitAcorn && self->hit.kind != kHitEgg) self->vel = push;
            SetBusy(self);
        }
        break;
    case kStepFlinch:
        CEnemy__SetPhase(self, kStepRecover);
        break;
    case kStepRecover:
        if (self->isStationary) CEnemy__SetState(self, kEnemyStateIdle);
        else CEnemy__SetState(self, 9);
        self->envActiveLocked = 0;
        break;
    }
}

// Grunt: thrown back and into the air.
void CEnemy__HurtGrunt(CEnemy* self) {
    Vec3f push;
    if (self->busy) return;
    switch (self->statePhase) {
    case kStepHit:
        self->moveOn = 0;
        CMover__MoveForward(self, 0.0f);
        { Vec3f from(HIT_FROM(self)); TurnToward(self, from); }
        if (self->hit.strength == kStrengthNone) {
            Sfx__Play3DAtPos("woody_hit", &self->CActor::pos, 0);
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
        } else if (self->hit.byAvatar && self->hit.strength == kStrengthDeadly) {
            Sfx__Play3DAtPos("woody_hit_juju", &self->CActor::pos, 0);
            CActor__StartAnimation(self, 0x1A00, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 5.0f);
            self->health = 0.0f;
            ThrowPieces(self, 3);
        } else if (self->hit.byAvatar && self->hit.breaksShield && self->hit.strength == kStrengthNormal) {
            Sfx__Play3DAtPos("woody_hit_juju", &self->CActor::pos, 0);
            CActor__StartAnimation(self, 0x1A00, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 5.0f);
            self->health -= 1.0f;
            ThrowPieces(self, 2);
        } else if (self->hit.byAvatar && self->hit.strength == kStrengthBig) {
            Sfx__Play3DAtPos("woody_hit_big", &self->CActor::pos, 0);
            CActor__StartAnimation(self, 0x1A00, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 5.0f;
            SetY(push, 5.0f);
            self->health -= 1.0f;
            ThrowPieces(self, 2);
            if (!(self->health > 0.0f)) {
                CEnemy__SetState(self, kEnemyStateDying);
                self->stateFlags |= 2;
                break;
            }
        } else if (self->hit.byAvatar && self->hit.pushes) {
            Sfx__Play3DAtPos("woody_hit", &self->CActor::pos, 0);
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 4.0f;
            SetY(push, 1.0f);
            self->health -= 0.34f;
            ThrowPieces(self, 1);
        } else {
            Sfx__Play3DAtPos("woody_hit", &self->CActor::pos, 0);
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            push = self->Pos() - HIT_FROM(self);
            NormFast(push);
            push = push * 2.0f;
            self->health -= 0.34f;
            ThrowPieces(self, 1);
        }
        if (!(self->health > 0.0f)) {
            CEnemy__SetState(self, kEnemyStateDying);
            break;
        }
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        if (self->hit.strength && self->hit.kind != kHitEgg) self->vel = push;
        CEnemy__SetPhase(self, kStepFlinch);
        SetBusy(self);
        break;
    case kStepFlinch:
        CEnemy__SetPhase(self, kStepRecover);
        break;
    case kStepRecover:
        self->envActiveLocked = 0;
        CEnemy__SetState(self, kEnemyStateIdle);
        break;
    }
}
}
