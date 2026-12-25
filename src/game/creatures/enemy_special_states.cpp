// The special moves of the enemies (ENEMY_STATE_SPECIAL and ENEMY_STATE_SPECIAL_END), a different one for each kind, and the
// states that a script sets by name: "holdingbridge", "jumptopoint", "freeze" and "AttackActor".
#include "game/functions.h"
#include "game/enemy.h"
#include "game/events.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/sound.h"
#include "game/world.h"
#include "math/geom.h"

// How an enemy turns while turnOn is set: turnAbsolute = 1 says that wantedYaw is an angle in the world and not relative to its
// own, turnTime is the time for the turn in seconds, 0 for at once.

enum { kCutsceneRunning = 0x800 };  // CutscenePlayer::flags

extern "C" {
extern Vec3f lbl_803D613C;              // zero
extern const F32 kTwoPi asm("lbl_80406F6C");    // const, unlike in math/geom.h, for the order of the loads

int IsActionDown(ControllerMap* map, int action, int raw) asm("ControllerMap__IsHeld");
}

// Goes on to the next of the named points that the level has set.
static inline void NextNamedPoint(CEnemy* self)
{
    if (self->teleportPoints) {
        do {
            if (++self->namedPoint > 4) self->namedPoint = 0;
        } while (!self->namedPoints[self->namedPoint]);
    }
}

extern "C" {
// Runs the special move for the kind of the enemy.
void CEnemy__UpdateSpecial(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_GRUNT:
        if (self->state == ENEMY_STATE_SPECIAL) Grunt__UpdateMount(self);
        else Grunt__UpdateCarried(self);
        break;
    case ENEMY_WARRIOR:
        Warrior__UpdatePickUpGrunt(self);
        break;
    case ENEMY_SHAMAN:
        if (self->state == ENEMY_STATE_SPECIAL) Shaman__UpdateTeleport(self);
        else Shaman__UpdateBurst(self);
        break;
    case ENEMY_ANGLER:
        Angler__UpdateSwallow(self);
        break;
    case ENEMY_OCTOPUS:
        Octopus__UpdateFlyOver(self);
        break;
    case ENEMY_PUFFER:
        Puffer__UpdateDrainJuju(self);
        break;
    case ENEMY_SPIDER:
        Spider__UpdateSpecial(self);
        break;
    case ENEMY_SPIDER_ANG:
        SpiderAngler__UpdateSpecial(self);
        break;
    }
}

