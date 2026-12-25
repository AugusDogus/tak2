// The states of an enemy: the dispatcher, the start, the flight of a happy ball along a path, and waiting for the player.
#define OWNS_800B65C8
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/path.h"
#include "game/script.h"
#include "game/world.h"

// CEnemy::state (descriptive names).
enum {
    kEnemyStateStart = 0,
    kEnemyStateIdle = 1,
    kEnemyStateAlert = 2,
    kEnemyStateAttack = 3,
    kEnemyStateHurt = 4,
    kEnemyStateDying = 5,
    kEnemyStateRespawn = 6,
    kEnemyStateChase = 7,
    kEnemyStateUnk8 = 8,                // back to kEnemyStateIdle at once
    kEnemyStateBackAway = 9,
    kEnemyStateHelp = 0xA,              // a shaman chooses the spell for another enemy
    kEnemyStateCast = 0xC,
    kEnemyStateStunned = 0xD,
    kEnemyStateGrappled = 0xE,          // pulled along by a grapnel bola
    kEnemyStateRecover = 0xF,
    kEnemyStateSpecialA = 0x10,         // these two depend on the kind; a grunt that works with a warrior
    kEnemyStateSpecialB = 0x11,
    kEnemyStateHoldBridge = 0x12,
    kEnemyStateJumpToPoint = 0x13,
    kEnemyStateRammed = 0x14,           // thrown by a catapult that drove into it
    kEnemyStateFollowPath = 0x15,
    kEnemyStateFrozen = 0x16,
    kEnemyStateAttackActor = 0x17,
    kEnemyStateMerv = 0x18,             // lifted by a MERV bola until it explodes
    kEnemyStateBound = 0x19,            // tied up by a bola
    kEnemyStateOnFire = 0x1A,
    kEnemyStateFall = 0x1B,
    kEnemyStateCatapultDriver = 0x1C,
    kEnemyStateGrabbed = 0x1D,          // by the spirit eagle
    kEnemyStateBolaStunned = 0x1E
};

// CEnemy::phasingState.
enum {
    kPhasingOpaque = 0,
    kPhasingInvisible = 4
};

extern "C" {
extern S32 lbl_80405708;                // CActor::deathEvents: tell the actors that ignore this one
extern S32 lbl_80405F88;                // random seed
extern S32 lbl_80407070;                // CProtagonist::pushHint

PathManager* GetPathManager() asm("GetPathMgr");
Path* FindPath(PathManager* paths, const char* name, int group) asm("PathManager__FindPath");
int PlayLoop(const char* name, CActor* actor, S32* handle) asm("Sfx__Play3DDefault");

void CEnemy__SetState(CEnemy* self, int state);
void CEnemy__SetPhase(CEnemy* self, int phase);
void CEnemy__SetPartner(CEnemy* self, CEnemy* partner);
void CEnemy__StartPhasing(CEnemy* self, int phasing);
void CEnemy__StateFollowPath(CEnemy* self);
void CEnemy__FollowPathWarrior(CEnemy* self);
void CEnemy__FollowPathHappy(CEnemy* self);
void CEnemy__StateRammed(CEnemy* self);
void CEnemy__StateStart(CEnemy* self);
void CEnemy__StateIdle(CEnemy* self);
void CEnemy__IdleGrunt(CEnemy* self);
void CEnemy__IdleImp(CEnemy* self);
void CEnemy__IdleStalker(CEnemy* self);
void CEnemy__IdleSpawner(CEnemy* self);
void CEnemy__IdleWarrior(CEnemy* self);
void CEnemy__IdleAngler(CEnemy* self);
int CEnemy__FindHappySpawner(CEnemy* self);
}

static inline int CurrentAnim(const CActor* actor) { return actor->ts->threads[TS_THREAD_ANIM]->label; }
static inline int AsBool(int value) { int r = 0; if (value) r = 1; return r; }
// Two tests of the state side by side would be merged into one range test.
static inline int HasState(const CEnemy* enemy, int state) { return enemy->state == state; }

static inline int HasPath(const PathFollower& follower) { int r = 0; if (follower.path != 0) r = 1; return r; }
static inline void SetPathSpeed(CEnemy* enemy, float speed)
{
    enemy->CFloater::moveSpeed = speed;
    enemy->PathFollower_v16(speed);
    enemy->PathFollower_v15(speed);
}

