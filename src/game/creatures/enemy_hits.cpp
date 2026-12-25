// How an enemy changes its state, turns transparent, and reacts to hits by weapons, avatars, other enemies and blasts.
#define OWNS_800B65C8
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/offset.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"

// CEnemy::state, the values used here (descriptive names).
enum {
    kEnemyStateStart = 0,
    kEnemyStateIdle = 1,
    kEnemyStateAlert = 2,
    kEnemyStateHurt = 4,
    kEnemyStateDying = 5,
    kEnemyStateRespawn = 6,
    kEnemyStateStunned = 0xD,
    kEnemyStateGrappled = 0xE,          // pulled along by a grapnel bola
    kEnemyStateSpecialA = 0x10,         // these two depend on the kind; a grunt that works with a warrior
    kEnemyStateSpecialB = 0x11,
    kEnemyStateHoldBridge = 0x12,
    kEnemyStateJumpToPoint = 0x13,
    kEnemyStateFrozen = 0x16,
    kEnemyStateAttackActor = 0x17,
    kEnemyStateMerv = 0x18,             // lifted by a MERV bola until it explodes
    kEnemyStateBound = 0x19,            // tied up by a bola
    kEnemyStateOnFire = 0x1A,
    kEnemyStateCatapultDriver = 0x1C,
    kEnemyStateBolaStunned = 0x1E
};

// EnemyHit::kind, a WeaponDef::type (descriptive names, after the effects of the weapons).
enum {
    kHitAcorn = 6,                      // thrown by a squirrel, hurts no enemy
    kHitShamanFire = 0x1A,
    kHitBola = 0x24,
    kHitBindBola = 0x26,
    kHitGrapnelBola = 0x27,
    kHitMervBola = 0x28,
    kHitThwarkThrow = 0x29,
    kHitThwarkShot = 0x2A,
    kHitThwarkCharged = 0x2B,
    kHitThwarkThrow2 = 0x2C,
    kHitEgg = 0x36,
    kHitPiranha = 0x55,
    kHitSkull = 0x62
};

// CEnemy::phasingState.
enum {
    kPhasingOpaque = 0,
    kPhasingToHalf = 1,
    kPhasingHalf = 2,
    kPhasingToInvisible = 3,
    kPhasingInvisible = 4,
    kPhasingToOpaque = 5
};

// The point of the hit and the position of the attacker: EnemyHit has these two names the wrong way round.
#define HIT_FROM(enemy) (enemy)->hit.from
#define HIT_POINT(enemy) (enemy)->hit.point

extern "C" {
extern F32 lbl_80406F70;                // pi / 2

void ShakeCamera(float, float, float, float near, float far, CCameraMgr* camera, Vec3f pos) asm("CCameraMgr__ShakeFrom");

void CEnemy__SetState(CEnemy* self, int state);
void CEnemy__SetPhase(CEnemy* self, int phase);
void CEnemy__StartPhasing(CEnemy* self, int phasing);
int CEnemy__IsShieldBreakAnim(CEnemy* self, int anim);
int CEnemy__HitByGrapnelBola(CEnemy* self);
int CEnemy__HitByMervBola(CEnemy* self);
int CEnemy__HitByStun(CEnemy* self);
int CEnemy__HitByBola(CEnemy* self);
int CEnemy__HitByBindBola(CEnemy* self);
int CEnemy__HitBySkull(CEnemy* self);
int CEnemy__ReactInSpecialState(CEnemy* self);
int CEnemy__BreakPhasingOrShield(CEnemy* self);
int CEnemy__LoseShieldToAnim(CEnemy* self, int anim);
}

