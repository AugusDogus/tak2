// The states of an enemy: the dispatcher, the start, the flight of a happy ball along a path, and waiting for the player.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/enemy.h"
#include "game/entity.h"
#include "game/events.h"
#include "game/level.h"
#include "game/world.h"

extern "C" {
extern S32 lbl_80407070;                // CProtagonist::pushHint
}

static inline int HasPath(const PathFollower& follower) { int r = 0; if (follower.path != 0) r = 1; return r; }
static inline void SetPathSpeed(CEnemy* enemy, float speed)
{
    enemy->CFloater::moveSpeed = speed;
    enemy->PathFollower_v16(speed);
    enemy->PathFollower_v15(speed);
}

static inline void SetAlertDist(CEnemy* enemy, float dist) { enemy->alertDist = dist; enemy->alertDistSq = dist * dist; }
static inline void SetAttackRange(CEnemy* enemy, float range) { enemy->attackRange = range; enemy->attackRangeSq = range * range; }

extern "C" {
// One step of the current state. In kPhaseStop nothing is left to do.
void CEnemy__UpdateState(CEnemy* self)
{
    if (self->statePhase == kPhaseStop) return;
    if (self->prevState == ENEMY_STATE_ON_FIRE) {
        if (self->state != ENEMY_STATE_DEAD && self->onGround != 0) self->envActiveLocked = 0;
        if (self->effects[0] != 0 && !(self->kind == ENEMY_HAPPY && self->state == ENEMY_STATE_DEAD)) {
            KillEmitter(self->effects[0]);
            self->effects[0] = 0;
        }
        if (self->loopSounds[0] != 0) SfxLoop__Stop(&self->loopSounds[0]);
    }
    CEnemy__UpdateTarget(self);
    switch (self->state) {
    case ENEMY_STATE_START:
        CEnemy__StateStart(self);
        break;
    case ENEMY_STATE_IDLE:
        CEnemy__StateIdle(self);
        break;
    case ENEMY_STATE_ALERT:
        CEnemy__UpdateAlert(self);
        break;
    case ENEMY_STATE_APPROACH:
        CEnemy__Approach(self);
        break;
    case ENEMY_STATE_NO_PLACE:
        CEnemy__NoGroupPlace(self);
        break;
    case ENEMY_STATE_HELP_PARTNER:
        CEnemy__HelpPartner(self);
        break;
    case ENEMY_STATE_BACK_AWAY:
        CEnemy__BackAway(self);
        break;
    case ENEMY_STATE_ATTACK:
        CEnemy__UpdateAttack(self);
        break;
    case ENEMY_STATE_AFTER_ATTACK:
        CEnemy__UpdateAfterAttack(self);
        break;
    case ENEMY_STATE_HURT:
        CEnemy__UpdateHurt(self);
        break;
    case ENEMY_STATE_DEAD:
        CEnemy__DyingState(self);
        break;
    case ENEMY_STATE_RESPAWN:
        CEnemy__StateRespawn(self);
        break;
    case ENEMY_STATE_CAST:
        CEnemy__StateShamanCast(self);
        break;
    case ENEMY_STATE_STUNNED:
    case ENEMY_STATE_BOLA_STUNNED:
        CEnemy__StateStunned(self);
        break;
    case ENEMY_STATE_GRAPPLED:
        CEnemy__StateGrapnel(self);
        break;
    case ENEMY_STATE_MERV:
        CEnemy__StateMerv(self);
        break;
    case ENEMY_STATE_BOUND:
        CEnemy__StateBolaBound(self);
        break;
    case ENEMY_STATE_SPECIAL:
    case ENEMY_STATE_SPECIAL_END:
        CEnemy__UpdateSpecial(self);
        break;
    case ENEMY_STATE_HOLD_BRIDGE:
        CEnemy__UpdateHoldBridge(self);
        break;
    case ENEMY_STATE_JUMP_TO_POINT:
        CEnemy__UpdateJumpToPoint(self);
        break;
    case ENEMY_STATE_RAMMED:
        CEnemy__StateRammed(self);
        break;
    case ENEMY_STATE_FOLLOW_PATH:
        CEnemy__StateFollowPath(self);
        break;
    case ENEMY_STATE_FROZEN:
        CEnemy__UpdateFreeze(self);
        break;
    case ENEMY_STATE_ATTACK_ACTOR:
        CEnemy__UpdateAttackActor(self);
        break;
    case ENEMY_STATE_ON_FIRE:
        CEnemy__StateOnFire(self);
        break;
    case ENEMY_STATE_FALL:
        CEnemy__StateFalling(self);
        break;
    case ENEMY_STATE_CATAPULT_DRIVER:
        CEnemy__StateInvulnerable(self);
        break;
    case ENEMY_STATE_CARRIED_OFF:
        self->stateLocked = 1;
        CEnemy__SetPhase(self, kPhaseStop);
        break;
    default:
        break;
    }
}

// ENEMY_STATE_FOLLOW_PATH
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
    case kPhaseStart: {
        CActor__StartAnimation(self, 0x200, 0, 0, 0);
        PathFollower& follower = *self;
        SetPathSpeed(self, 2.5f);
        self->followingPath = HasPath(follower);
        CEnemy__SetPhase(self, kPhaseRun);
        follower.reverseAtEnd = 0;
        follower.dropOnGround = 1;
        break;
    }
    case 1:
        if (self->atEndPoint != 0) {
            self->followingPath = 0;
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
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
            CEnemy__SetPhase(self, kPhaseStart);
            self->busy = 0;
        }
        return;
    }
    switch (self->statePhase) {
    case kPhaseStart:
        if (CEnemy__FindHappySpawner(self)) {
            CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | EVENT_SPAWN_GREMLIN, 0, self, self->spawner);
            CEnemy__SetPhase(self, kPhaseRun);
            self->busyUntil = gTime.prevTime + 5.0f;
            WaitForAnimation(self);
        } else {
            CActor__MarkForDeath(self, 0.0f);
        }
        break;
    case kPhaseRun: {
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
            CEnemy__SetPhase(self, kPhaseEnd);
            self->patrol = 0;
            CSimple__SetAngleX(self, 0.0f);
            CSimple__SetRotVelX(self, 0.0f);
            CSimple__SetAngleZ(self, 0.0f);
            CSimple__SetRotVelZ(self, 0.0f);
        }
        if (self->teleportPoints == 0 && self->partner != 0) {
            if (ts_GetVarInt(self->partner->ts, TS_THREAD_AI, "numGunkHit") < 0) {
                self->patrol = 0;
                CEnemy__SetState(self, ENEMY_STATE_DEAD);
            }
        }
        break;
    case 5:
        if (self->teleportPoints != 0) {
            self->home = self->CActor::pos;
            if (!(self->targetDistSq >= self->alertDistSq)) {
                self->partner = (CEnemy*)(CActor*)self->target;
                CEnemy__SetState(self, ENEMY_STATE_APPROACH);
            } else {
                CEnemy__SetState(self, ENEMY_STATE_IDLE);
            }
        } else if (self->partner != 0 && self->partner->actorType == ACTOR_POWERTOWER) {
            self->turnOn = 0;
            self->moveOn = 0;
            CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        } else {
            self->home = self->CActor::pos;
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
        }
        break;
    }
}

