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
int PlayLoop(const char* name, CActor* actor, S32* handle) asm("fn_801C0BA4");

void CEnemy_SetState(CEnemy* self, int state);
void fn_800B6808(CEnemy* self, int phase);
void fn_800B6830(CEnemy* self, CEnemy* partner);
void fn_800B6A34(CEnemy* self, int phasing);
void fn_800B86BC(CEnemy* self);
void fn_800B86F8(CEnemy* self);
void fn_800B87F8(CEnemy* self);
void fn_800B8B74(CEnemy* self);
void fn_800B8D04(CEnemy* self);
void fn_800B9568(CEnemy* self);
void fn_800B9708(CEnemy* self);
void fn_800B98A4(CEnemy* self);
void fn_800B9A40(CEnemy* self);
void fn_800B9BF4(CEnemy* self);
void fn_800B9DE8(CEnemy* self);
void fn_800B9FE4(CEnemy* self);
int fn_800BA260(CEnemy* self);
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
void fn_800B83D0(CEnemy* self)
{
    char* p = (char*)self;
    if (self->statePhase == 2) return;
    if (self->prevState == kEnemyStateOnFire) {
        if (self->state != kEnemyStateDying && self->onGround != 0) self->envActiveLocked = 0;
        if (self->effects[0] != 0 && !(self->kind == ENEMY_HAPPY && self->state == kEnemyStateDying)) {
            ParticleEmitter_Kill((void*)self->effects[0]);
            self->effects[0] = 0;
        }
        if (self->loopSounds[0] != 0) SfxLoop_Stop(&self->loopSounds[0]);
    }
    fn_800B557C(self);
    switch (self->state) {
    case kEnemyStateStart:
        fn_800B8D04(self);
        break;
    case kEnemyStateIdle:
        fn_800B9568(self);
        break;
    case kEnemyStateAlert:
        fn_800BB200(p);
        break;
    case kEnemyStateChase:
        fn_800BCB3C(p);
        break;
    case kEnemyStateUnk8:
        fn_800BF8B8(p);
        break;
    case kEnemyStateHelp:
        fn_800BF8DC(p);
        break;
    case kEnemyStateBackAway:
        fn_800BF934(p);
        break;
    case kEnemyStateAttack:
        fn_800C018C(p);
        break;
    case kEnemyStateRecover:
        fn_800C1BE0(p);
        break;
    case kEnemyStateHurt:
        fn_800C1FAC(p);
        break;
    case kEnemyStateDying:
        fn_800C5FA4(p);
        break;
    case kEnemyStateRespawn:
        fn_800C8F94(p);
        break;
    case kEnemyStateCast:
        fn_800C9640(p);
        break;
    case kEnemyStateStunned:
    case kEnemyStateBolaStunned:
        fn_800C98EC(p);
        break;
    case kEnemyStateGrappled:
        fn_800CA758(p);
        break;
    case kEnemyStateMerv:
        fn_800CAAE4(p);
        break;
    case kEnemyStateBound:
        fn_800CAE1C(p);
        break;
    case kEnemyStateSpecialA:
    case kEnemyStateSpecialB:
        fn_800CB088(p);
        break;
    case kEnemyStateHoldBridge:
        fn_800CD408(p);
        break;
    case kEnemyStateJumpToPoint:
        fn_800CD45C(p);
        break;
    case kEnemyStateRammed:
        fn_800B8B74(self);
        break;
    case kEnemyStateFollowPath:
        fn_800B86BC(self);
        break;
    case kEnemyStateFrozen:
        fn_800CD6BC(p);
        break;
    case kEnemyStateAttackActor:
        fn_800CD780(p);
        break;
    case kEnemyStateOnFire:
        fn_800CDEB0(p);
        break;
    case kEnemyStateFall:
        fn_800D07BC(p);
        break;
    case kEnemyStateCatapultDriver:
        fn_800D0880(p);
        break;
    case kEnemyStateGrabbed:
        self->stateLocked = 1;
        fn_800B6808(self, 2);
        break;
    default:
        break;
    }
}

// kEnemyStateFollowPath
void fn_800B86BC(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_HAPPY:
        fn_800B87F8(self);
        break;
    case ENEMY_WARRIOR:
        fn_800B86F8(self);
        break;
    }
}