// The enemy does not collide with the actor, which may be 0.
static inline void IgnoreActor(CEnemy* enemy, ActorInterface* actor)
{
    enemy->ignoreInterface = actor;
    if (enemy->ignoreInterface != 0) {
        enemy->ignoreActor = enemy->ignoreInterface->ActorInterface_v05();
        enemy->ignoredActor = enemy->ignoreInterface->ActorInterface_v05();
        if (lbl_80405708 != 0) enemy->ignoredActor->deathEvents |= lbl_80405708;
    } else {
        enemy->ignoreActor = 0;
        enemy->ignoredActor = 0;
    }
}

static inline void SetAlertDist(CEnemy* enemy, float dist) { enemy->alertDist = dist; enemy->alertDistSq = dist * dist; }
static inline void SetAttackRange(CEnemy* enemy, float range) { enemy->attackRange = range; enemy->attackRangeSq = range * range; }

extern "C" {
// One step of the current state. Phase 2 of any state means that nothing is left to do.
void CEnemy__UpdateState(CEnemy* self)
{
    char* p = (char*)self;
    if (self->statePhase == 2) return;
    if (self->prevState == kEnemyStateOnFire) {
        if (self->state != kEnemyStateDying && self->onGround != 0) self->envActiveLocked = 0;
        if (self->effects[0] != 0 && !(self->kind == ENEMY_HAPPY && self->state == kEnemyStateDying)) {
            ParticleEmitter__Kill((void*)self->effects[0]);
            self->effects[0] = 0;
        }
        if (self->loopSounds[0] != 0) SfxLoop__Stop(&self->loopSounds[0]);
    }
    CEnemy__UpdateTarget(self);
    switch (self->state) {
    case kEnemyStateStart:
        CEnemy__StateStart(self);
        break;
    case kEnemyStateIdle:
        CEnemy__StateIdle(self);
        break;
    case kEnemyStateAlert:
        CEnemy__UpdateAlert(p);
        break;
    case kEnemyStateChase:
        CEnemy__Approach(p);
        break;
    case kEnemyStateUnk8:
        CEnemy__NoGroupPlace(p);
        break;
    case kEnemyStateHelp:
        CEnemy__HelpPartner(p);
        break;
    case kEnemyStateBackAway:
        CEnemy__BackAway(p);
        break;
    case kEnemyStateAttack:
        CEnemy__UpdateAttack(p);
        break;
    case kEnemyStateRecover:
        CEnemy__UpdateAfterAttack(p);
        break;
    case kEnemyStateHurt:
        CEnemy__UpdateHurt(p);
        break;
    case kEnemyStateDying:
        CEnemy__DyingState(p);
        break;
    case kEnemyStateRespawn:
        CEnemy__StateRespawn(p);
        break;
    case kEnemyStateCast:
        CEnemy__StateShamanCast(p);
        break;
    case kEnemyStateStunned:
    case kEnemyStateBolaStunned:
        CEnemy__StateStunned(p);
        break;
    case kEnemyStateGrappled:
        CEnemy__StateGrapnel(p);
        break;
    case kEnemyStateMerv:
        CEnemy__StateMerv(p);
        break;
    case kEnemyStateBound:
        CEnemy__StateBolaBound(p);
        break;
    case kEnemyStateSpecialA:
    case kEnemyStateSpecialB:
        CEnemy__UpdateSpecial(p);
        break;
    case kEnemyStateHoldBridge:
        CEnemy__UpdateHoldBridge(p);
        break;
    case kEnemyStateJumpToPoint:
        CEnemy__UpdateJumpToPoint(p);
        break;
    case kEnemyStateRammed:
        CEnemy__StateRammed(self);
        break;
    case kEnemyStateFollowPath:
        CEnemy__StateFollowPath(self);
        break;
    case kEnemyStateFrozen:
        CEnemy__UpdateFreeze(p);
        break;
    case kEnemyStateAttackActor:
        CEnemy__UpdateAttackActor(p);
        break;
    case kEnemyStateOnFire:
        CEnemy__StateOnFire(p);
        break;
    case kEnemyStateFall:
        CEnemy__StateFalling(p);
        break;
    case kEnemyStateCatapultDriver:
        CEnemy__StateInvulnerable(p);
        break;
    case kEnemyStateGrabbed:
        self->stateLocked = 1;
        CEnemy__SetPhase(self, 2);
        break;
    default:
        break;
    }
}

// kEnemyStateFollowPath
void CEnemy__StateFollowPath(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_HAPPY:
        CEnemy__FollowPathHappy(self);
        break;
    case ENEMY_WARRIOR:
        CEnemy__FollowPathWarrior(self);
        break;
    }
}