static inline int CurrentAnim(const CActor* actor) { return actor->ts->threads[TS_THREAD_ANIM]->label; }
// Two tests of a value side by side would be merged into one range test.
static inline int HasState(const CEnemy* enemy, int state) { return enemy->state == state; }
static inline int HasKind(const CEnemy* enemy, int kind) { return enemy->kind == kind; }
static inline int HasShield(CEnemy* enemy) { return CEnemy__HasShield((char*)enemy); }
static inline void TakeDamage(CEnemy* enemy, float damage) { enemy->health -= damage; }
static inline void DropShield(CEnemy* enemy) { CEnemy__DropShield((char*)enemy); }
static inline void KillEffect(U32& id)
{
    if (id != 0) {
        ParticleEmitter__Kill((void*)id);
        id = 0;
    }
}

extern "C" {
// Does nothing while stateLocked is set. A puffer that holds the avatar only dies or changes to kEnemyStateSpecialA.
void CEnemy__SetState(CEnemy* self, int state)
{
    if (self->stateLocked) return;
    if (self->kind == ENEMY_PUFFER && self->holding && state != kEnemyStateDying && state != kEnemyStateSpecialA) return;
    self->prevState = self->state;
    if (state == self->prevState) return;
    if (state == kEnemyStateStart) {
        self->prevState = -1;
        self->unk_930 = -1;
    }
    self->busy = 0;
    self->stateFlags = 0;
    CEnemy__SetPhase(self, 0);
    self->state = state;
    self->stateTime = gTime.prevTime;
    if (self->group) self->groupCount = EnemyGroup__CountInState((char*)(void*)self->group, state, -1);
    else self->groupCount = 0;
    switch (self->state) {
    case kEnemyStateJumpToPoint:
        self->stateLocked = 1;
        break;
    case kEnemyStateDying:
        self->health = 0.0f;
        break;
    }
}

// Script command. partner is only used by "AttackActor", point only by "jumptopoint". Unknown names and points are ignored.
void Enemy_SetStateByName(CEnemy* self, const char* name, CEnemy* partner, const char* point)
{
    int state = -1;
    if (strcasecmp(name, "holdingbridge") == 0) {
        state = kEnemyStateHoldBridge;
    } else if (strcasecmp(name, "freeze") == 0) {
        state = kEnemyStateFrozen;
    } else if (strcasecmp(name, "AttackActor") == 0) {
        self->partner = partner;
        state = kEnemyStateAttackActor;
    } else if (strcasecmp(name, "jumptopoint") == 0) {
        Vec3f* pos = NamedPoint__FindByName((char*)&gDataPath, point, 0);
        state = kEnemyStateJumpToPoint;
        if (pos != 0) self->effectPos = *pos;
        else state = -1;
    } else if (strcasecmp(name, "catapultdriver") == 0) {
        state = kEnemyStateCatapultDriver;
    } else if (strcasecmp(name, "idle") == 0) {
        state = kEnemyStateIdle;
    }
    if (state != -1) CEnemy__SetState(self, state);
}

// Sets statePhase and keeps the old one.
void CEnemy__SetPhase(CEnemy* self, int phase)
{
    int old = self->statePhase;
    if (phase == old) return;
    if (phase == 0) {
        old = -1;
        self->unk_938 = old;
    }
    self->statePhase = phase;
    self->prevStatePhase = old;
}

void CEnemy__SetPartner(CEnemy* self, CEnemy* partner) { self->partner = partner; }

void CEnemy__SetEvent(CEnemy* self, int event) { self->event = event; }

// Applies the movement that the state asked for: the speed ahead, and one turn to or by wantedYaw.
void CEnemy__ApplyMovement(CEnemy* self)
{
    if (self->moveOn && self->wantedSpeed != 0.0f) CMover__MoveForward(self, self->wantedSpeed);
    if (self->turnOn) {
        if (self->turnAbsolute) CSimple__RotateToYAngle(self, self->wantedYaw, self->turnTime, 0.0f);
        else CSimple__RotateToYAngleRelative(self, self->wantedYaw, self->turnTime, 0.0f);
        self->turnOn = 0;
    }
}

// Follows the alpha of a phasing enemy: it is drawn as a hologram below 0.4 and has no collision while it is invisible.
void CEnemy__UpdatePhasing(CEnemy* self)
{
    switch (self->phasingState) {
    case kPhasingToHalf:
        if (!(self->ts->alpha > 0.4f)) Instance__SetHolographic(self->ts, 1);
        if (self->ts->alpha == 0.35f) {
            if (!Cast__IsProtagonist(self)) CProtagonist__EnableCollision(self);
            self->phasingState = kPhasingHalf;
        }
        break;
    case kPhasingToInvisible:
        if (!(Abs(self->ts->alpha) >= 0.001f)) {
            if (Cast__IsProtagonist(self)) CProtagonist__DisableCollision(self);
            self->phasingState = kPhasingInvisible;
            self->ts->alpha = 0.0f;
        }
        break;
    case kPhasingToOpaque:
        if (!(self->ts->alpha < 0.4f)) {
            Instance__SetHolographic(self->ts, 0);
            if (!Cast__IsProtagonist(self)) CProtagonist__EnableCollision(self);
        }
        if (!(self->ts->alpha < 0.9f)) self->phasingState = kPhasingOpaque;
        break;
    }
}

// Starts to fade, with a sound, to one of kPhasingOpaque, kPhasingHalf and kPhasingInvisible.
void CEnemy__StartPhasing(CEnemy* self, int phasing)
{
    switch (self->kind) {
    case ENEMY_SPIDER_ANG:
        Sfx__Play3D("spiderangler_phase", self, 1.0f, 0.0f, 0);
        break;
    case ENEMY_SPIDER:
        Sfx__Play3D("spider_phase", self, 1.0f, 0.0f, 0);
        break;
    case ENEMY_ANGLER:
        Sfx__Play3D("angler_phase", self, 1.0f, 0.0f, 0);
        break;
    case ENEMY_STALKER:
        Sfx__Play3D("stalker_phase", self, 1.0f, 0.0f, 0);
        break;
    }
    switch (phasing) {
    case kPhasingOpaque:
        if (self->phasingState == kPhasingHalf) CSimple__AlphaToTarget(self, 1.0f, 1.0f, 0);
        else CSimple__AlphaToTarget(self, 1.0f, 2.0f, 0);
        self->phasingState = kPhasingToOpaque;
        break;
    case kPhasingHalf:
        CSimple__AlphaToTarget(self, 0.35f, 2.0f, 0);
        self->phasingState = kPhasingToHalf;
        break;
    case kPhasingInvisible:
        CSimple__AlphaToTarget(self, 0.0f, 1.0f, 0);
        self->phasingState = kPhasingToInvisible;
        break;
    }
}

// Records a hit. The hit flags of an avatar give the strength: 4, 1, or 2, which shakes the camera.
void CEnemy__RecordHit(CEnemy* self, CActor* by, Vec3f* normal, Vec3f* point, Weapon* weapon)
{
    int kind = weapon->def->type;
    self->hit.kind = kind;
    HIT_FROM(self) = by->pos;
    self->hit.by = by;
    self->hit.normal = *normal;
    HIT_POINT(self) = *point;
    if (kind == kHitAcorn) {
        self->hit.byEnemy = 0;
        self->hit.byAvatar = 0;
        self->hit.strength = 0;
        self->hit.breaksShield = 0;
        self->hit.pushes = 0;
    } else if (IsType(by, kClass_Enemy)) {
        self->hit.byEnemy = 1;
        self->hit.byAvatar = 0;
        self->hit.breaksShield = 0;
        self->hit.strength = 1;
        self->hit.pushes = 0;
    } else if (IsType(by, kClass_Avatar)) {
        CAvatar* avatar = (CAvatar*)by;
        self->hit.byEnemy = 0;
        self->hit.byAvatar = 1;
        U32 flags = avatar->hitFlags;
        if (flags & 4) {
            self->hit.strength = 4;
        } else if (flags & 1) {
            self->hit.strength = 1;
        } else if (flags & 2) {
            ShakeCamera(0.5f, 0.25f, 20.0f, 2.0f, 10.0f, gCameraMgr, self->CActor::pos);
            self->hit.strength = 2;
        }
        if (avatar->hitFlags & 8) self->hit.breaksShield = 1; else self->hit.breaksShield = 0;
        if (avatar->hitFlags & 0x10) self->hit.pushes = 1; else self->hit.pushes = 0;
    } else {
        self->hit.byEnemy = 0;
        self->hit.byAvatar = 0;
        self->hit.breaksShield = 0;
        self->hit.strength = 1;
        self->hit.pushes = 0;
    }
}

// Reaction to a hit by the state of the enemy. Returns 1 if the hit has no further effect. A puffer that is already dying
// bursts.
int CEnemy__ReactByState(CEnemy* self)
{
    if (self->kind == ENEMY_SPIDER && (S16)ts_GetCurrentScript((char*)(void*)self->ts, TS_THREAD_ANIM) == 0x1200) {
        KillEffect(self->effects[0]);
    }
    switch (self->state) {
    case kEnemyStateDying:
        if (self->kind == ENEMY_PUFFER && (self->statePhase == 5 || self->statePhase == 1)) {
            CEnemy__DropPickup(self);
            Sfx__Play3DAtPos("puffer_explode", &self->CActor::pos, 0);
            ParticleEffect__Spawn("NMOctoDie", &self->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            CActor__MarkForDeath(self, 0.0f);
        }
        return 1;
    case kEnemyStateOnFire:
        self->health -= 0.1f;
        return 1;
    case kEnemyStateStunned:
    case kEnemyStateBolaStunned:
        if (self->effects[1] != 0) ParticleEmitter__Kill((void*)self->effects[1]);
        return 0;
    case kEnemyStateSpecialA:
    case kEnemyStateSpecialB:
        if (CEnemy__ReactInSpecialState(self) == 0) break;
    case kEnemyStateRespawn:
    case kEnemyStateMerv:
    case kEnemyStateBound:
        return 1;
    case kEnemyStateHoldBridge:
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | 0xD2, 0, self, 0);
        return 0;
    }
    return 0;
}

// Reaction to a hit by the kind of weapon. Returns 1 if the hit has no further effect.
int CEnemy__ReactToWeapon(CEnemy* self)
{
    switch (self->hit.kind) {
    case kHitGrapnelBola:
        if (CEnemy__HitByGrapnelBola(self)) return 1;
        break;
    case kHitMervBola:
        if (CEnemy__HitByMervBola(self)) return 1;
        break;
    case kHitShamanFire:
    case kHitThwarkThrow:
    case kHitThwarkThrow2:
        if (CEnemy__HitByStun(self)) return 1;
        break;
    case kHitBola:
        if (CEnemy__HitByBola(self)) return 1;
        break;
    case kHitSkull:
        if (CEnemy__HitBySkull(self)) return 1;
        break;
    case kHitBindBola:
        if (CEnemy__HitByBindBola(self)) return 1;
        break;
    case kHitThwarkShot:
    case kHitThwarkCharged:
        return 1;
    }
    return 0;
}

// Reaction to a hit by an avatar. Returns 1 if the hit has no further effect. A warrior blocks every hit from the front.
int CEnemy__ReactToAvatar(CEnemy* self)
{
    CActor* avatar = self->hit.by;
    int breaksShield = CEnemy__IsShieldBreakAnim(self, CurrentAnim(avatar));
    if (self->kind == ENEMY_WARRIOR) {
        if (!(Abs(self->targetTurn) >= lbl_80406F70)) {
            Sfx__Play3DAtPos("warrior_hit", &self->CActor::pos, 0);
            return 1;
        }
        int anim = CurrentAnim(self);
        if (anim == 0x1400) return 1;
        if (anim == 0x1500) return 1;
    }
    if (self->hit.breaksShield) return CEnemy__BreakPhasingOrShield(self);
    if (!breaksShield) return 0;
    if (CEnemy__LoseShieldToAnim(self, CurrentAnim(avatar))) return 1;
    return 0;
}

// Transparent enemies, except those that turn opaque, are not hurt.
int CEnemy__IsPhased(CEnemy* self)
{
    int phasing = self->phasingState;
    if (phasing != kPhasingOpaque) {
        if (phasing != kPhasingToOpaque) return 1;
    }
    return 0;
}

// The animations of an avatar whose attack knocks a shield away.
int CEnemy__IsShieldBreakAnim(CEnemy* self, int anim)
{
    switch (anim) {
    case 0x3E04:
    case 0x3E05:
    case 0x3E06:
    case 0x4400:
    case 0x5600:
    case 0x5601:
    case 0x5602:
    case 0x5603:
        return 1;
    }
    return 0;
}
}