// A warrior walks to the end of its path.
void fn_800B86F8(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0: {
        CActor_StartAnimation(self, 0x200, 0, 0, 0);
        PathFollower& follower = *self;
        SetPathSpeed(self, 2.5f);
        self->followingPath = HasPath(follower);
        fn_800B6808(self, 1);
        follower.reverseAtEnd = 0;
        follower.dropOnGround = 1;
        break;
    }
    case 1:
        if (self->atEndPoint != 0) {
            self->followingPath = 0;
            CEnemy_SetState(self, kEnemyStateIdle);
        }
        break;
    case 2:
        break;
    }
}

// A happy ball floats along its path. It calls its spawner every 5 seconds until EVENT_ACTIVATE ends the waiting. A ball with
// teleportPoints (its level setting is bHappyAttacks) then chases the player. One without attacks the power tower that is
// its partner, and dies on the way if the variable numGunkHit of the tower's script becomes negative.
void fn_800B87F8(CEnemy* self)
{
    if (self->busy != 0) {
        if (!(self->busyUntil >= gTime.prevTime)) {
            fn_800B6808(self, 0);
            self->busy = 0;
        }
        return;
    }
    switch (self->statePhase) {
    case 0:
        if (fn_800BA260(self)) {
            CEventDispatcher_SendTo(&gEvents, EVENT_TO_ACTORS | EVENT_SPAWN_GREMLIN, 0, self, (void*)self->unk_820);
            fn_800B6808(self, 1);
            self->busyUntil = gTime.prevTime + 5.0f;
            self->busy = 1;
            self->busySince = gTime.prevTime;
        } else {
            CActor_MarkForDeath(self, 0.0f);
        }
        break;
    case 1: {
        self->envActiveLocked = 0;
        self->Actor_v11(0);
        PathFollower& follower = *self;
        SetPathSpeed(self, 3.0f);
        self->followingPath = HasPath(follower);
        follower.orientYAngleOnly = 1;
        fn_800B6808(self, 3);
        follower.reverseAtEnd = 0;
        follower.dropOnGround = 0;
        SfxLoop_Stop(&self->loopSounds[0]);
        Sfx_Play3D("happy_floating_loop", self, 1.0f, 0.0f, &self->loopSounds[0]);
        break;
    }
    case 3:
        if (self->atEndPoint != 0) {
            self->vel = Vec3f(0.0f, 0.0f, 0.0f);
            self->moveOn = 0;
            self->turnOn = 0;
            self->followingPath = 0;
            fn_800B6808(self, 5);
            self->patrol = 0;
            fn_80205600(self, 0.0f);
            fn_8020669C(self, 0.0f);
            fn_80205704(self, 0.0f);
            fn_80206714(self, 0.0f);
        }
        if (self->teleportPoints == 0 && self->partner != 0) {
            if (ts_GetVarInt(self->partner->ts, TS_THREAD_AI, "numGunkHit") < 0) {
                self->patrol = 0;
                CEnemy_SetState(self, kEnemyStateDying);
            }
        }
        break;
    case 5:
        if (self->teleportPoints != 0) {
            self->home = self->CActor::pos;
            if (!(self->targetDistSq >= self->alertDistSq)) {
                self->partner = (CEnemy*)(void*)self->target;
                CEnemy_SetState(self, kEnemyStateChase);
            } else {
                CEnemy_SetState(self, kEnemyStateIdle);
            }
        } else if (self->partner != 0 && self->partner->actorType == ACTOR_POWERTOWER) {
            self->turnOn = 0;
            self->moveOn = 0;
            CEnemy_SetState(self, kEnemyStateAttack);
        } else {
            self->home = self->CActor::pos;
            CEnemy_SetState(self, kEnemyStateIdle);
        }
        break;
    }
}