// A warrior walks to the end of its path.
void CEnemy__FollowPathWarrior(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0: {
        CActor__StartAnimation(self, 0x200, 0, 0, 0);
        PathFollower& follower = *self;
        SetPathSpeed(self, 2.5f);
        self->followingPath = HasPath(follower);
        CEnemy__SetPhase(self, 1);
        follower.reverseAtEnd = 0;
        follower.dropOnGround = 1;
        break;
    }
    case 1:
        if (self->atEndPoint != 0) {
            self->followingPath = 0;
            CEnemy__SetState(self, kEnemyStateIdle);
        }
        break;
    case 2:
        break;
    }
}

// A happy ball floats along its path. It calls its spawner every 5 seconds until EVENT_ACTIVATE ends the waiting. A ball with
// teleportPoints (its level setting is bHappyAttacks) then chases the player. One without attacks the power tower that is
// its partner, and dies on the way if the variable numGunkHit of the tower's script becomes negative.
void CEnemy__FollowPathHappy(CEnemy* self)
{
    if (self->busy != 0) {
        if (!(self->busyUntil >= gTime.prevTime)) {
            CEnemy__SetPhase(self, 0);
            self->busy = 0;
        }
        return;
    }
    switch (self->statePhase) {
    case 0:
        if (CEnemy__FindHappySpawner(self)) {
            CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | EVENT_SPAWN_GREMLIN, 0, self, self->spawner);
            CEnemy__SetPhase(self, 1);
            self->busyUntil = gTime.prevTime + 5.0f;
            self->busy = 1;
            self->busySince = gTime.prevTime;
        } else {
            CActor__MarkForDeath(self, 0.0f);
        }
        break;
    case 1: {
        self->envActiveLocked = 0;
        self->Actor_v11(0);
        PathFollower& follower = *self;
        SetPathSpeed(self, 3.0f);
        self->followingPath = HasPath(follower);
        follower.orientYAngleOnly = 1;
        CEnemy__SetPhase(self, 3);
        follower.reverseAtEnd = 0;
        follower.dropOnGround = 0;
        SfxLoop__Stop(&self->loopSounds[0]);
        Sfx__Play3D("happy_floating_loop", self, 1.0f, 0.0f, &self->loopSounds[0]);
        break;
    }
    case 3:
        if (self->atEndPoint != 0) {
            self->vel = Vec3f(0.0f, 0.0f, 0.0f);
            self->moveOn = 0;
            self->turnOn = 0;
            self->followingPath = 0;
            CEnemy__SetPhase(self, 5);
            self->patrol = 0;
            CSimple__SetAngleX(self, 0.0f);
            CSimple__SetRotVelX(self, 0.0f);
            CSimple__SetAngleZ(self, 0.0f);
            CSimple__SetRotVelZ(self, 0.0f);
        }
        if (self->teleportPoints == 0 && self->partner != 0) {
            if (ts_GetVarInt(self->partner->ts, TS_THREAD_AI, "numGunkHit") < 0) {
                self->patrol = 0;
                CEnemy__SetState(self, kEnemyStateDying);
            }
        }
        break;
    case 5:
        if (self->teleportPoints != 0) {
            self->home = self->CActor::pos;
            if (!(self->targetDistSq >= self->alertDistSq)) {
                self->partner = (CEnemy*)(void*)self->target;
                CEnemy__SetState(self, kEnemyStateChase);
            } else {
                CEnemy__SetState(self, kEnemyStateIdle);
            }
        } else if (self->partner != 0 && self->partner->actorType == ACTOR_POWERTOWER) {
            self->turnOn = 0;
            self->moveOn = 0;
            CEnemy__SetState(self, kEnemyStateAttack);
        } else {
            self->home = self->CActor::pos;
            CEnemy__SetState(self, kEnemyStateIdle);
        }
        break;
    }
}

