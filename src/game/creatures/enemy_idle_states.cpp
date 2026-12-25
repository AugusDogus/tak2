// State "idle" of six kinds of enemies: happy, angler spider, spider, octopus, shaman and puffer.
#define OWNS_800BA2A8
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/path.h"
#include "game/script.h"

// CEnemy::state, the ones used here.
enum {
    kStateIdle = 1,
    kStateAlert = 2,
    kStateAttack = 3,
    kStateDying = 5,
    kStateApproach = 7,
    kStateBackAway = 9,
    kStateHelpPartner = 10,
    kStateSpecialAttack = 16,   // shots at the avatar from where it stands
    kStateSeekTower = 21        // a happy on its way to a power tower
};

// CEnemy::phasingState
enum { kPhasingInvisible = 4 };

extern "C" {
extern S32 lbl_80405F88;                // random seed

void TurnToward(CEnemy* self, Vec3f point) asm("CEnemy__TurnToward");
PathManager* GetPathManager() asm("GetPathMgr");
Path* FindPath(PathManager* paths, const char* name, int) asm("PathManager__FindPath");
}

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, lo, hi)
static inline int CurrentAnim(const CEnemy* self) { return self->ts->threads[TS_THREAD_ANIM]->label; }
static inline int ToBool(int v) { int r = 0; if (v) r = 1; return r; }
static inline int HasGuise(const AvatarInventory* inventory) { int r = 1; if (inventory->guise == 0) r = 0; return r; }

// Happy: flies along its patrol path or wanders around a point, and looks for something to attack.
extern "C" void CEnemy__IdleHappy(CEnemy* self)
{
    Vec3f d;
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        if (!CEnemy__FindHappySpawner(self) && self->prevState == 0) CActor__MarkForDeath(self, 0.0f);
        CActor__StartAnimation(self, 0x100, 0, 0, 0);
        if (self->patrol && self->prevState != kStateSeekTower) {
            self->moveOn = 0;
            self->turnOn = 0;
            Path* path = FindPath(GetPathManager(), self->patrolPath, -1);
            if (path) {
                self->PathFollower_v11(path);
                self->PathFollower_v12(0.0f);
                self->Actor_v11(1);
                CEnemy__SetPhase(self, 3);
                return;
            }
        }
        self->Actor_v11(0);
        CEnemy__SetPhase(self, 1);
        self->effectPos = self->CActor::pos;
        if (self->prevState == kStateSeekTower) self->effectPos = self->CActor::pos;
        else self->effectPos = self->home;
        TurnToward(self, self->effectPos);
        self->busyUntil = gTime.prevTime + 5.0f;
        break;
    case 3:     // on the path
        if (!CEnemy__FindPowerTower(self) || self->teleportPoints) CEnemy__SetState(self, kStateSeekTower);
        break;
    case 1: {   // wanders around effectPos
        const Vec3f& pos = self->CActor::pos;
        if (LenSq(pos - self->aim) < 1.5f) {
            d.Set(0.0f, 0.0f, 0.0f);
            d.x = RANDOM(-1.5f, 1.5f);
            SetY(d, RANDOM(-1.5f, 1.5f));
            SetZ(d, RANDOM(-1.5f, 1.5f));
            d = d + self->effectPos;
            TurnToward(self, d);
        } else {
            d = self->aim - pos;
            Normalize(d);
            self->vel = d;
            CSimple__RotateToYAngle(self, self->aimYaw, 1.0f, 0.0f);
        }
        if (self->teleportPoints) {     // for a happy: it attacks
            if (self->targetDistSq < self->alertDistSq) {
                self->partner = (CEnemy*)self->target;
                CEnemy__SetPhase(self, 5);
            }
        } else if (gTime.prevTime > self->busyUntil) {
            self->busyUntil = gTime.prevTime + 5.0f;
            if (CEnemy__FindCircuitGunk(self)) CEnemy__SetPhase(self, 5);
        }
        break;
    }
    case 5:
        CEnemy__SetState(self, kStateApproach);
        break;
    }
}