// Rammed by a catapult: grunts, shamans and imps die, stalkers, octopuses and spiders get up after 2 seconds, when they are
// on the ground.
void fn_800B8B74(CEnemy* self)
{
    switch (self->statePhase) {
    case 0:
        self->busyUntil = gTime.prevTime + 2.0f;
        switch (self->kind) {
        case ENEMY_STALKER:
            CActor_StartAnimation(self, 0x300, 1, 0, 0);
            fn_800B6808(self, 1);
            break;
        case ENEMY_OCTOPUS:
            CActor_StartAnimation(self, 0x600, 1, 0, 0);
            fn_800B6808(self, 1);
            break;
        case ENEMY_SPIDER:
            CActor_StartAnimation(self, 0x600, 1, 0, 0);
            fn_800B6808(self, 1);
            break;
        case ENEMY_GRUNT:
            self->unk_AC4 = 0;
            CEnemy_SetState(self, kEnemyStateDying);
            self->stateFlags |= 2;
            break;
        case ENEMY_SHAMAN:
        case ENEMY_IMP:
            CEnemy_SetState(self, kEnemyStateDying);
            break;
        }
        break;
    case 1:
        if (gTime.prevTime > self->busyUntil && self->onGround != 0) {
            self->envActiveLocked = 0;
            self->unk_AC4 = 0;
            Vec3f still;
            ZeroVec(still);
            self->vel = still;
            CEnemy_SetState(self, kEnemyStateIdle);
        }
        break;
    case 5:
        CEnemy_SetState(self, kEnemyStateIdle);
        break;
    }
}

// The first state: collision, shadow and settings of the kind, then kEnemyStateIdle.
void fn_800B8D04(CEnemy* self)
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
            fn_8020B538(self, 0.5f, 0.8f);
            break;
        case ENEMY_GRUNT:
            fn_800D0D74(self, 0);
            fn_800D7AF4(self, 0.5f, 0.8f, 0.5f, 0.7f);
            fn_8020B538(self, 0.5f, 0.8f);
            if (self->unk_864 != 0) {
                CMover_MoveForward(self, 2.5f);
                CActor_StartAnimation(self, 0x1600, 0, 0, 0);
                CEnemy_SetState(self, kEnemyStateIdle);
                self->busy = 1;
                self->busySince = gTime.prevTime;
                return;
            }
            break;
        case ENEMY_SHAMAN: {
            self->envActive = 1;
            self->envActiveLocked = 1;
            CSimple_UpdateCollisionMask(self);
            self->ranged = 1;
            CEnemy_SetState(self, kEnemyStateIdle);
            Vec3f unused(0.0f, 0.0f, 0.0f);
            fn_800D7AF4(self, 0.65f, 1.0f, 0.65f, 0.7f);
            if (self->startInactive != 0) return;
            fn_800D0D74(self, 0);
            fn_8020B538(self, 0.5f, 0.8f);
            return;
        }
        case ENEMY_WARRIOR:
            if (gWorld->setup->level == LEVEL_ARENA) self->pushHint = lbl_80407070;
            fn_8025145C(self, 9);
            fn_80251500(self, "thighright");
            fn_80251500(self, "thighleft");
            fn_80251500(self, "bicepright");
            fn_80251500(self, "handright");
            fn_80251500(self, "bicepleft");
            fn_80251500(self, "handleft");
            fn_80251500(self, "head");
            fn_80251500(self, "spine1");
            fn_80251500(self, "club3");
            fn_80251C28(self);
            {
                Vec3f scale(0.5f, 0.5f, 0.5f);
                fn_80251C44(self, "head", &scale);
            }
            {
                Vec3f scale(0.25f, 0.25f, 0.25f);
                fn_80251C44(self, "club3", &scale);
            }
            self->Protagonist_v37(1);
            fn_8020B538(self, 1.5f, 1.5f);
            SetAlertDist(self, 15.0f);
            SetAttackRange(self, 7.0f);
            if (self->unk_864 != 0) {
                Path* path = FindPath(GetPathManager(), "GM_WarriorSpawnPath", -1);
                if (path != 0) {
                    self->PathFollower_v11(path);
                    CEnemy_SetState(self, kEnemyStateFollowPath);
                    return;
                }
            }
            break;
        case ENEMY_SPAWNER:
            fn_800D7AF4(self, 0.9f, 1.0f, 0.9f, 0.7f);
            fn_8020B538(self, 1.0f, 1.0f);
            CEnemy_SetState(self, kEnemyStateIdle);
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
                CEnemy_TurnToward(self, &point);
            }
            fn_800B6808(self, 5);
            self->wantedSpeed = 0.0f;
            fn_800D7AF4(self, 1.0f, 0.25f, 1.0f, -100.0f);
            self->holding = zero;
            if (CurrentAnim(self) == 0x400) {
                self->busy = 1;
                self->busySince = gTime.prevTime;
            } else if (CurrentAnim(self) == 0x900) {
                SetY(self->CActor::pos, fn_800D4478(self) - 0.2f);
            }
            return;
        }
        case ENEMY_ANGLER:
            fn_80252418(self);
            self->phasing = 1;
            self->phasingState = kPhasingInvisible;
            self->ts->alpha = 0.0f;
            fn_800D7AF4(self, 1.0f, 1.0f, 1.0f, 0.7f);
            CEnemy_SetState(self, kEnemyStateIdle);
            fn_8020B538(self, 0.5f, 0.8f);
            return;
        case ENEMY_OCTOPUS: {
            fn_800D7AF4(self, 0.9f, 0.5f, 0.9f, 0.84999996f);
            CEnemy_SetState(self, kEnemyStateIdle);
            fn_8020B538(self, 0.5f, 0.5f);
            Vec3f scale(0.0f, 0.0f, 0.0f);
            scale.Set(0.5f, 0.5f, 0.5f);
            fn_80206B40(self, &scale, 0.01f, 0.0f, 0);
            return;
        }
        case ENEMY_STALKER:
            self->phasing = 1;
            fn_800D7AF4(self, 1.0f, 1.0f, 1.0f, -100.0f);
            CEnemy_SetState(self, kEnemyStateIdle);
            return;
        case ENEMY_SPIDER:
            self->phasing = 1;
            self->phasingState = kPhasingOpaque;
            fn_8020B538(self, 0.5f, 0.8f);
            break;
        case ENEMY_SPIDER_ANG:
            fn_80252418(self);
            self->phasing = 1;
            self->phasingState = kPhasingInvisible;
            self->ts->alpha = 0.0f;
            CEnemy_SetState(self, kEnemyStateIdle);
            fn_800D7AF4(self, 1.0f, 1.0f, 1.0f, 0.7f);
            CEnemy_SetState(self, kEnemyStateIdle);
            return;
        case ENEMY_HAPPY:
            self->ranged = 1;
            self->gravity = 0.0f;
            CEnemy_SetState(self, kEnemyStateIdle);
            return;
        }
        CEnemy_SetState(self, kEnemyStateIdle);
        break;
    case 5:
        if (self->kind != ENEMY_PUFFER) return;
        self->gravity = 0.0f;
        if (CurrentAnim(self) != 0x900) {
            AddY(self->CActor::pos, 2.0f);
            CActor_StartAnimation(self, 0x100, 0, 0, 0);
            fn_8020B538(self, 0.7f, 0.7f);
        }
        CEnemy_SetState(self, kEnemyStateIdle);
        break;
    default:
        fn_800B6808(self, 0);
        break;
    }
}