// Sets the enemy on fire. Spawners and octopuses only lose health.
void CEnemy::Fighter_v67()
{
    if (state == kEnemyStateOnFire) return;
    if (state == kEnemyStateDying) return;
    KillEffect(effects[1]);
    CEnemy__ThrowMiniPickups(this, 3, &HIT_POINT(this), &hit.normal);
    switch (kind) {
    case ENEMY_SPAWNER:
    case ENEMY_OCTOPUS: {
        float left = health - 0.05f;
        health = left;
        if (!(left > 0.0f)) CEnemy__SetState(this, kEnemyStateDying);
        break;
    }
    default:
        CEnemy__SetState(this, kEnemyStateOnFire);
        break;
    }
}

// Bitten by a piranha: a strong hit from below by the target.
void CEnemy::Fighter_v66()
{
    // The point behind the enemy is not used.
    Vec3f behind;
    behind.Set(0.0f, 0.0f, -1.0f);
    behind = behind * Rot() + Pos();
    hit.byAvatar = 1;
    hit.byEnemy = 0;
    hit.breaksShield = 1;
    hit.strength = 0x10;
    hit.kind = kHitPiranha;
    hit.by = target;
    HIT_FROM(this) = CActor::pos;
    Vec3f& from = HIT_FROM(this);
    from.y -= 1.0f;
    ZeroVec(hit.normal);
    SetY(hit.normal, 1.0f);
    HIT_POINT(this) = CActor::pos;
    switch (kind) {
    case ENEMY_SPAWNER:
    case ENEMY_OCTOPUS:
        health -= 0.25f;
        break;
    default:
        health -= 0.2f;
        break;
    }
    if (!(health > 0.0f)) {
        CEnemy__SetState(this, kEnemyStateDying);
    } else {
        CEnemy__SetState(this, kEnemyStateHurt);
        CEnemy__SetPhase(this, 0);
    }
}