// Angler spider: shoots at the avatar every 0.1 seconds, with the left and the right hand in turn, until frame 60 of the
// animation. Then it disappears and goes on at the next named point.
void SpiderAngler__UpdateSpecial(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->turnAbsolute = 1;
        self->turnTime = 0.0f;
        self->turnOn = 1;
        self->moveOn = 0;
        self->wantedYaw = self->targetYaw;
        CMover__MoveForward(self, 0.0f);
        CActor__StartAnimation(self, 0x400, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        self->busyUntil = 0.0f;
        self->event = 0;
        self->weaponPart = kPartHandLeft;
        self->stateValue = RANDOM(0.0f, 1.0f);
        WaitForAnimation(self);
        break;
    case kPhaseRun:
        if (AnimationFrame(&self->ts->players[0]) < 60) {
            Clock* clock = &gTime;
            if (clock->prevTime > self->busyUntil) {
                self->turnAbsolute = 1;
                self->turnTime = 0.0f;
                self->turnOn = 1;
                self->wantedYaw = self->targetYaw;
                CFighter__SelectWeapon(self, kWeaponSpiderAnglerShot);
                Vec3f at;
                ZeroVec(at);
                SetY(at, 1.0f);
                CActor* target = self->target;
                at = at * target->rot;
                at = at + target->pos;
                CFighter__FireWeapon(self, &at, 0, 4.0f);
                self->busyUntil = clock->prevTime + 0.1f;
                if (self->event) {
                    self->weaponPart = kPartHandLeft;
                    self->event = 0;
                } else {
                    self->weaponPart = kPartHandRight;
                    self->event = 1;
                }
            }
        } else {
            CEnemy__SetPhase(self, kPhaseEnd);
            WaitForAnimation(self);
        }
        break;
    case kPhaseEnd: {
        Vec3f pos;
        pos = self->CActor::pos;
        AddY(pos, 0.8f);
        NextNamedPoint(self);
        CEnemy__StartPhasing(self, ENEMY_INVISIBLE);
        SpawnEffect("NMAnglerFadeIn", &pos);
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
    }
}

// Spider: shoots every 0.15 seconds, with both hands in turn, at points around the avatar until frame 50 of the animation.
// It does so three times and jumps to another place 2.2 m from its start in between.
void Spider__UpdateSpecial(CEnemy* self)
{
    Vec3f v;
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->moveOn = 0;
        CMover__MoveForward(self, 0.0f);
        if (TargetAvatar(self)->inventory->guise != AVATAR_ITEM_BOAR) CEnemy__StartPhasing(self, ENEMY_HALF);
        CActor__StartAnimation(self, 0x400, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        self->event = 0;
        self->weaponPart = kPartHandLeft;
        self->busyUntil = 0.0f;
        WaitForAnimation(self);
        break;
    case kPhaseRun:
        if (AnimationFrame(&self->ts->players[0]) < 50) {
            if (gTime.prevTime > self->busyUntil) {
                self->turnAbsolute = 1;
                self->turnTime = 0.0f;
                self->turnOn = 1;
                self->wantedYaw = self->targetYaw;
                CFighter__SelectWeapon(self, kWeaponSpiderShot);
                float x = RANDOM(-0.5f, 0.5f);
                float y = RANDOM(-0.25f, 0.5f);
                float z = RANDOM(-2.0f, 0.0f);
                Vec3f at(x, y + 1.0f, z);
                at = at * self->Rot();
                at = self->goal + at;
                CFighter__FireWeapon(self, &at, 0, 7.0f);
                self->busyUntil = gTime.prevTime + 0.15f;
                if (self->event) {
                    self->weaponPart = kPartHandLeft;
                    self->event = 0;
                } else {
                    self->weaponPart = kPartHandRight;
                    self->event = 1;
                }
            }
        } else {
            // Counts the rounds, from -1 to 0.2.
            self->stateValue += 0.4f;
            if (self->stateValue < 0.0f) {
                ZeroVec(v);
                SetZ(v, 2.2f);
                Mtx33 turn;
                turn.SetRotY(RANDOM(0.0f, kTwoPi));
                v = v * turn;
                self->aim = v + self->startPos;
                CActor__StartAnimation(self, 0x1300, 0, 0, 0);
                CEnemy__SetPhase(self, 3);
                WaitForAnimation(self);
            } else {
                self->stateValue = -1.0f;
                CEnemy__SetPhase(self, kPhaseEnd);
            }
        }
        break;
    case 3:
        self->wantedYaw = self->targetYaw;
        self->turnOn = 1;
        self->wantedSpeed = 0.0f;
        if (CurrentAnim(self) == 0x1301) {
            v = self->aim - self->Pos();
            SetY(v, 0.0f);
            v.Normalize();
            v *= 2.0f;
            self->vel = v;
        }
        if (CurrentAnim(self) == 0x1302) {
            CEnemy__SetPhase(self, kPhaseStart);
        } else if (CActor__IsWayBlocked(self, self->aim)) {
            ZeroVec(v);
            self->vel = v;
            CEnemy__SetPhase(self, kPhaseStart);
        }
        break;
    case kPhaseEnd:
        self->event = 0;
        CEnemy__SetState(self, ENEMY_STATE_ALERT);
        break;
    }
}

// Puffer that holds the avatar: takes 100 juju every second until the avatar is dead, then it dies too.
void Puffer__UpdateDrainJuju(CEnemy* self)
{
    switch (self->statePhase) {
    case kPhaseStart:
        self->busyUntil = gTime.prevTime + 1.0f;
        CEnemy__SetPhase(self, kPhaseEnd);
        break;
    case kPhaseEnd: {
        CFighter__EnableWeapon(self, 0);
        float now = gTime.prevTime;
        if (now > self->busyUntil) {
            self->busyUntil = now + 1.0f;
            AvatarInventory__PayJuju(TargetAvatar(self)->inventory, 1, 100.0f);
        }
        if (TargetAvatar(self)->health <= 0.0f) {
            CSimple__SetRotVelY(self, 0.0f);
            CEnemy__SetState(self, ENEMY_STATE_DEAD);
        }
        break;
    }
    }
}

// Octopus: rises 5 m, flies to the avatar at 6 m/s and drops when it is nearly above it.
void Octopus__UpdateFlyOver(CEnemy* self)
{
    Vec3f v;
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->turnAbsolute = 1;
        self->event = 0;
        self->stateValue = self->CActor::pos.y;    // height of the start
        self->wantedYaw = self->targetYaw;
        self->turnOn = 1;
        self->turnTime = 0.0f;
        CActor__StartAnimation(self, 0x300, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun:
        if (self->event == 0) {
            ZeroVec(v);
            SetY(v, 20.0f);
            self->event = 1;
            self->gravity = 0.0f;
            v = v * self->Rot();
            self->vel = v;
            break;
        }
        if (Y(self->CActor::pos) >= self->stateValue + 5.0f) {
            SetY(self->CActor::pos, self->stateValue + 5.0f);
            ZeroVec(v);
            self->vel = v;
        }
        if (self->targetDistSq > 2.0f) {
            self->turnAbsolute = 1;
            self->turnOn = 1;
            self->wantedYaw = self->targetYaw;
            self->turnTime = 0.0f;
            self->moveOn = 1;
            self->wantedSpeed = 6.0f;
        } else {
            self->event = 0;
            CEnemy__SetPhase(self, kPhaseEnd);
        }
        break;
    case kPhaseEnd:
        if (self->event == 0) {
            self->event = 1;
            self->gravity = -9.81f;
            break;
        }
        if (self->onGround) {
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
            WaitForAnimation(self);
        } else {
            self->turnAbsolute = 1;
            self->turnOn = 1;
            self->wantedYaw = self->targetYaw;
            self->turnTime = 0.0f;
            self->moveOn = 1;
            self->wantedSpeed = 6.0f;
        }
        break;
    }
}
}