// Rammed by a catapult: grunts, shamans and imps die, stalkers, octopuses and spiders get up after 2 seconds, when they are
// on the ground.
void CEnemy__StateRammed(CEnemy* self)
{
    switch (self->statePhase) {
    case 0:
        self->busyUntil = gTime.prevTime + 2.0f;
        switch (self->kind) {
        case ENEMY_STALKER:
            CActor__StartAnimation(self, 0x300, 1, 0, 0);
            CEnemy__SetPhase(self, 1);
            break;
        case ENEMY_OCTOPUS:
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            CEnemy__SetPhase(self, 1);
            break;
        case ENEMY_SPIDER:
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            CEnemy__SetPhase(self, 1);
            break;
        case ENEMY_GRUNT:
            self->keepMoving = 0;
            CEnemy__SetState(self, kEnemyStateDying);
            self->stateFlags |= 2;
            break;
        case ENEMY_SHAMAN:
        case ENEMY_IMP:
            CEnemy__SetState(self, kEnemyStateDying);
            break;
        }
        break;
    case 1:
        if (gTime.prevTime > self->busyUntil && self->onGround != 0) {
            self->envActiveLocked = 0;
            self->keepMoving = 0;
            Vec3f still;
            ZeroVec(still);
            self->vel = still;
            CEnemy__SetState(self, kEnemyStateIdle);
        }
        break;
    case 5:
        CEnemy__SetState(self, kEnemyStateIdle);
        break;
    }
}

