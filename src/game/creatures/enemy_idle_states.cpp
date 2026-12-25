// State "idle" of six kinds of enemies: happy, angler spider, spider, octopus, shaman and puffer.
#include "game/functions.h"
#include "game/enemy.h"

static inline int HasGuise(const AvatarInventory* inventory) { int r = 1; if (inventory->guise == 0) r = 0; return r; }

// Happy: flies along its patrol path or wanders around a point, and looks for something to attack.
extern "C" void CEnemy__IdleHappy(CEnemy* self)
{
    Vec3f d;
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        if (!CEnemy__FindHappySpawner(self) && self->prevState == 0) CActor__MarkForDeath(self, 0.0f);
        CActor__StartAnimation(self, 0x100, 0, 0, 0);
        if (self->patrol && self->prevState != ENEMY_STATE_FOLLOW_PATH) {
            self->moveOn = 0;
            self->turnOn = 0;
            Path* path = PathManager__FindPath(GetPathMgr(), self->patrolPath, PathManager::kAllGroups);
            if (path) {
                self->SetPath(path);
                self->SetDistance(0.0f);
                self->Hide(1);
                CEnemy__SetPhase(self, 3);
                return;
            }
        }
        self->Hide(0);
        CEnemy__SetPhase(self, kPhaseRun);
        self->effectPos = self->CActor::pos;
        if (self->prevState == ENEMY_STATE_FOLLOW_PATH) self->effectPos = self->CActor::pos;
        else self->effectPos = self->home;
        CEnemy__AimAt(self, self->effectPos);
        self->busyUntil = gTime.prevTime + 5.0f;
        break;
    case 3:     // hidden, until a power tower has taken enough gunk or there is none; then along the path
        if (!CEnemy__FindPowerTower(self) || self->teleportPoints) CEnemy__SetState(self, ENEMY_STATE_FOLLOW_PATH);
        break;
    case kPhaseRun: {   // wanders around effectPos
        const Vec3f& pos = self->CActor::pos;
        if (LenSq(pos - self->aim) < 1.5f) {
            d.Set(0.0f, 0.0f, 0.0f);
            d.x = RANDOM(-1.5f, 1.5f);
            SetY(d, RANDOM(-1.5f, 1.5f));
            SetZ(d, RANDOM(-1.5f, 1.5f));
            d = d + self->effectPos;
            CEnemy__AimAt(self, d);
        } else {
            d = self->aim - pos;
            Normalize(d);
            self->vel = d;
            CSimple__RotateToYAngle(self, self->aimYaw, 1.0f, 0.0f);
        }
        if (self->teleportPoints) {     // for a happy: it attacks
            if (self->targetDistSq < self->alertDistSq) {
                self->partner = (CEnemy*)(CActor*)self->target;
                CEnemy__SetPhase(self, kPhaseEnd);
            }
        } else if (gTime.prevTime > self->busyUntil) {
            self->busyUntil = gTime.prevTime + 5.0f;
            if (CEnemy__FindCircuitGunk(self)) CEnemy__SetPhase(self, kPhaseEnd);
        }
        break;
    }
    case 5:
        CEnemy__SetState(self, ENEMY_STATE_APPROACH);
        break;
    }
}

// Angler spider. With phasing it waits invisibly, at a named point if it has them, among pickups that it scatters.
extern "C" void CEnemy__IdleSpiderAngler(CEnemy* self)
{
    if (self->busy) return;
    if (self->phasingState) {
        switch (self->statePhase) {
        case kPhaseStart:
            if (self->phasingState == ENEMY_INVISIBLE) {
                Sound__StopHandle(&self->loopSounds[0]);
                Sfx__Play3D("spiderAngler_glow_loop", self, 1.0f, 0.0f, &self->loopSounds[0]);
                self->stateValue = 1.0f;
                if (self->teleportPoints) {
                    CEnemy__AimAt(self, *self->namedPoints[self->namedPoint]);
                    self->CActor::pos = self->aim;
                    CActor__PlaceOnGround(self, 0.0f);
                }
                if (CActor__CountDreamManaNear(self, 6.0f) <= 4) CEnemy__DropDreamMana(self);
                self->ignoreInterface = 0;
                self->ignoreActor = 0;
                self->ignoredActor = 0;
                CActor__StartAnimation(self, 0x100, 0, 0, 0);
                CEnemy__SetPhase(self, kPhaseRun);
            }
            break;
        case kPhaseRun:
            if (self->targetDistSq < self->alertDistSq) {
                if (self->phasingState == ENEMY_INVISIBLE) {
                    Sound__StopHandle(&self->loopSounds[0]);
                    Vec3f p;
                    Vec3f& at = p;
                    p = self->CActor::pos;
                    at.y += 0.8f;
                    CEnemy__StartPhasing(self, ENEMY_OPAQUE);
                    SpawnEnemyEffect("NMAnglerFadeIn", &p);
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
            if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, ENEMY_STATE_ALERT);
            break;
        case kPhaseStop:
            break;
        }
    }
}

// Spider: becomes visible and waits for the avatar.
extern "C" void CEnemy__IdleSpider(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        CEnemy__StartPhasing(self, ENEMY_OPAQUE);
        CActor__StartAnimation(self, 0x100, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, ENEMY_STATE_ALERT);
        break;
    case kPhaseStop:
        break;
    }
}