// Angler spider. With phasing it waits invisibly, at a named point if it has them, among pickups that it scatters.
extern "C" void CEnemy__IdleSpiderAngler(CEnemy* self)
{
    if (self->busy) return;
    if (self->phasingState) {
        switch (self->statePhase) {
        case 0:
            if (self->phasingState == kPhasingInvisible) {
                SfxLoop__Stop(&self->loopSounds[0]);
                Sfx__Play3D("spiderAngler_glow_loop", self, 1.0f, 0.0f, &self->loopSounds[0]);
                self->stateValue = 1.0f;
                if (self->teleportPoints) {
                    TurnToward(self, *self->namedPoints[self->namedPoint]);
                    self->CActor::pos = self->aim;
                    CActor__PlaceOnGround(self, 0.0f);
                }
                if (CActor__CountDreamManaNear(self, 6.0f) <= 4) CEnemy__DropDreamMana(self);
                self->ignoreInterface = 0;
                self->ignoreActor = 0;
                self->ignoredActor = 0;
                CActor__StartAnimation(self, 0x100, 0, 0, 0);
                CEnemy__SetPhase(self, 1);
            }
            break;
        case 1:
            if (self->targetDistSq < self->alertDistSq) {
                if (self->phasingState == kPhasingInvisible) {
                    SfxLoop__Stop(&self->loopSounds[0]);
                    Vec3f p;
                    Vec3f& at = p;
                    p = self->CActor::pos;
                    at.y += 0.8f;
                    CEnemy__StartPhasing(self, 0);
                    ParticleEffect__Spawn("NMAnglerFadeIn", &p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                    CEnemy__SetState(self, kStateSpecialAttack);
                } else {
                    CEnemy__SetState(self, kStateApproach);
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
            if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, kStateAlert);
            break;
        case 2:
            break;
        }
    }
}

// Spider: becomes visible and waits for the avatar.
extern "C" void CEnemy__IdleSpider(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        CEnemy__StartPhasing(self, 0);
        CActor__StartAnimation(self, 0x100, 0, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, kStateAlert);
        break;
    case 2:
        break;
    }
}

// Octopus: stops flying, then stands or wanders and turns back at walls and edges.
extern "C" void CEnemy__IdleOctopus(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        self->flightStarted = 0;
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", ToBool(self->wander));
        if (self->wander) CEnemy__Wander(self);
        self->vel = Vec3f(0.0f, 0.0f, 0.0f);
        self->gravity = -9.0f;
        CEnemy__StopWeapon(self);
        SfxLoop__Stop(&self->loopSounds[0]);
        SfxLoop__Stop(&self->loopSounds[1]);
        if (self->effects[0]) {
            ParticleEmitter__Kill((void*)self->effects[0]);
            self->effects[0] = 0;
        }
        CEnemy__SetBox(self, 0.9f, 1.0f, 0.9f, 0.3f);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, kStateAlert);
        else if (CurrentAnim(self) == 0x101) CEnemy__SetPhase(self, 3);
        break;
    case 3:     // walks
        if (self->targetDistSq < self->alertDistSq) {
            CEnemy__SetState(self, kStateAlert);
        } else if (CurrentAnim(self) == 0x102) {
            CEnemy__SetPhase(self, 0);
        } else if (CActor__IsWayAheadBlocked(self, self->settingSpeed)) {
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, 0);
            CActor__StartAnimation(self, 0xE00, 1, 0, 0);
            self->busy = 1;
            self->busySince = gTime.prevTime;
        }
        break;
    }
}

// Shaman: strolls about with random turns until it finds a dying partner of its group or the avatar comes near.
// A stationary one stays and attacks from its place.
extern "C" void CEnemy__IdleShaman(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        if (self->isStationary) self->wantedSpeed = 0.0f;
        else self->wantedSpeed = 1.5f;
        self->wantedYaw = RANDOM(-1.0f, 1.0f);
        self->turnTime = 0.1f;
        self->turnAbsolute = 0;
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1: {
        if (self->isStationary) self->wantedSpeed = 0.0f;
        else self->wantedSpeed = 1.5f;
        self->wantedYaw = RANDOM(-1.0f, 1.0f);
        self->turnTime = 0.1f;
        self->turnAbsolute = 0;
        CEnemy* partner;
        if (self->group) partner = (CEnemy*)EnemyGroup__FindNearestInState(self->group, self, kStateDying);
        else partner = 0;
        if (self->isStationary) {
            if (partner && partner->statePhase == 5) {
                self->partner = partner;
                CEnemy__SetState(self, kStateHelpPartner);
            }
            if (self->targetDistSq < self->attackRangeSq && self->goal.y - self->CActor::pos.y <= 5.0f)
                CEnemy__SetState(self, kStateAttack);
        } else {
            if (self->targetDistSq < 25.0f) {
                CEnemy__SetState(self, kStateBackAway);
            } else if (partner && partner->statePhase == 5) {
                self->partner = partner;
                CEnemy__SetState(self, kStateHelpPartner);
            } else if (self->targetDistSq < 100.0f) {
                CEnemy__SetState(self, kStateApproach);
            }
        }
        break;
    }
    case 2:
        break;
    }
}

// Puffer: lies in wait and leaps up when the avatar comes near. It ignores an avatar in most disguises.
extern "C" void CEnemy__IdlePuffer(CEnemy* self)
{
    Vec3f v(0.0f, 0.0f, 0.0f);
    self->moveOn = 0;
    CMover__MoveForward(self, 0.0f);
    if (self->busy) {
        if (self->statePhase == 3) {
            v.Set(0.0f, Y(self->vel) - gTime.dt * 30.0f, 0.0f);
            self->vel = v;
        }
        return;
    }
    switch (self->statePhase) {
    case 0: {
        self->vel = v;
        AvatarInventory* inventory = ((CAvatar*)self->target)->inventory;
        if (HasGuise(inventory) && inventory->guise != AVATAR_ITEM_LOK && inventory->guise != AVATAR_ITEM_JIBOLBA &&
            inventory->guise != AVATAR_ITEM_DEAD_JUJU)
            return;
        if (self->targetDistSq < self->alertDistSq) {
            if (CurrentAnim(self) == 0x900) {
                CActor__StartAnimation(self, 0xA00, 0, 0, 0);
                self->busy = 1;
                self->busySince = gTime.prevTime;
                CEnemy__SetPhase(self, 1);
            } else {
                CEnemy__SetState(self, kStateAlert);
            }
        }
        break;
    }
    case 1:     // leaps
        CEnemy__SetBox(self, 1.0f, 1.0f, 1.0f, -100.0f);
        self->onGround = 0;
        self->ts->scriptFlags &= ~0x10000000;
        SetY(v, 16.0f);
        self->vel = v;
        self->busy = 1;
        self->busySince = gTime.prevTime;
        CEnemy__SetPhase(self, 3);
        break;
    case 3:
        self->vel = v;
        self->busyUntil = gTime.time + 1.0f;
        CEnemy__SetPhase(self, 5);
        break;
    case 5:
        if (self->busyUntil < gTime.time) CEnemy__SetState(self, kStateAlert);
        break;
    }
}