int CEnemy::Fighter_v65() { return state == kEnemyStateDying; }

extern "C" {
// Reaction to a grapnel bola. A shield stops it; grunts without gravity and grunts at work are not moved, a warrior may
// move again.
int CEnemy__HitByGrapnelBola(CEnemy* self)
{
    if (HasShield(self)) return 1;
    switch (self->kind) {
    case ENEMY_GRUNT:
        if (self->gravity >= 0.0f || self->state == kEnemyStateSpecialA || self->state == kEnemyStateSpecialB) return 1;
    case ENEMY_IMP:
        CEnemy__SetState(self, kEnemyStateGrappled);
        return 1;
    case ENEMY_SPAWNER:
    case ENEMY_OCTOPUS:
        return 1;
    case ENEMY_WARRIOR:
        self->isStationary = 0;
        return 1;
    default:
        return 0;
    }
}

// Reaction to a MERV bola.
int CEnemy__HitByMervBola(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_GRUNT:
    case ENEMY_SHAMAN:
    case ENEMY_STALKER:
    case ENEMY_IMP:
        CEnemy__SetState(self, kEnemyStateMerv);
        return 1;
    }
    return 0;
}

// Reaction to the shots that stun: the fire of a shaman and the thrown thwark.
int CEnemy__HitByStun(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_STALKER:
        if (self->phasingState == kPhasingInvisible || self->phasingState == kPhasingHalf) return 1;
        CEnemy__StartPhasing(self, kPhasingOpaque);
    case ENEMY_GRUNT:
    case ENEMY_SHAMAN:
    case ENEMY_IMP:
    case ENEMY_SPIDER:
        CEnemy__SetState(self, kEnemyStateStunned);
    case ENEMY_SPAWNER:
    case ENEMY_OCTOPUS:
        return 1;
    default:
        return 0;
    }
}