// The first state: collision, shadow and settings of the kind, then kEnemyStateIdle.
void CEnemy__StateStart(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0:
        self->home = self->CActor::pos;
        self->startPos = self->home;
        IgnoreActor(self, 0);
        switch (self->kind) {
        case ENEMY_NONE:
            return;
        case ENEMY_IMP:
            CSimple__AddShadow(self, 0.5f, 0.8f);
            break;
        case ENEMY_GRUNT:
            CEnemy__AttachJointEffects(self, 0);
            CEnemy__SetBox(self, 0.5f, 0.8f, 0.5f, 0.7f);
            CSimple__AddShadow(self, 0.5f, 0.8f);
            if (self->spawned != 0) {
                CMover__MoveForward(self, 2.5f);
                CActor__StartAnimation(self, 0x1600, 0, 0, 0);
                CEnemy__SetState(self, kEnemyStateIdle);
                self->busy = 1;
                self->busySince = gTime.prevTime;
                return;
            }
            break;
        case ENEMY_SHAMAN: {
            self->envActive = 1;
            self->envActiveLocked = 1;
            CSimple__UpdateCollisionMask(self);
            self->ranged = 1;
            CEnemy__SetState(self, kEnemyStateIdle);
            Vec3f unused(0.0f, 0.0f, 0.0f);
            CEnemy__SetBox(self, 0.65f, 1.0f, 0.65f, 0.7f);
            if (self->startInactive != 0) return;
            CEnemy__AttachJointEffects(self, 0);
            CSimple__AddShadow(self, 0.5f, 0.8f);
            return;
        }
        case ENEMY_WARRIOR:
            if (gWorld->setup->level == LEVEL_ARENA) self->pushHint = lbl_80407070;
            CProtagonist__CreateVolumes(self, 9);
            CProtagonist__AddBoneVolumeByName(self, "thighright");
            CProtagonist__AddBoneVolumeByName(self, "thighleft");
            CProtagonist__AddBoneVolumeByName(self, "bicepright");
            CProtagonist__AddBoneVolumeByName(self, "handright");
            CProtagonist__AddBoneVolumeByName(self, "bicepleft");
            CProtagonist__AddBoneVolumeByName(self, "handleft");
            CProtagonist__AddBoneVolumeByName(self, "head");
            CProtagonist__AddBoneVolumeByName(self, "spine1");
            CProtagonist__AddBoneVolumeByName(self, "club3");
            CProtagonist__EndVolumes(self);
            {
                Vec3f scale(0.5f, 0.5f, 0.5f);
                CProtagonist__ScaleBoneVolume(self, "head", &scale);
            }
            {
                Vec3f scale(0.25f, 0.25f, 0.25f);
                CProtagonist__ScaleBoneVolume(self, "club3", &scale);
            }
            self->Protagonist_v37(1);
            CSimple__AddShadow(self, 1.5f, 1.5f);
            SetAlertDist(self, 15.0f);
            SetAttackRange(self, 7.0f);
            if (self->spawned != 0) {
                Path* path = FindPath(GetPathManager(), "GM_WarriorSpawnPath", -1);
                if (path != 0) {
                    self->PathFollower_v11(path);
                    CEnemy__SetState(self, kEnemyStateFollowPath);
                    return;
                }
            }
            break;
        case ENEMY_SPAWNER:
            CEnemy__SetBox(self, 0.9f, 1.0f, 0.9f, 0.7f);
            CSimple__AddShadow(self, 1.0f, 1.0f);
            CEnemy__SetState(self, kEnemyStateIdle);
            return;
        case ENEMY_PUFFER: {
            Vec3f v;
            Vec3f unused;
            IgnoreActor(self, (CSimple*)(void*)self->target);
            self->includeMask = kLayer00000800.Plus(kLayer10000000);
            int zero = 0;
            // Swims off to a point 4 units away.
            float angle = RandRange(&lbl_80405F88, 0.0f, lbl_80406F6C);
            self->aimYaw = angle;
            float s = sinf(angle);
            float c = cosf(angle);
            v.x = s;
            SetZ(v, c);
            v = self->CActor::pos + v * 4.0f;
            SetY(v, 0.0f);
            {
                Vec3f point(v);
                CEnemy__TurnToward(self, &point);
            }
            CEnemy__SetPhase(self, 5);
            self->wantedSpeed = 0.0f;
            CEnemy__SetBox(self, 1.0f, 0.25f, 1.0f, -100.0f);
            self->holding = zero;
            if (CurrentAnim(self) == 0x400) {
                self->busy = 1;
                self->busySince = gTime.prevTime;
            } else if (CurrentAnim(self) == 0x900) {
                SetY(self->CActor::pos, CActor__GetGroundHeight(self) - 0.2f);
            }
            return;
        }
        case ENEMY_ANGLER:
            CProtagonist__DisableCollision(self);
            self->phasing = 1;
            self->phasingState = kPhasingInvisible;
            self->ts->alpha = 0.0f;
            CEnemy__SetBox(self, 1.0f, 1.0f, 1.0f, 0.7f);
            CEnemy__SetState(self, kEnemyStateIdle);
            CSimple__AddShadow(self, 0.5f, 0.8f);
            return;
        case ENEMY_OCTOPUS: {
            CEnemy__SetBox(self, 0.9f, 0.5f, 0.9f, 0.84999996f);
            CEnemy__SetState(self, kEnemyStateIdle);
            CSimple__AddShadow(self, 0.5f, 0.5f);
            Vec3f scale(0.0f, 0.0f, 0.0f);
            scale.Set(0.5f, 0.5f, 0.5f);
            CSimple__ScaleToTarget(self, &scale, 0.01f, 0.0f, 0);
            return;
        }
        case ENEMY_STALKER:
            self->phasing = 1;
            CEnemy__SetBox(self, 1.0f, 1.0f, 1.0f, -100.0f);
            CEnemy__SetState(self, kEnemyStateIdle);
            return;
        case ENEMY_SPIDER:
            self->phasing = 1;
            self->phasingState = kPhasingOpaque;
            CSimple__AddShadow(self, 0.5f, 0.8f);
            break;
        case ENEMY_SPIDER_ANG:
            CProtagonist__DisableCollision(self);
            self->phasing = 1;
            self->phasingState = kPhasingInvisible;
            self->ts->alpha = 0.0f;
            CEnemy__SetState(self, kEnemyStateIdle);
            CEnemy__SetBox(self, 1.0f, 1.0f, 1.0f, 0.7f);
            CEnemy__SetState(self, kEnemyStateIdle);
            return;
        case ENEMY_HAPPY:
            self->ranged = 1;
            self->gravity = 0.0f;
            CEnemy__SetState(self, kEnemyStateIdle);
            return;
        }
        CEnemy__SetState(self, kEnemyStateIdle);
        break;
    case 5:
        if (self->kind != ENEMY_PUFFER) return;
        self->gravity = 0.0f;
        if (CurrentAnim(self) != 0x900) {
            AddY(self->CActor::pos, 2.0f);
            CActor__StartAnimation(self, 0x100, 0, 0, 0);
            CSimple__AddShadow(self, 0.7f, 0.7f);
        }
        CEnemy__SetState(self, kEnemyStateIdle);
        break;
    default:
        CEnemy__SetPhase(self, 0);
        break;
    }
}