// CEnemy::event of an angler in kPhaseEnd.
enum {
    kAnglerOpens = 0,
    kAnglerSpitsOut = 1,
    kAnglerExplodes = 2,
    kAnglerLeaves = 3
};

static inline ActorInterface* Interface(CAvatar* avatar)
{
    ActorInterface* other = 0;
    if (avatar) other = avatar;
    return other;
}
static inline void RefreshPad(AvatarInput* input)
{
    int on = 0;
    if (input->pad) on = 1;
    input->unk_C = on;
}
// AvatarInput::pad is the map of the actions, not the device.
static inline ControllerMap* Controls(AvatarInput* input) { return (ControllerMap*)PORT_ADDR(input->pad); }
static inline void PutDown(CAvatar* avatar, Vec3f& at)
{
    CAvatar__JumpToAboveGoal(avatar, &at, at.y + 1.0f);
    CAvatar__JumpToAboveBoth(avatar, &at, 0.75f);
}

extern "C" {
// Angler that has swallowed the avatar, who loses 0.05 health and 100 juju every second. 16 hits without a pause of a second
// make the angler spit it out; with more than 50 juju the avatar can also blow the angler up by holding action 4 or the shift
// button for 2 seconds.
void Angler__UpdateSwallow(CEnemy* self)
{
    Vec3f v;
    if (self->eagle || CurrentAnim((CEnemy*)TargetAvatar(self)) == 0x6F00) {
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        return;
    }
    AvatarInput* input = TargetAvatar(self)->input;
    ControllerMap* controls = Controls(input);
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        if (gTime.mode) {
            controls->device->StopRumble(1);
            controls->device->StartRumbleFor(2000, 406, 0);
        }
        if (gWorld->setup->level == LEVEL_ST1N3) {
            VoiceOverDB__Play(&gVoiceOver, "DR3_300", 2);
            VoiceOverDB__Play(&gVoiceOver, "DR3_270", 2);
            VoiceOverDB__Play(&gVoiceOver, "DR3_280", 2);
            VoiceOverDB__Play(&gVoiceOver, "DR3_290", 2);
        }
        self->event = 0;
        self->wantedYaw = self->targetYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        CActor__StartAnimation(self, 0x800, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun: {
        if ((self->target->ts->flags & kInstanceHidden) == 0) {
            TargetAvatar(self)->Actor_v11(1);
            IgnoreActor(self, Interface(TargetAvatar(self)));
            CAvatar__PlaceAt(TargetAvatar(self), &self->CActor::pos, TargetAvatar(self)->yaw);
            CAvatar__EnableControl(TargetAvatar(self), 1);
            CAvatar__EnableControl(TargetAvatar(self), 0);
            gWorld->inputDisabled = 1;
            input = TargetAvatar(self)->input;
            RefreshPad(input);
            self->busyUntil = 0.0f;
            self->stateValue = gTime.prevTime + 1.0f;
            self->respawnTime = 0.0f;
            self->gunkHits = 0;
            break;
        }
        float now = gTime.prevTime;
        if (now > self->stateValue) {
            self->stateValue = now + 1.0f;
            CAvatar__SetHealth(TargetAvatar(self), TargetAvatar(self)->health - 0.05f);
            gWorld->hud->ShowHealth(0);
            AvatarInventory__PayJuju(TargetAvatar(self)->inventory, 1, 100.0f);
            if (TargetAvatar(self)->health <= 0.0f) {
                IgnoreActor(self, 0);
                gWorld->inputDisabled = 0;
                CAvatar__EnableControl(TargetAvatar(self), 1);
                CEnemy__SetState(self, ENEMY_STATE_IDLE);
            }
        }
        // respawnTime is when the hits are forgotten, gunkHits counts them.
        if (ControllerMap__IsPressed(controls, 1, 1)) {
            Vec3f pos = self->CActor::pos;
            pos.y += 0.7f;
            SpawnEffect("NMAnglerInsideHit", &pos);
            CActor__StartAnimation(self, 0xE00, 1, 0, 0);
            self->respawnTime = now + 1.0f;
            self->gunkHits++;
            if (self->gunkHits > 15) {
                self->event = kAnglerOpens;
                CEnemy__SetPhase(self, kPhaseEnd);
            }
        } else if (self->respawnTime != 0.0f && now > self->respawnTime) {
            self->respawnTime = 0.0f;
            self->gunkHits = 0;
            CActor__StartAnimation(self, 0xD00, 0, 0, 0);
        }
        if ((IsActionDown(controls, 4, 1) || IsActionDown(controls, ACTION_SHIFT, 1)) &&
            TargetAvatar(self)->inventory->slots[AVATAR_ITEM_JUJU].amount > 50.0f) {
            if (self->busyUntil == 0.0f) {
                CActor__StartAnimation(self, 0xF00, 0, 0, 0);
                self->busyUntil = now + 2.0f;
            } else if (now > self->busyUntil) {
                CActor__StartAnimation(self, 0xC00, 0, 0, 0);
                CEnemy__SetPhase(self, kPhaseEnd);
                self->event = kAnglerExplodes;
                WaitForAnimation(self);
            }
        } else if (self->busyUntil != 0.0f) {
            CActor__StartAnimation(self, 0x1000, 0, 0, 0);
            self->busyUntil = 0.0f;
        }
        break;
    }
    case 5:
        gWorld->inputDisabled = 0;
        if (self->event == kAnglerOpens) {
            self->event = kAnglerSpitsOut;
            CActor__StartAnimation(self, 0xA00, 1, 0, 0);
            WaitForAnimation(self);
        } else if (self->event == kAnglerSpitsOut) {
            SetYZ(v, 0.0f, 5.5f);
            v = v * self->Rot();
            CAvatar* avatar = TargetAvatar(self);
            v = v + self->Pos();
            CAvatar__EnableControl(avatar, 1);
            avatar->Actor_v11(0);
            PutDown(avatar, v);
            if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
            self->event = kAnglerLeaves;
            WaitForAnimation(self);
        } else if (self->event == kAnglerExplodes) {
            Vec3f pos = self->CActor::pos;
            pos.y += 1.0f;
            TargetAvatar(self)->Actor_v11(0);
            CAvatar__EnableControl(TargetAvatar(self), 1);
            Sfx__Play3DAtPos("angler_explode", &self->CActor::pos, 0);
            SpawnEffect("BarrelExp", &pos);
            CActor__MarkForDeath(self, 0.0f);
        } else if (self->event == kAnglerLeaves) {
            Vec3f pos = self->CActor::pos;
            pos.y += 0.8f;
            NextNamedPoint(self);
            CEnemy__StartPhasing(self, ENEMY_INVISIBLE);
            SpawnEffect("NMAnglerFadeIn", &pos);
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
        }
        break;
    }
}

// Shaman: disappears and comes back at the place in aim, then returns to the state in event. With named points it turns to
// the next one first. A stationary shaman without such points stays where it is.
void Shaman__UpdateTeleport(CEnemy* self)
{
    if (self->busy) return;
    if (self->isStationary && !self->teleportPoints) {
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        return;
    }
    switch (self->statePhase) {
    case kPhaseStart:
        CProtagonist__DisableCollision(self);
        if (self->teleportPoints) {
            NextNamedPoint(self);
            CEnemy__TurnToward(self, *self->namedPoints[self->namedPoint]);
        }
        CActor__StartAnimation(self, 0xB00, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun:
        self->moveOn = 0;
        CMover__MoveForward(self, 0.0f);
        if (self->eagle) CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | 0x148, 0, self, self->eagle);
        CActor__PlaceEuler((char*)self, &self->aim, &self->angles);
        CActor__StartAnimation(self, 0xB00, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseEnd);
        WaitForAnimation(self);
        break;
    case kPhaseEnd:
        CProtagonist__EnableCollision(self);
        CEnemy__SetState(self, self->event);
        break;
    }
}

// Shaman that bursts: the model is replaced by its pieces, and it dies a second later.
void Shaman__UpdateBurst(CEnemy* self)
{
    switch (self->statePhase) {
    case kPhaseStart:
        CEnemy__HideEffects(self);
        self->Actor_v11(1);
        CEnemy__BreakApart(self, 1.0f);
        CProtagonist__DisableCollision(self);
        self->vel = lbl_803D613C;
        self->respawnTime = gTime.prevTime + 1.0f;
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->respawnTime < gTime.prevTime) {
            CEnemy__SetState(self, ENEMY_STATE_DEAD);
            self->stateFlags |= ENEMY_HAS_BURST;
        }
        break;
    }
}