// Rammed by a catapult: grunts, shamans and imps die, stalkers, octopuses and spiders get up after 2 seconds, when they are
// on the ground.
void CEnemy__StateRammed(CEnemy* self)
{
    switch (self->statePhase) {
    case kPhaseStart:
        self->busyUntil = gTime.prevTime + 2.0f;
        switch (self->kind) {
        case ENEMY_STALKER:
            CActor__StartAnimation(self, 0x300, 1, 0, 0);
            CEnemy__SetPhase(self, kPhaseRun);
            break;
        case ENEMY_OCTOPUS:
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            CEnemy__SetPhase(self, kPhaseRun);
            break;
        case ENEMY_SPIDER:
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            CEnemy__SetPhase(self, kPhaseRun);
            break;
        case ENEMY_GRUNT:
            self->keepMoving = 0;
            CEnemy__SetState(self, ENEMY_STATE_DEAD);
            self->stateFlags |= ENEMY_BURST_NOW;
            break;
        case ENEMY_SHAMAN:
        case ENEMY_IMP:
            CEnemy__SetState(self, ENEMY_STATE_DEAD);
            break;
        }
        break;
    case kPhaseRun:
        if (gTime.prevTime > self->busyUntil && self->onGround != 0) {
            self->envActiveLocked = 0;
            self->keepMoving = 0;
            Vec3f still;
            ZeroVec(still);
            self->vel = still;
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
        }
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// The first state: collision, shadow and settings of the kind, then ENEMY_STATE_IDLE.
void CEnemy__StateStart(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case kPhaseStart:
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
                CEnemy__SetState(self, ENEMY_STATE_IDLE);
                WaitForAnimation(self);
                return;
            }
            break;
        case ENEMY_SHAMAN: {
            self->envActive = 1;
            self->envActiveLocked = 1;
            CSimple__UpdateCollisionMask(self);
            self->ranged = 1;
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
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
                Path* path = FindPath(GetPathManager(), "GM_WarriorSpawnPath", PathManager::kAllGroups);
                if (path != 0) {
                    self->PathFollower_v11(path);
                    CEnemy__SetState(self, ENEMY_STATE_FOLLOW_PATH);
                    return;
                }
            }
            break;
        case ENEMY_SPAWNER:
            CEnemy__SetBox(self, 0.9f, 1.0f, 0.9f, 0.7f);
            CSimple__AddShadow(self, 1.0f, 1.0f);
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
            return;
        case ENEMY_PUFFER: {
            Vec3f v;
            Vec3f unused;
            IgnoreActor(self, (CSimple*)(CActor*)self->target);
            self->includeMask = kLayer00000800.Plus(kLayer10000000);
            int zero = 0;
            // Swims off to a point 4 units away.
            float angle = RANDOM(0.0f, lbl_80406F6C);
            self->aimYaw = angle;
            float s = sinf(angle);
            float c = cosf(angle);
            v.x = s;
            SetZ(v, c);
            v = self->CActor::pos + v * 4.0f;
            SetY(v, 0.0f);
            CEnemy__TurnToward(self, v);
            CEnemy__SetPhase(self, kPhaseEnd);
            self->wantedSpeed = 0.0f;
            CEnemy__SetBox(self, 1.0f, 0.25f, 1.0f, -100.0f);
            self->holding = zero;
            if (CurrentAnim(self) == 0x400) {
                WaitForAnimation(self);
            } else if (CurrentAnim(self) == 0x900) {
                SetY(self->CActor::pos, CActor__GetGroundHeight(self) - 0.2f);
            }
            return;
        }
        case ENEMY_ANGLER:
            CProtagonist__DisableCollision(self);
            self->phasing = 1;
            self->phasingState = ENEMY_INVISIBLE;
            self->ts->alpha = 0.0f;
            CEnemy__SetBox(self, 1.0f, 1.0f, 1.0f, 0.7f);
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
            CSimple__AddShadow(self, 0.5f, 0.8f);
            return;
        case ENEMY_OCTOPUS: {
            CEnemy__SetBox(self, 0.9f, 0.5f, 0.9f, 0.84999996f);
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
            CSimple__AddShadow(self, 0.5f, 0.5f);
            Vec3f scale(0.0f, 0.0f, 0.0f);
            scale.Set(0.5f, 0.5f, 0.5f);
            CSimple__ScaleToTarget(self, &scale, 0.01f, 0.0f, 0);
            return;
        }
        case ENEMY_STALKER:
            self->phasing = 1;
            CEnemy__SetBox(self, 1.0f, 1.0f, 1.0f, -100.0f);
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
            return;
        case ENEMY_SPIDER:
            self->phasing = 1;
            self->phasingState = ENEMY_OPAQUE;
            CSimple__AddShadow(self, 0.5f, 0.8f);
            break;
        case ENEMY_SPIDER_ANG:
            CProtagonist__DisableCollision(self);
            self->phasing = 1;
            self->phasingState = ENEMY_INVISIBLE;
            self->ts->alpha = 0.0f;
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
            CEnemy__SetBox(self, 1.0f, 1.0f, 1.0f, 0.7f);
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
            return;
        case ENEMY_HAPPY:
            self->ranged = 1;
            self->gravity = 0.0f;
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
            return;
        }
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    case kPhaseEnd:
        if (self->kind != ENEMY_PUFFER) return;
        self->gravity = 0.0f;
        if (CurrentAnim(self) != 0x900) {
            AddY(self->CActor::pos, 2.0f);
            CActor__StartAnimation(self, 0x100, 0, 0, 0);
            CSimple__AddShadow(self, 0.7f, 0.7f);
        }
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    default:
        CEnemy__SetPhase(self, kPhaseStart);
        break;
    }
}