// kEnemyStateIdle. Every kind waits for the player to come within alertDist in its own way.
void CEnemy__StateIdle(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_SHAMAN: CEnemy__IdleShaman((char*)self); break;
    case ENEMY_WARRIOR: CEnemy__IdleWarrior(self); break;
    case ENEMY_PUFFER: CEnemy__IdlePuffer((char*)self); break;
    case ENEMY_OCTOPUS: CEnemy__IdleOctopus((char*)self); break;
    case ENEMY_ANGLER: CEnemy__IdleAngler(self); break;
    case ENEMY_SPIDER: CEnemy__IdleSpider((char*)self); break;
    case ENEMY_SPIDER_ANG: CEnemy__IdleSpiderAngler((char*)self); break;
    case ENEMY_HAPPY: CEnemy__IdleHappy((char*)self); break;
    case ENEMY_GRUNT: CEnemy__IdleGrunt(self); break;
    case ENEMY_IMP: CEnemy__IdleImp(self); break;
    case ENEMY_STALKER: CEnemy__IdleStalker(self); break;
    case ENEMY_SPAWNER: CEnemy__IdleSpawner(self); break;
    default:
        if (self->idleBehavior == 0) {
            switch (self->statePhase) {
            case 0:
                CEnemy__PlayIdleAnimation((char*)self, 0);
                CEnemy__SetPhase(self, 1);
                break;
            case 1:
                if (self->alertType == 0 && self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, kEnemyStateAlert);
                break;
            }
        }
        break;
    }
}

// The next four are the same but for the animations: stand (phase 1), and with bWander set, walk about (phase 3). The script
// of the animations decides when to walk and when to stand again; at an obstacle or a drop the enemy stops.
void CEnemy__IdleGrunt(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0:
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) CEnemy__Wander(self);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, kEnemyStateAlert);
        else if (CurrentAnim(self) == 0x1B01) CEnemy__SetPhase(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            CEnemy__SetState(self, kEnemyStateAlert);
        } else if (CurrentAnim(self) == 0x1B02) {
            CEnemy__SetPhase(self, 0);
        } else if (CActor__IsWayAheadBlocked(self, self->settingSpeed) != 0) {
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, 0);
            CActor__StartAnimation(self, 0x800, 1, 0, 0);
            self->busy = 1;
            self->busySince = gTime.prevTime;
        }
        break;
    }
}

void CEnemy__IdleImp(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0:
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) CEnemy__Wander(self);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, kEnemyStateAlert);
        else if (CurrentAnim(self) == 0x1001) CEnemy__SetPhase(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            CEnemy__SetState(self, kEnemyStateAlert);
        } else if (CurrentAnim(self) == 0x1002) {
            CEnemy__SetPhase(self, 0);
        } else if (CActor__IsWayAheadBlocked(self, self->settingSpeed) != 0) {
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, 0);
            CActor__StartAnimation(self, 0x300, 1, 0, 0);
            self->busy = 1;
            self->busySince = gTime.prevTime;
        }
        break;
    }
}

void CEnemy__IdleStalker(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0:
        if (self->phasingState != kPhasingOpaque) CEnemy__StartPhasing(self, kPhasingOpaque);
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) CEnemy__Wander(self);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, kEnemyStateAlert);
        else if (CurrentAnim(self) == 0xD01) CEnemy__SetPhase(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            CEnemy__SetState(self, kEnemyStateAlert);
        } else if (CurrentAnim(self) == 0xD02) {
            CEnemy__SetPhase(self, 0);
        } else if (CActor__IsWayAheadBlocked(self, self->settingSpeed) != 0) {
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, 0);
            CActor__StartAnimation(self, 0xA00, 1, 0, 0);
            self->busy = 1;
            self->busySince = gTime.prevTime;
        }
        break;
    }
}

void CEnemy__IdleSpawner(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0:
        self->flightStarted = 0;
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) CEnemy__Wander(self);
        CEnemy__SetBox(self, 0.9f, 1.0f, 0.9f, 0.55f);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (!(self->targetDistSq >= self->alertDistSq)) CEnemy__SetState(self, kEnemyStateAlert);
        else if (CurrentAnim(self) == 0x101) CEnemy__SetPhase(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            self->moveOn = 0;
            self->wantedSpeed = 0.0f;
            CEnemy__SetState(self, kEnemyStateAlert);
        } else if (CurrentAnim(self) == 0x102) {
            CEnemy__SetPhase(self, 0);
        } else if (CActor__IsWayAheadBlocked(self, self->settingSpeed + 0.2f) != 0) {
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, 0);
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            self->busy = 1;
            self->busySince = gTime.prevTime;
        }
        break;
    }
}