// Grunt that a warrior (partner) carries: it takes part in the animation 0xB00 of the warrior. When it is thrown or falls off
// (0x1500, 0x1600) its box becomes small until it has landed.
void Grunt__UpdateCarried(CEnemy* self)
{
    CEnemy* warrior = self->partner;
    Vec3f unused;                   // not used, only takes room in the stack frame
    if (self->busy) {
        if (gTime.prevTime - self->busySince > 6.0f) CEnemy__SetState(self, ENEMY_STATE_IDLE);
        return;
    }
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = CurrentAnim(self);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (CurrentAnim(self) == 0x1500 || CurrentAnim(self) == 0x1600) {
            CEnemy__SetBox(self, 0.5f, 0.1f, 0.5f, -100.0f);
            self->gravity = -9.81f;
            CEnemy__SetPhase(self, kPhaseEnd);
            self->busy = 1;
            self->health = 1.2f;
            self->busySince = gTime.prevTime;
        } else {
            if (CurrentAnim(self) != self->event) CActor__StartAnimation(self, (U16)self->event, 1, 0, 0);
            if (CurrentAnim(warrior) == 0xB00) AnimPlayer__SetRate((char*)&self->ts->players[0], 1.0f);
            else AnimPlayer__SetRate((char*)&self->ts->players[0], 0.0f);
        }
        break;
    case kPhaseEnd:
        CEnemy__SetBox(self, 0.5f, 0.8f, 0.5f, -100.0f);
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// Grunt that a warrior (partner) picks up: waits for it, climbs onto it from its place and takes the pose for its number
// (event, from 1).
void Grunt__UpdateMount(CEnemy* self)
{
    CEnemy* warrior = self->partner;
    Vec3f v;
    if (CurrentAnim(self) == 0x1500 || CurrentAnim(self) == 0x1600) {
        ZeroVec(v);
        self->vel = v;
        self->moveOn = 0;
        CEnemy__SetState(self, ENEMY_STATE_SPECIAL_END);
        return;
    }
    if (self->busy) {
        if (gTime.prevTime - self->busySince > 6.0f) CEnemy__SetState(self, ENEMY_STATE_IDLE);
        return;
    }
    switch (self->statePhase) {
    case kPhaseStart:
        self->moveOn = 0;
        self->wantedSpeed = 0.0f;
        CActor__StartAnimation(self, 0x100, 0, 0, 0);
        CEnemy__SetPhase(self, 4);
        break;
    case 4:
        // The warrior sets kPhaseRun.
        if (warrior && warrior->state != ENEMY_STATE_SPECIAL) CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    case kPhaseRun:
        self->rot.Assign(warrior->rot);
        self->CActor::pos = warrior->CActor::pos;
        CActor__StartAnimation(self, 0xE00, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseEnd);
        WaitForAnimation(self);
        break;
    case kPhaseEnd:
        if (CurrentAnim(self) == 0xF00 || CurrentAnim(self) == 0x1100 || CurrentAnim(self) == 0x1300) {
            switch (self->event) {
            case 1: CActor__StartAnimation(self, 0x1000, 1, 0, 0); break;
            case 2: CActor__StartAnimation(self, 0x1200, 1, 0, 0); break;
            case 3: CActor__StartAnimation(self, 0x1400, 1, 0, 0); break;
            }
            CEnemy__SetState(self, ENEMY_STATE_SPECIAL_END);
        } else {
            ZeroVec(v);
            self->gravity = 0.0f;
            self->onGround = 0;
            self->ts->scriptFlags &= ~kScriptOnGround;
            switch (self->event) {
            case 1: CActor__StartAnimation(self, 0xF00, 0, 0, 0); break;
            case 2: CActor__StartAnimation(self, 0x1100, 0, 0, 0); break;
            case 3: CActor__StartAnimation(self, 0x1300, 0, 0, 0); break;
            }
            WaitForAnimation(self);
        }
        break;
    }
}

// Warrior: goes to a grunt (partner), picks it up when it is within 2 m and ties it to the bone for riders. Gives up when the
// way is blocked or the grunt is more than 10 m away.
void Warrior__UpdatePickUpGrunt(CEnemy* self)
{
    if (self->busy) {
        if (gGame->cutscenePlayer->flags & kCutsceneRunning) {
            self->busy = 0;
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
        }
        return;
    }
    CEnemy__TurnToward(self, self->partner->CActor::pos);
    switch (self->statePhase) {
    case kPhaseStart:
        self->wantedYaw = self->aimYaw;
        self->turnTime = Abs(self->aimTurn) * 0.125f;
        self->turnAbsolute = 1;
        CActor__StartAnimation(self, 0x600, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        WaitForAnimation(self);
        break;
    case kPhaseRun: {
        float distSq = LenSq(self->Pos() - self->partner->CActor::pos);
        if (distSq > 4.0f) {
            if (CurrentAnim(self) != 0x200 && CurrentAnim(self) != 0xA00) CActor__StartAnimation(self, 0x200, 1, 0, 0);
            self->moveOn = 1;
            self->wantedSpeed = 2.5f;
        }
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        if (CActor__IsWayAheadBlocked(self, 1.5f)) {
            self->teleportPoints = 0;       // for a warrior: collects grunts
            self->moveOn = 0;
            CMover__MoveForward(self, 0.0f);
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
            break;
        }
        if (distSq > 100.0f) {
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
            break;
        }
        if (distSq < 4.0f || CurrentAnim(self) == 0xA00) {
            if (CurrentAnim(self) != 0xA00) {
                CMover__MoveForward(self, 0.0f);
                self->moveOn = 0;
                CActor__StartAnimation(self, 0xA00, 1, 0, 0);
                WaitForAnimation(self);
            } else {
                CEnemy* grunt = self->partner;
                ActorInterface& body = *self;
                IgnoreActor(grunt, &body);
                grunt->CActor::pos = self->CActor::pos;
                CProtagonist__AttachTo(grunt, self);
                CEnemy__SetPhase(grunt, kPhaseRun);
                // gunkHits is the number of helpers here.
                self->helpers[self->gunkHits] = grunt;
                self->gunkHits++;
                CEnemy__SetPartner(grunt, self);
                CEnemy__SetEvent(grunt, self->gunkHits);
                CMover__MoveForward(self, 0.0f);
                self->moveOn = 0;
                CEnemy__SetPhase(self, kPhaseEnd);
                WaitForAnimation(self);
            }
        }
        break;
    }
    case 5:
        if (!self->trails[self->gunkHits - 1]) {
            U8 bone;
            CActor__GetBoneMatrix(self, "riderbone", &bone);
            self->trails[self->gunkHits - 1] =
                Attacher__AttachActorToBone(self->partner, self, CActor__GetBoneById(self, bone), 0, 0.0f, 0.0f);
            WaitForAnimation(self);
        } else {
            CEnemy__SetState(self, ENEMY_STATE_IDLE);
        }
        break;
    }
}

// State "holdingbridge": only an animation.
void CEnemy__UpdateHoldBridge(CEnemy* self)
{
    if (self->statePhase == kPhaseStart) {
        CActor__StartAnimation(self, 0x1800, 1, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
    }
}

// State "jumptopoint": jumps to the point in effectPos, turns to the nearest avatar after the landing and unlocks the state.
void CEnemy__UpdateJumpToPoint(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart: {
        if (self->kind == ENEMY_GRUNT) CActor__StartAnimation(self, 0x1600, 0, 0, 0);
        Vec3f* vel = &self->vel;
        float up = RANDOM(4.0f, 6.0f);
        vel->Set(0.0f, up, 0.0f);
        MathUtil__StartBallisticPathTo(&self->ballistic, &self->CActor::pos, &self->effectPos, vel, 0, 0, self->gravity);
        CEnemy__TurnToward(self, self->effectPos);
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.25f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        self->statePhase = kPhaseRun;
        break;
    }
    case 1: {
        if (!self->onGround) return;
        self->vel = lbl_803D613C;
        CActor* avatar = NearestAvatar(self->CActor::pos);
        CEnemy__TurnToward(self, avatar->pos);
        self->wantedYaw = self->aimYaw;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        switch (self->kind) {
        case ENEMY_GRUNT:
            CActor__StartAnimation(self, 0x400, 1, 0, 0);
            WaitForAnimation(self);
            self->turnTime = Abs(self->aimTurn) * (1.0f / 9.0f);
            break;
        case ENEMY_WARRIOR:
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            WaitForAnimation(self);
            self->turnTime = Abs(self->aimTurn) * (1.0f / 8.0f);
            break;
        }
        CEnemy__SetPhase(self, kPhaseEnd);
        break;
    }
    case 5:
        self->stateLocked = 0;
        CEnemy__SetState(self, ENEMY_STATE_IDLE);
        break;
    }
}

// State "freeze": stands still and is not updated any more.
void CEnemy__UpdateFreeze(CEnemy* self)
{
    if (self->statePhase) return;
    switch (self->kind) {
    case ENEMY_GRUNT:
        CActor__StartAnimation(self, 0x800, 1, 0, 0);
        break;
    case ENEMY_SHAMAN:
        CActor__StartAnimation(self, 0x400, 1, 0, 0);
        break;
    }
    self->moveOn = 0;
    self->turnOn = 0;
    CSimple__HideShadow(self, 1);
    CFloater__SetStationary(self, 1);
    self->envActive = 0;
    self->envActiveLocked = 1;
    CSimple__UpdateCollisionMask(self);
    CEnemy__SetPhase(self, kPhaseRun);
}

// State "AttackActor": the actor to attack is in partner. Runs the attack for the kind of the enemy.
void CEnemy__UpdateAttackActor(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_IMP: Imp__UpdateAttackActor(self); break;
    case ENEMY_STALKER: Stalker__UpdateAttackActor(self); break;
    case ENEMY_SPIDER: Spider__UpdateAttackActor(self); break;
    }
}

// Spider: hits with the right hand in the first 15 frames of the attack, then with the left one.
void Spider__UpdateAttackActor(CEnemy* self)
{
    ts_Actor* ts = self->ts;
    if (ts->threads[TS_THREAD_ANIM]->label == 0x300) {
        if (AnimationFrame(&ts->players[0]) >= 15) self->weaponPart = kPartHandLeft;
        else self->weaponPart = kPartHandRight;
    }
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = 0;
        CEnemy__TurnToward(self, self->partner->CActor::pos);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (!self->event) {
            self->turnAbsolute = 1;
            self->turnOn = 1;
            self->wantedYaw = self->aimYaw;
            self->turnTime = 0.25f;
            CActor__StartAnimation(self, 0xB00, 1, 0, 0);
            self->event = 1;
        } else {
            CEnemy__TurnToward(self, self->partner->CActor::pos);
            self->wantedSpeed = 3.0f;
            self->wantedYaw = self->aimYaw;
            self->moveOn = 1;
            self->turnAbsolute = 1;
            self->turnOn = 1;
            self->turnTime = 0.0f;
            if (self->aimDistSq <= self->attackRangeSq) {
                self->moveOn = 0;
                CMover__MoveForward(self, 0.0f);
                CEnemy__SetPhase(self, kPhaseEnd);
                self->event = 2;
            }
        }
        break;
    case kPhaseEnd:
        CEnemy__TurnToward(self, self->partner->CActor::pos);
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        if (self->aimDistSq > self->attackRangeSq + 1.5f) {
            CEnemy__SetPhase(self, kPhaseStart);
        } else {
            CActor__StartAnimation(self, 0x300, 1, 0, 0);
            WaitForAnimation(self);
        }
        break;
    }
}