// Reaction to a bola.
int CEnemy__HitByBola(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_GRUNT:
    case ENEMY_SHAMAN:
    case ENEMY_IMP:
        CEnemy__SetState(self, kEnemyStateBolaStunned);
        return 1;
    case ENEMY_STALKER:
        if (self->phasingState != kPhasingInvisible) {
            CEnemy__StartPhasing(self, kPhasingOpaque);
            CEnemy__SetState(self, kEnemyStateBolaStunned);
        }
        return 1;
    case ENEMY_SPIDER:
        if (self->phasingState != kPhasingHalf) {
            CEnemy__StartPhasing(self, kPhasingOpaque);
            CEnemy__SetState(self, kEnemyStateBolaStunned);
        }
        return 1;
    case ENEMY_ANGLER:
    case ENEMY_SPAWNER:
    case ENEMY_OCTOPUS:
        return 1;
    default:
        return 0;
    }
    return 1;
}

// Reaction to a bola that ties up.
int CEnemy__HitByBindBola(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_GRUNT:
    case ENEMY_SHAMAN:
    case ENEMY_STALKER:
    case ENEMY_IMP:
        CEnemy__SetState(self, kEnemyStateBound);
        return 1;
    }
    return 0;
}

// Reaction to a shot that kills at once.
int CEnemy__HitBySkull(CEnemy* self)
{
    self->health = 0.0f;
    CEnemy__SetState(self, kEnemyStateDying);
    return 1;
}