// A warrior of a group collects up to three grunts (helpers, counted by gunkHits) while teleportPoints is set: it calls an
// idle one within 10 units. It throws all of them away when one has left kEnemyStateSpecialA and kEnemyStateSpecialB.
void CEnemy__IdleWarrior(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0:
        self->teleportPoints = 0;
        CEnemy__StopClubTrail(self);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (self->teleportPoints != 0 && self->group != 0) {
            if (self->gunkHits != 0) {
                int stray = 0;
                for (int i = 0; i < self->gunkHits; i++) {
                    if (!HasState(self->helpers[i], kEnemyStateSpecialA) && !HasState(self->helpers[i], kEnemyStateSpecialB)) stray = 1;
                }
                if (stray) {
                    while (self->gunkHits > 0) CEnemy__ThrowHelper(self);
                }
            }
            if (self->gunkHits <= 2) {
                CEnemy* grunt = (CEnemy*)(void*)EnemyGroup__PickRandomOfKind((char*)(void*)self->group, ENEMY_GRUNT);
                if (grunt != 0 && grunt->state == kEnemyStateIdle) {
                    if (!(LenSq(self->Pos() - grunt->Pos()) >= 100.0f)) {
                        self->partner = grunt;
                        CEnemy__SetState(grunt, kEnemyStateSpecialA);
                        CEnemy__SetPartner(grunt, self);
                        CEnemy__SetState(self, kEnemyStateSpecialA);
                    }
                    break;
                }
            }
        }
        if (!(self->targetDistSq >= self->alertDistSq)) CEnemy__SetState(self, kEnemyStateAlert);
        break;
    case 2:
        break;
    }
}

// An invisible angler waits at the current named point, with dream mana around it as a bait, and appears when the player is
// within attackRange and at most 3 units higher or lower.
void CEnemy__IdleAngler(CEnemy* self)
{
    if (self->busy != 0) return;
    if (self->phasingState != kPhasingOpaque) {
        switch (self->statePhase) {
        case 0:
            if (self->phasingState == kPhasingInvisible) {
                SfxLoop__Stop(&self->loopSounds[0]);
                PlayLoop("angler_glow_loop", self, &self->loopSounds[0]);
                if (self->teleportPoints != 0) {
                    Vec3f point;
                    point = *self->namedPoints[self->namedPoint];
                    CEnemy__TurnToward(self, &point);
                    self->CActor::pos = self->aim;
                    CActor__PlaceOnGround(self, 0.0f);
                }
                if (CActor__CountDreamManaNear(self, 6.0f) <= 9) CEnemy__DropDreamMana(self);
                self->ignoreInterface = 0;
                self->ignoreActor = 0;
                self->ignoredActor = 0;
                CActor__StartAnimation(self, 0x100, 0, 0, 0);
                CEnemy__SetPhase(self, 1);
            }
            break;
        case 1:
            if (!(self->targetDistSq >= self->attackRangeSq) && !(Abs(self->goal.y - self->Pos().y) >= 3.0f)) {
                if (self->phasingState == kPhasingInvisible) {
                    Vec3f point(self->CActor::pos);
                    AddY(point, 0.8f);
                    SfxLoop__Stop(&self->loopSounds[0]);
                    CEnemy__StartPhasing(self, kPhasingOpaque);
                    ParticleEffect__Spawn("NMAnglerFadeIn", &point, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                    CEnemy__SetState(self, kEnemyStateSpecialA);
                } else {
                    CEnemy__SetState(self, kEnemyStateChase);
                }
            }
            break;
        case 2:
            break;
        }
    } else {
        switch (self->statePhase) {
        case 0:
            CActor__StartAnimation(self, 0x100, 0, 0, 0);
            CEnemy__SetPhase(self, 1);
            break;
        case 1:
            if (!(self->targetDistSq >= self->alertDistSq)) CEnemy__SetState(self, kEnemyStateAlert);
            break;
        case 2:
            break;
        }
    }
}

// Finds the spawner of a happy ball by the name in happySpawner. Returns 0 if it does not exist.
int CEnemy__FindHappySpawner(CEnemy* self)
{
    CActor* spawner = (CActor*)CActorMgr__FindSimpleByName(self->happySpawner);
    self->spawner = spawner;
    return spawner != 0;
}
}