// Octopus: stops flying, then stands or wanders, and stops at walls and edges.
extern "C" void CEnemy__IdleOctopus(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->flightStarted = 0;
        ts_SetVarInt(self->ts, TS_THREAD_ANIM, "doWander", AsBool(self->wander));
        if (self->wander) CEnemy__Wander(self);
        self->vel = Vec3f(0.0f, 0.0f, 0.0f);
        self->gravity = -9.0f;
        CEnemy__StopWeapon(self);
        Sound__StopHandle(&self->loopSounds[0]);
        Sound__StopHandle(&self->loopSounds[1]);
        RemoveEffect(self->effects[0]);
        CEnemy__SetBox(self, 0.9f, 1.0f, 0.9f, 0.3f);
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->targetDistSq < self->alertDistSq) CEnemy__SetState(self, ENEMY_STATE_ALERT);
        else if (CurrentAnim(self) == 0x101) CEnemy__SetPhase(self, 3);
        break;
    case 3:     // walks
        if (self->targetDistSq < self->alertDistSq) {
            CEnemy__SetState(self, ENEMY_STATE_ALERT);
        } else if (CurrentAnim(self) == 0x102) {
            CEnemy__SetPhase(self, kPhaseStart);
        } else if (CActor__IsWayAheadBlocked(self, self->settingSpeed)) {
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetPhase(self, kPhaseStart);
            CActor__StartAnimation(self, 0xE00, 1, 0, 0);
            WaitForAnimation(self);
        }
        break;
    }
}

// Shaman: strolls about with random turns until it finds a dead member of its group or the avatar comes near.
// A stationary one stays and attacks from its place.
extern "C" void CEnemy__IdleShaman(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->isStationary) self->wantedSpeed = 0.0f;
        else self->wantedSpeed = 1.5f;
        self->wantedYaw = RANDOM(-1.0f, 1.0f);
        self->turnTime = 0.1f;
        self->turnAbsolute = 0;
        CActor__StartAnimation(self, 0x100, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun: {
        if (self->isStationary) self->wantedSpeed = 0.0f;
        else self->wantedSpeed = 1.5f;
        self->wantedYaw = RANDOM(-1.0f, 1.0f);
        self->turnTime = 0.1f;
        self->turnAbsolute = 0;
        CEnemy* partner;
        if (self->group) partner = EnemyGroup__FindNearestInState(self->group, self, ENEMY_STATE_DEAD);
        else partner = 0;
        if (self->isStationary) {
            if (partner && partner->statePhase == kPhaseEnd) {
                self->partner = partner;
                CEnemy__SetState(self, ENEMY_STATE_HELP_PARTNER);
            }
            if (self->targetDistSq < self->attackRangeSq && self->goal.y - self->CActor::pos.y <= 5.0f)
                CEnemy__SetState(self, ENEMY_STATE_ATTACK);
        } else {
            if (self->targetDistSq < 25.0f) {
                CEnemy__SetState(self, ENEMY_STATE_BACK_AWAY);
            } else if (partner && partner->statePhase == kPhaseEnd) {
                self->partner = partner;
                CEnemy__SetState(self, ENEMY_STATE_HELP_PARTNER);
            } else if (self->targetDistSq < 100.0f) {
                CEnemy__SetState(self, ENEMY_STATE_APPROACH);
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
    case kPhaseStart: {
        self->vel = v;
        AvatarInventory* inventory = TargetAvatar(self)->inventory;
        if (HasGuise(inventory) && inventory->guise != AVATAR_ITEM_LOK && inventory->guise != AVATAR_ITEM_JIBOLBA &&
            inventory->guise != AVATAR_ITEM_DEAD_JUJU)
            return;
        if (self->targetDistSq < self->alertDistSq) {
            if (CurrentAnim(self) == 0x900) {
                CActor__StartAnimation(self, 0xA00, 0, 0, 0);
                WaitForAnimation(self);
                CEnemy__SetPhase(self, kPhaseRun);
            } else {
                CEnemy__SetState(self, ENEMY_STATE_ALERT);
            }
        }
        break;
    }
    case 1:     // leaps
        CEnemy__SetBox(self, 1.0f, 1.0f, 1.0f, -100.0f);
        self->onGround = 0;
        self->ts->scriptFlags &= ~kScriptOnGround;
        SetY(v, 16.0f);
        self->vel = v;
        WaitForAnimation(self);
        CEnemy__SetPhase(self, 3);
        break;
    case 3:
        self->vel = v;
        self->busyUntil = gTime.time + 1.0f;
        CEnemy__SetPhase(self, kPhaseEnd);
        break;
    case 5:
        if (self->busyUntil < gTime.time) CEnemy__SetState(self, ENEMY_STATE_ALERT);
        break;
    }
}