// A hit on an enemy with a shield: a grunt stops and holds the shield towards its target. Returns 1.
int CEnemy__BlockWithShield(CEnemy* self, Vec3f* point, Vec3f* normal)
{
    if (self->kind != ENEMY_GRUNT) return 1;
    // This test is always true.
    if (self->kind == ENEMY_GRUNT) {
        self->turnAbsolute = 1;
        self->wantedYaw = self->targetYaw;
        self->turnTime = 0.0f;
        self->turnOn = 1;
        self->moveOn = 0;
        CMover__MoveForward(self, 0.0f);
        ParticleEffect__Spawn("rhino_hit", point, (int)normal, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        CActor__StartAnimation(self, 0xA00, 1, 0, 0);
        Sfx__Play3DAtPos("Shield_Hit", &self->CActor::pos, 0);
        self->busy = 1;
        self->busySince = gTime.prevTime;
        return 1;
    }
}

// Reaction to a hit by another enemy. Returns 1 if the hit has no further effect. Puffers and spawners hurt no enemy, and an
// enemy that was sent to attack an actor which is no enemy is not hurt at all. A warrior kills a grunt.
int CEnemy__ReactToEnemy(CEnemy* self, CEnemy* by)
{
    if (self->state != kEnemyStateAttackActor || IsType(self->partner, kClass_Enemy)) {
        switch (by->kind) {
        case ENEMY_WARRIOR:
            if (self->kind != ENEMY_GRUNT) return 0;
            self->health = 0.0f;
            CEnemy__SetState(self, kEnemyStateDying);
            return 1;
        case ENEMY_PUFFER:
        case ENEMY_SPAWNER:
            break;
        default:
            goto hurt;
        }
    }
    return 1;
hurt:
    return 0;
}

// Reaction to a hit in one of the special states. Returns 1 if the hit has no further effect.
int CEnemy__ReactInSpecialState(CEnemy* self)
{
    int stop = 0;
    switch (self->kind) {
    case ENEMY_ANGLER:
    case ENEMY_SPIDER_ANG:
        if (stop) CEnemy__SetPhase(self, 5);
        return 1;
    case ENEMY_PUFFER:
        if (self->target->ts->threads[TS_THREAD_ANIM2]->label == 0x500) self->health -= 0.25f;
        if (!(self->health > 0.0f)) CEnemy__SetState(self, kEnemyStateDying);
        return 1;
    case ENEMY_GRUNT:
        return 1;
    }
    return 0;
}

// Reaction to an attack that reveals: a phasing enemy turns opaque and, unless it is a spider, stays so; others lose the
// shield. Returns 1 if there was a shield.
int CEnemy__BreakPhasingOrShield(CEnemy* self)
{
    if (self->phasing && self->phasingState) {
        if (self->kind != ENEMY_SPIDER) self->phasing = 0;
        CEnemy__StartPhasing(self, kPhasingOpaque);
        return 0;
    }
    if (!HasShield(self)) return 0;
    DropShield(self);
    return 1;
}

// Drops the shield if the animation of the avatar is one of those in CEnemy__IsShieldBreakAnim. Returns 1 if there was one.
int CEnemy__LoseShieldToAnim(CEnemy* self, int anim)
{
    switch (anim) {
    case 0x3E04:
    case 0x3E05:
    case 0x3E06:
    case 0x4400:
    case 0x5600:
    case 0x5601:
    case 0x5602:
    case 0x5603:
        if (HasShield(self)) {
            DropShield(self);
            return 1;
        }
    }
    return 0;
}
}