// kEnemyStateIdle. Every kind waits for the player to come within alertDist in its own way.
void fn_800B9568(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_SHAMAN: fn_800BAD50((char*)self); break;
    case ENEMY_WARRIOR: fn_800B9DE8(self); break;
    case ENEMY_PUFFER: fn_800BAF70((char*)self); break;
    case ENEMY_OCTOPUS: fn_800BAB20((char*)self); break;
    case ENEMY_ANGLER: fn_800B9FE4(self); break;
    case ENEMY_SPIDER: fn_800BAA84((char*)self); break;
    case ENEMY_SPIDER_ANG: fn_800BA818((char*)self); break;
    case ENEMY_HAPPY: fn_800BA2A8((char*)self); break;
    case ENEMY_GRUNT: fn_800B9708(self); break;
    case ENEMY_IMP: fn_800B98A4(self); break;
    case ENEMY_STALKER: fn_800B9A40(self); break;
    case ENEMY_SPAWNER: fn_800B9BF4(self); break;
    default:
        if (self->idleBehavior == 0) {
            switch (self->statePhase) {
            case 0:
                fn_800B57A8((char*)self, 0);
                fn_800B6808(self, 1);
                break;
            case 1:
                if (self->alertType == 0 && self->targetDistSq < self->alertDistSq) CEnemy_SetState(self, kEnemyStateAlert);
                break;
            }
        }
        break;
    }
}