// ENEMY_STATE_IDLE. Every kind waits for the player to come within alertDist in its own way.
void CEnemy__StateIdle(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_SHAMAN: CEnemy__IdleShaman(self); break;
    case ENEMY_WARRIOR: CEnemy__IdleWarrior(self); break;
    case ENEMY_PUFFER: CEnemy__IdlePuffer(self); break;
    case ENEMY_OCTOPUS: CEnemy__IdleOctopus(self); break;
    case ENEMY_ANGLER: CEnemy__IdleAngler(self); break;
    case ENEMY_SPIDER: CEnemy__IdleSpider(self); break;
    case ENEMY_SPIDER_ANG: CEnemy__IdleSpiderAngler(self); break;
    case ENEMY_HAPPY: CEnemy__IdleHappy(self); break;
    case ENEMY_GRUNT: CEnemy__IdleGrunt(self); break;
    case ENEMY_IMP: CEnemy__IdleImp(self); break;
    case ENEMY_STALKER: CEnemy__IdleStalker(self); break;
    case ENEMY_SPAWNER: CEnemy__IdleSpawner(self); break;
    default:
        if (self->idleBehavior == 0) {
            switch (self->statePhase) {
            case kPhaseStart:
                CEnemy__PlayIdleAnimation(self, 0);
                CEnemy__SetPhase(self, kPhaseRun);
                break;
            case kPhaseRun:
                if (self->alertType == 0 && self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, ENEMY_STATE_ALERT);
                break;
            }
        }
        break;
    }
}