// Stalker: walks to the actor at 1 m/s and hits with the right hand.
void Stalker__UpdateAttackActor(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = 0;
        CEnemy__TurnToward(self, self->partner->CActor::pos);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (!self->event) {
            self->turnAbsolute = 1;
            self->turnOn = 1;
            self->wantedYaw = self->aimYaw;
            self->turnTime = 0.25f;
            CActor__StartAnimation(self, 0x900, 1, 0, 0);
            self->event = 1;
        } else {
            CEnemy__TurnToward(self, self->partner->CActor::pos);
            self->wantedSpeed = 1.0f;
            self->wantedYaw = self->aimYaw;
            self->moveOn = 1;
            self->turnAbsolute = 1;
            self->turnOn = 1;
            self->turnTime = 0.0f;
            if (self->aimDistSq <= self->attackRangeSq) {
                self->moveOn = 0;
                CMover__MoveForward(self, 0.0f);
                CEnemy__SetPhase(self, kPhaseEnd);
                self->event = 2;
            }
        }
        break;
    case kPhaseEnd:
        CEnemy__TurnToward(self, self->partner->CActor::pos);
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        if (self->aimDistSq > self->attackRangeSq + 1.5f) {
            CEnemy__SetPhase(self, kPhaseStart);
        } else {
            self->weaponPart = kPartHandRight;
            CActor__StartAnimation(self, 0x500, 1, 0, 0);
            WaitForAnimation(self);
        }
        break;
    }
}