// The next four are the same but for the animations: stand (phase 1), and with bWander set, walk about (phase 3). The script
// of the animations decides when to walk and when to stand again; at an obstacle or a drop the enemy stops.
void fn_800B9708(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0:
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) fn_800D6B70(self);
        CActor_StartAnimation(self, 0x100, 1, 0, 0);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (self->targetDistSq < self->alertDistSq) CEnemy_SetState(self, kEnemyStateAlert);
        else if (CurrentAnim(self) == 0x1B01) fn_800B6808(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            CEnemy_SetState(self, kEnemyStateAlert);
        } else if (CurrentAnim(self) == 0x1B02) {
            fn_800B6808(self, 0);
        } else if (fn_800D5BC8(self, self->settingSpeed) != 0) {
            self->moveOn = 0;
            CMover_MoveForward(self, 0.0f);
            fn_800B6808(self, 0);
            CActor_StartAnimation(self, 0x800, 1, 0, 0);
            self->busy = 1;
            self->busySince = gTime.prevTime;
        }
        break;
    }
}

void fn_800B98A4(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0:
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) fn_800D6B70(self);
        CActor_StartAnimation(self, 0x100, 1, 0, 0);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (self->targetDistSq < self->alertDistSq) CEnemy_SetState(self, kEnemyStateAlert);
        else if (CurrentAnim(self) == 0x1001) fn_800B6808(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            CEnemy_SetState(self, kEnemyStateAlert);
        } else if (CurrentAnim(self) == 0x1002) {
            fn_800B6808(self, 0);
        } else if (fn_800D5BC8(self, self->settingSpeed) != 0) {
            self->moveOn = 0;
            CMover_MoveForward(self, 0.0f);
            fn_800B6808(self, 0);
            CActor_StartAnimation(self, 0x300, 1, 0, 0);
            self->busy = 1;
            self->busySince = gTime.prevTime;
        }
        break;
    }
}

void fn_800B9A40(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0:
        if (self->phasingState != kPhasingOpaque) fn_800B6A34(self, kPhasingOpaque);
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) fn_800D6B70(self);
        CActor_StartAnimation(self, 0x100, 1, 0, 0);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (self->targetDistSq < self->alertDistSq) CEnemy_SetState(self, kEnemyStateAlert);
        else if (CurrentAnim(self) == 0xD01) fn_800B6808(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            CEnemy_SetState(self, kEnemyStateAlert);
        } else if (CurrentAnim(self) == 0xD02) {
            fn_800B6808(self, 0);
        } else if (fn_800D5BC8(self, self->settingSpeed) != 0) {
            self->moveOn = 0;
            CMover_MoveForward(self, 0.0f);
            fn_800B6808(self, 0);
            CActor_StartAnimation(self, 0xA00, 1, 0, 0);
            self->busy = 1;
            self->busySince = gTime.prevTime;
        }
        break;
    }
}

void fn_800B9BF4(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0:
        self->unk_7E4 = 0;
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander != 0) fn_800D6B70(self);
        fn_800D7AF4(self, 0.9f, 1.0f, 0.9f, 0.55f);
        CActor_StartAnimation(self, 0x100, 1, 0, 0);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (!(self->targetDistSq >= self->alertDistSq)) CEnemy_SetState(self, kEnemyStateAlert);
        else if (CurrentAnim(self) == 0x101) fn_800B6808(self, 3);
        break;
    case 3:
        if (!(self->targetDistSq >= self->alertDistSq)) {
            self->moveOn = 0;
            self->wantedSpeed = 0.0f;
            CEnemy_SetState(self, kEnemyStateAlert);
        } else if (CurrentAnim(self) == 0x102) {
            fn_800B6808(self, 0);
        } else if (fn_800D5BC8(self, self->settingSpeed + 0.2f) != 0) {
            self->moveOn = 0;
            CMover_MoveForward(self, 0.0f);
            fn_800B6808(self, 0);
            CActor_StartAnimation(self, 0x600, 1, 0, 0);
            self->busy = 1;
            self->busySince = gTime.prevTime;
        }
        break;
    }
}