// The next four are the same but for the animations: stand (kPhaseRun), and with bWander set, walk about (phase 3). The script
// of the animations decides when to walk and when to stand again; at an obstacle or a drop the enemy stops.
void CEnemy__IdleGrunt(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case kPhaseStart:
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) CEnemy__Wander(self);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, ENEMY_STATE_ALERT);
        else if (CurrentAnim(self) == 0x1B01) CEnemy__SetPhase(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            CEnemy__SetState(self, ENEMY_STATE_ALERT);
        } else if (CurrentAnim(self) == 0x1B02) {
            CEnemy__SetPhase(self, kPhaseStart);
        } else if (CActor__IsWayAheadBlocked(self, self->settingSpeed) != 0) {
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, kPhaseStart);
            CActor__StartAnimation(self, 0x800, 1, 0, 0);
            WaitForAnimation(self);
        }
        break;
    }
}

void CEnemy__IdleImp(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case kPhaseStart:
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) CEnemy__Wander(self);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, ENEMY_STATE_ALERT);
        else if (CurrentAnim(self) == 0x1001) CEnemy__SetPhase(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            CEnemy__SetState(self, ENEMY_STATE_ALERT);
        } else if (CurrentAnim(self) == 0x1002) {
            CEnemy__SetPhase(self, kPhaseStart);
        } else if (CActor__IsWayAheadBlocked(self, self->settingSpeed) != 0) {
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, kPhaseStart);
            CActor__StartAnimation(self, 0x300, 1, 0, 0);
            WaitForAnimation(self);
        }
        break;
    }
}

void CEnemy__IdleStalker(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->phasingState != ENEMY_OPAQUE) CEnemy__StartPhasing(self, ENEMY_OPAQUE);
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) CEnemy__Wander(self);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, ENEMY_STATE_ALERT);
        else if (CurrentAnim(self) == 0xD01) CEnemy__SetPhase(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            CEnemy__SetState(self, ENEMY_STATE_ALERT);
        } else if (CurrentAnim(self) == 0xD02) {
            CEnemy__SetPhase(self, kPhaseStart);
        } else if (CActor__IsWayAheadBlocked(self, self->settingSpeed) != 0) {
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, kPhaseStart);
            CActor__StartAnimation(self, 0xA00, 1, 0, 0);
            WaitForAnimation(self);
        }
        break;
    }
}

void CEnemy__IdleSpawner(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->flightStarted = 0;
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) CEnemy__Wander(self);
        CEnemy__SetBox(self, 0.9f, 1.0f, 0.9f, 0.55f);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (!(self->targetDistSq >= self->alertDistSq)) CEnemy__SetState(self, ENEMY_STATE_ALERT);
        else if (CurrentAnim(self) == 0x101) CEnemy__SetPhase(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            self->moveOn = 0;
            self->wantedSpeed = 0.0f;
            CEnemy__SetState(self, ENEMY_STATE_ALERT);
        } else if (CurrentAnim(self) == 0x102) {
            CEnemy__SetPhase(self, kPhaseStart);
        } else if (CActor__IsWayAheadBlocked(self, self->settingSpeed + 0.2f) != 0) {
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, kPhaseStart);
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            WaitForAnimation(self);
        }
        break;
    }
}