static inline void SetAreaHit(CEnemy* self, AreaAttackEvent* attack, int type, int strength)
{
    HIT_FROM(self) = attack->pos;
    self->hit.kind = attack->kind;
    self->hit.byAvatar = type;
    self->hit.strength = strength;
    self->hit.byEnemy = 0;
    self->hit.breaksShield = 0;
    self->hit.by = 0;
}

extern "C" {
// Area attack of an avatar. Kind 0x32 only hurts and knocks the shield away, all others kill. Returns 1.
int CEnemy__HandleAreaAttack(CEnemy* self, AreaAttackEvent* attack)
{
    if (self->phasingState != kPhasingOpaque) return 1;
    if (self->state == kEnemyStateDying || HasState(self, kEnemyStateRespawn)) return 1;
    if (FindTargetEvent__TestActor(attack, self) == 0) return 1;
    if (self->kind == ENEMY_GRUNT && (self->state == kEnemyStateSpecialA || HasState(self, kEnemyStateSpecialB))) return 1;
    attack->found = 0;
    if (attack->kind == 0x32) {
        SetAreaHit(self, attack, 1, 2);
        if (HasShield(self) != 0) DropShield(self);
        // In this state partner is the effect of the bola.
        if (self->state == kEnemyStateBound && self->partner != 0) SwooshGenerator__Remove(self->partner);
        CEnemy__SetState(self, kEnemyStateHurt);
        return 1;
    } else {
        self->health = 0.0f;
        SetAreaHit(self, attack, 1, 4);
        CEnemy__SetState(self, kEnemyStateHurt);
        return 1;
    }
}

// Reaction to a blast up to twice its radius: thrown away from it, twice as hard inside the inner radius. A grunt that
// survives is only alarmed, not hurt. Returns 0 when the enemy is too far away or drives a catapult.
int CEnemy__HandleBlast(CEnemy* self, BlastEvent* blast)
{
    Vec3f d;
    d = self->Pos() - blast->pos;
    float dist = d.Ref().Length();
    if (self->kind == ENEMY_ANGLER && self->state == kEnemyStateSpecialA) return 1;
    if (gWorld->setup->level == LEVEL_PLNTRM1A && self->kind == ENEMY_WARRIOR && blast->kind == 1 &&
        !(dist >= blast->radius * 2.0f)) {
        self->health = 0.0f;
        CEnemy__SetState(self, kEnemyStateDying);
        return 1;
    }
    if (self->kind == ENEMY_SPIDER && (S16)ts_GetCurrentScript((char*)(void*)self->ts, TS_THREAD_ANIM) == 0x1200) {
        KillEffect(self->effects[0]);
    }
    if (blast->kind == 3 && (self->kind == ENEMY_ANGLER || self->kind == ENEMY_SPIDER_ANG)) return 1;
    if (!(dist <= blast->radius * 2.0f)) return 0;
    switch (self->state) {
    case kEnemyStateDying:
    case kEnemyStateRespawn:
        return 1;
    case kEnemyStateOnFire:
        KillEffect(self->effects[0]);
    case kEnemyStateStunned:
    case kEnemyStateBolaStunned:
        KillEffect(self->effects[1]);
        break;
    case kEnemyStateCatapultDriver:
        CActor__StartAnimation(self, 0x2100, 0, 0, 0);
        return 0;
    }
    if (self->state == kEnemyStateHoldBridge) CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | 0xD2, 0, self, 0);
    if (self->phasing != 0 && self->phasingState != kPhasingOpaque) {
        if (self->kind != ENEMY_SPIDER) self->phasing = 0;
        CEnemy__StartPhasing(self, kPhasingOpaque);
        SfxLoop__Stop(&self->loopSounds[0]);
        if (self->kind == ENEMY_STALKER || HasKind(self, ENEMY_ANGLER) || self->kind == ENEMY_SPIDER_ANG ||
            HasKind(self, ENEMY_SPIDER))
            CEnemy__SetState(self, kEnemyStateStunned);
        return 1;
    }
    switch (self->kind) {
    case ENEMY_GRUNT:
        if (self->state == kEnemyStateSpecialA || HasState(self, kEnemyStateSpecialB)) return 1;
        break;
    case ENEMY_WARRIOR:
        if (Abs(self->targetTurn) < lbl_80406F70) return 1;
        if (CurrentAnim(self) == 0x1400 || CurrentAnim(self) == 0x1500) return 1;
        break;
    case ENEMY_SPAWNER:
    case ENEMY_OCTOPUS:
        return 1;
    }
    if (self->kind == ENEMY_SHAMAN && (self->ts->flags & kInstanceHidden)) return 1;
    if (HasShield(self)) DropShield(self);
    if (self->busy != 0) self->busy = 0;
    if (!(dist > blast->innerRadius)) {
        NormFast(d);
        d = d * 4.0f;
        if (self->kind == ENEMY_GRUNT || self->kind == ENEMY_SHAMAN || self->kind == ENEMY_IMP) SetY(d, 6.0f);
        else SetY(d, 0.0f);
        TakeDamage(self, blast->power * 2.0f);
    } else {
        NormFast(d);
        d = d * 2.0f;
        if (self->kind == ENEMY_GRUNT || self->kind == ENEMY_SHAMAN || self->kind == ENEMY_IMP) SetY(d, 3.0f);
        else SetY(d, 0.0f);
        TakeDamage(self, blast->power);
    }
    CMover__MoveForward(self, 0.0f);
    self->vel = d;
    self->hit.by = 0;
    HIT_FROM(self) = blast->pos;
    self->hit.kind = kHitEgg;
    if (!(self->health > 0.0f)) {
        CEnemy__SetState(self, kEnemyStateDying);
        return 1;
    }
    if (self->kind == ENEMY_GRUNT) {
        CEnemy__SetState(self, kEnemyStateAlert);
        if (!(dist >= blast->radius)) {
            if (self->group != 0) EnemyGroup__ReleaseAttackPoint(self->group, self);
            d = blast->pos - self->Pos();
            float yaw = Yaw(d);
            self->turnAbsolute = 1;
            self->turnOn = 1;
            self->wantedYaw = yaw;
            self->turnTime = 0.0f;
            CActor__StartAnimation(self, 0x1A00, 1, 0, 0);
            self->busy = 1;
            self->busySince = gTime.prevTime;
        }
    } else {
        if (self->kind == ENEMY_PUFFER && self->state == kEnemyStateSpecialA) return 1;
        CEnemy__SetState(self, kEnemyStateHurt);
    }
    return 1;
}
}