// Imp: runs to the actor at 4.83 m/s and attacks. The part that hits depends on the animation.
void Imp__UpdateAttackActor(CEnemy* self)
{
    switch (CurrentAnim(self)) {
    case 0xA00: self->weaponPart = kPartFootLeft; break;
    case 0xB00: self->weaponPart = kPartHandLeft; break;
    case 0x900: self->weaponPart = kPartJaw; break;
    default: self->weaponPart = kPartJaw; break;
    }
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = 0;
        CEnemy__TurnToward(self, self->partner->CActor::pos);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (!self->event) {
            self->turnAbsolute = 1;
            self->turnOn = 1;
            self->wantedYaw = self->aimYaw;
            self->turnTime = 0.25f;
            CActor__StartAnimation(self, 0x200, 1, 0, 0);
            self->event = 1;
        } else {
            CEnemy__TurnToward(self, self->partner->CActor::pos);
            self->wantedSpeed = 4.83f;
            self->wantedYaw = self->aimYaw;
            self->moveOn = 1;
            self->turnAbsolute = 1;
            self->turnOn = 1;
            self->turnTime = 0.0f;
            if (self->aimDistSq <= self->attackRangeSq) {
                self->moveOn = 0;
                CMover__MoveForward(self, 0.0f);
                CEnemy__SetPhase(self, kPhaseEnd);
                self->event = 2;
            }
        }
        break;
    case kPhaseEnd:
        CEnemy__TurnToward(self, self->partner->CActor::pos);
        self->wantedYaw = self->aimYaw;
        self->turnTime = 0.0f;
        self->turnAbsolute = 1;
        self->turnOn = 1;
        if (self->aimDistSq > self->attackRangeSq + 1.5f) {
            CEnemy__SetPhase(self, kPhaseStart);
        } else {
            CActor__StartAnimation(self, 0x800, 1, 0, 0);
            WaitForAnimation(self);
        }
        break;
    }
}
}