// A warrior of a group collects up to three grunts (helpers, counted by gunkHits) while teleportPoints is set: it calls an
// idle one within 10 units. It throws all of them away when one has left ENEMY_STATE_SPECIAL and ENEMY_STATE_SPECIAL_END.
void CEnemy__IdleWarrior(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->teleportPoints = 0;
        CEnemy__StopClubTrail(self);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->teleportPoints != 0 && self->group != 0) {
            if (self->gunkHits != 0) {
                int stray = 0;
                for (int i = 0; i < self->gunkHits; i++) {
                    if (State(self->helpers[i]) != ENEMY_STATE_SPECIAL && State(self->helpers[i]) != ENEMY_STATE_SPECIAL_END) stray = 1;
                }
                if (stray) {
                    while (self->gunkHits > 0) CEnemy__ThrowHelper(self);
                }
            }
            if (self->gunkHits <= 2) {
                CEnemy* grunt = EnemyGroup__PickRandomOfKind(self->group, ENEMY_GRUNT);
                if (grunt != 0 && grunt->state == ENEMY_STATE_IDLE) {
                    if (!(LenSq(self->Pos() - grunt->Pos()) >= 100.0f)) {
                        self->partner = grunt;
                        CEnemy__SetState(grunt, ENEMY_STATE_SPECIAL);
                        CEnemy__SetPartner(grunt, self);
                        CEnemy__SetState(self, ENEMY_STATE_SPECIAL);
                    }
                    break;
                }
            }
        }
        if (!(self->targetDistSq >= self->alertDistSq)) CEnemy__SetState(self, ENEMY_STATE_ALERT);
        break;
    case kPhaseStop:
        break;
    }
}

// An invisible angler waits at the current named point, with dream mana around it as a bait, and appears when the player is
// within attackRange and at most 3 units higher or lower.
void CEnemy__IdleAngler(CEnemy* self)
{
    if (self->busy != 0) return;
    if (self->phasingState != ENEMY_OPAQUE) {
        switch (self->statePhase) {
        case kPhaseStart:
            if (self->phasingState == ENEMY_INVISIBLE) {
                SfxLoop__Stop(&self->loopSounds[0]);
                PlaySoundOn("angler_glow_loop", self, &self->loopSounds[0]);
                if (self->teleportPoints != 0) {
                    CEnemy__TurnToward(self, *self->namedPoints[self->namedPoint]);
                    self->CActor::pos = self->aim;
                    CActor__PlaceOnGround(self, 0.0f);
                }
                if (CActor__CountDreamManaNear(self, 6.0f) <= 9) CEnemy__DropDreamMana(self);
                self->ignoreInterface = 0;
                self->ignoreActor = 0;
                self->ignoredActor = 0;
                CActor__StartAnimation(self, 0x100, 0, 0, 0);
                CEnemy__SetPhase(self, kPhaseRun);
            }
            break;
        case kPhaseRun:
            if (!(self->targetDistSq >= self->attackRangeSq) && !(Abs(self->goal.y - self->Pos().y) >= 3.0f)) {
                if (self->phasingState == ENEMY_INVISIBLE) {
                    Vec3f point(self->CActor::pos);
                    AddY(point, 0.8f);
                    SfxLoop__Stop(&self->loopSounds[0]);
                    CEnemy__StartPhasing(self, ENEMY_OPAQUE);
                    SpawnEffect("NMAnglerFadeIn", &point);
                    CEnemy__SetState(self, ENEMY_STATE_SPECIAL);
                } else {
                    CEnemy__SetState(self, ENEMY_STATE_APPROACH);
                }
            }
            break;
        case kPhaseStop:
            break;
        }
    } else {
        switch (self->statePhase) {
        case kPhaseStart:
            CActor__StartAnimation(self, 0x100, 0, 0, 0);
            CEnemy__SetPhase(self, kPhaseRun);
            break;
        case kPhaseRun:
            if (!(self->targetDistSq >= self->alertDistSq)) CEnemy__SetState(self, ENEMY_STATE_ALERT);
            break;
        case kPhaseStop:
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