// A warrior of a group collects up to three grunts (helpers, counted by gunkHits) while teleportPoints is set: it calls an
// idle one within 10 units. It throws all of them away when one has left kEnemyStateSpecialA and kEnemyStateSpecialB.
void fn_800B9DE8(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case 0:
        self->teleportPoints = 0;
        fn_800B5F04(self);
        CActor_StartAnimation(self, 0x100, 1, 0, 0);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (self->teleportPoints != 0 && self->group != 0) {
            if (self->gunkHits != 0) {
                int stray = 0;
                for (int i = 0; i < self->gunkHits; i++) {
                    if (!HasState(self->helpers[i], kEnemyStateSpecialA) && !HasState(self->helpers[i], kEnemyStateSpecialB)) stray = 1;
                }
                if (stray) {
                    while (self->gunkHits > 0) fn_800D3024(self);
                }
            }
            if (self->gunkHits <= 2) {
                CEnemy* grunt = (CEnemy*)(void*)fn_800DA7AC((char*)(void*)self->group, ENEMY_GRUNT);
                if (grunt != 0 && grunt->state == kEnemyStateIdle) {
                    if (!(LenSq(self->Pos() - grunt->Pos()) >= 100.0f)) {
                        self->partner = grunt;
                        CEnemy_SetState(grunt, kEnemyStateSpecialA);
                        fn_800B6830(grunt, self);
                        CEnemy_SetState(self, kEnemyStateSpecialA);
                    }
                    break;
                }
            }
        }
        if (!(self->targetDistSq >= self->alertDistSq)) CEnemy_SetState(self, kEnemyStateAlert);
        break;
    case 2:
        break;
    }
}

// An invisible angler waits at the current named point, with dream mana around it as a bait, and appears when the player is
// within attackRange and at most 3 units higher or lower.
void fn_800B9FE4(CEnemy* self)
{
    if (self->busy != 0) return;
    if (self->phasingState != kPhasingOpaque) {
        switch (self->statePhase) {
        case 0:
            if (self->phasingState == kPhasingInvisible) {
                SfxLoop_Stop(&self->loopSounds[0]);
                PlayLoop("angler_glow_loop", self, &self->loopSounds[0]);
                if (self->teleportPoints != 0) {
                    Vec3f point;
                    point = *self->namedPoints[self->namedPoint];
                    CEnemy_TurnToward(self, &point);
                    self->CActor::pos = self->aim;
                    fn_801E8C54(self, 0.0f);
                }
                if (fn_800D43A8(self, 6.0f) <= 9) fn_800D34A0(self);
                self->ignoreInterface = 0;
                self->ignoreActor = 0;
                self->ignoredActor = 0;
                CActor_StartAnimation(self, 0x100, 0, 0, 0);
                fn_800B6808(self, 1);
            }
            break;
        case 1:
            if (!(self->targetDistSq >= self->attackRangeSq) && !(Abs(self->goal.y - self->Pos().y) >= 3.0f)) {
                if (self->phasingState == kPhasingInvisible) {
                    Vec3f point(self->CActor::pos);
                    AddY(point, 0.8f);
                    SfxLoop_Stop(&self->loopSounds[0]);
                    fn_800B6A34(self, kPhasingOpaque);
                    ParticleEffect_Spawn("NMAnglerFadeIn", &point, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                    CEnemy_SetState(self, kEnemyStateSpecialA);
                } else {
                    CEnemy_SetState(self, kEnemyStateChase);
                }
            }
            break;
        case 2:
            break;
        }
    } else {
        switch (self->statePhase) {
        case 0:
            CActor_StartAnimation(self, 0x100, 0, 0, 0);
            fn_800B6808(self, 1);
            break;
        case 1:
            if (!(self->targetDistSq >= self->alertDistSq)) CEnemy_SetState(self, kEnemyStateAlert);
            break;
        case 2:
            break;
        }
    }
}

// Finds the spawner of a happy ball by the name in happySpawner. Returns 0 if it does not exist.
int fn_800BA260(CEnemy* self)
{
    int spawner = (int)fn_801D5A28(self->happySpawner);
    self->unk_820 = spawner;
    return spawner != 0;
}
}
