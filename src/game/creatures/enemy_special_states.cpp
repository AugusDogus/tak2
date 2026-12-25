// The special moves of the enemies (states 16 and 17, a different one for each kind), and the states that a script sets by
// name: "holdingbridge", "jumptopoint", "freeze" and "AttackActor".
#define OWNS_800CB088
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/world.h"
#include "math/geom.h"

// How an enemy turns while turnOn is set: unk_A28 = 1 says that wantedYaw is an angle in the world and not relative to its
// own, unk_A34 is the time for the turn in seconds, 0 for at once.

// CEnemy::state, the ones used here.
enum {
    kStateIdle = 1,
    kStateAlert = 2,
    kStateDying = 5,
    kStateSpecial = 16,             // what it is depends on the kind, see fn_800CB088
    kStateSpecialEnd = 17           // a grunt that was thrown, a shaman that bursts
};

// CEnemy::stateFlags
enum { kShamanHasBurst = 1 };       // its pieces are there already, it dies without being thrown back

// CFighter::fireBone, the part of the model that hits or shoots.
enum {
    kPartHandLeft = 0,
    kPartHandRight = 1,
    kPartJaw = 13,
    kPartFootLeft = 20
};

// Weapon types of the spiders.
enum {
    kWeaponSpider = 0x4B,
    kWeaponSpiderAngler = 0x4C
};

enum { kCutsceneRunning = 0x800 };  // CutscenePlayer::flags

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern U32 lbl_80405708;                // event groups that hear of the removal of an ignored actor
extern Vec3f lbl_803D613C;              // zero
extern const F32 kTwoPi asm("lbl_80406F6C");    // const, unlike in math/geom.h, for the order of the loads

void TurnToward(CEnemy* self, Vec3f point) asm("CEnemy_TurnToward");
int IsWayBlocked(CEnemy* self, Vec3f to) asm("fn_800D4CD4");
unsigned GetFrame(const AnimPlayer* player) asm("fn_802AFFB4");
int IsActionPressed(ControllerMap* map, int action, int raw) asm("fn_800543DC");
int IsActionDown(ControllerMap* map, int action, int raw) asm("fn_80054618");

void fn_800CB168(CEnemy* self);
void fn_800CB4AC(CEnemy* self);
void fn_800CBB54(CEnemy* self);
void fn_800CBC34(CEnemy* self);
void fn_800CBED0(CEnemy* self);
void fn_800CC7F8(CEnemy* self);
void fn_800CC9C0(CEnemy* self);
void fn_800CCAB4(CEnemy* self);
void fn_800CCC6C(CEnemy* self);
void fn_800CCF98(CEnemy* self);
void fn_800CD7D8(CEnemy* self);
void fn_800CDA28(CEnemy* self);
void fn_800CDC4C(CEnemy* self);
}

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, lo, hi)
static inline int CurrentAnim(const CEnemy* self) { return self->ts->threads[TS_THREAD_ANIM]->label; }
// What an angler or a puffer attacks is always an avatar.
static inline CAvatar* Target(CEnemy* self) { return (CAvatar*)PORT_ADDR(self->target); }

// The state goes on when the script of the animation clears busy with an event (0x100).
static inline void WaitForAnim(CEnemy* self)
{
    self->busy = 1;
    self->busySince = gTime.prevTime;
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

// No collision of self with the actor of other until something else is ignored; 0 for none.
static inline void IgnoreActor(CSimple* self, ActorInterface* other)
{
    self->ignoreInterface = other;
    if (other) {
        self->ignoreActor = other->ActorInterface_v05();
        self->ignoredActor = self->ignoreInterface->ActorInterface_v05();
        if (lbl_80405708) self->ignoredActor->deathEvents |= lbl_80405708;
    } else {
        self->ignoreActor = 0;
        self->ignoredActor = 0;
    }
}

extern "C" {
// Runs the special move for the kind of the enemy.
void fn_800CB088(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_GRUNT:
        if (self->state == kStateSpecial) fn_800CCC6C(self);
        else fn_800CCAB4(self);
        break;
    case ENEMY_WARRIOR:
        fn_800CCF98(self);
        break;
    case ENEMY_SHAMAN:
        if (self->state == kStateSpecial) fn_800CC7F8(self);
        else fn_800CC9C0(self);
        break;
    case ENEMY_ANGLER:
        fn_800CBED0(self);
        break;
    case ENEMY_OCTOPUS:
        fn_800CBC34(self);
        break;
    case ENEMY_PUFFER:
        fn_800CBB54(self);
        break;
    case ENEMY_SPIDER:
        fn_800CB4AC(self);
        break;
    case ENEMY_SPIDER_ANG:
        fn_800CB168(self);
        break;
    }
}

// Angler spider: shoots at the avatar every 0.1 seconds, with the left and the right hand in turn, until frame 60 of the
// animation. Then it disappears and goes on at the next named point.
void fn_800CB168(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        self->unk_A28 = 1;
        self->unk_A34 = 0.0f;
        self->turnOn = 1;
        self->moveOn = 0;
        self->wantedYaw = self->targetYaw;
        CMover_MoveForward(self, 0.0f);
        CActor_StartAnimation(self, 0x400, 1, 0, 0);
        fn_800B6808(self, 1);
        self->busyUntil = 0.0f;
        self->event = 0;
        self->fireBone = kPartHandLeft;
        self->unk_948 = RANDOM(0.0f, 1.0f);
        WaitForAnim(self);
        break;
    case 1:
        if (GetFrame(&self->ts->players[0]) < 60) {
            Clock* clock = &gTime;
            if (clock->prevTime > self->busyUntil) {
                self->unk_A28 = 1;
                self->unk_A34 = 0.0f;
                self->turnOn = 1;
                self->wantedYaw = self->targetYaw;
                fn_800939CC(self, kWeaponSpiderAngler);
                Vec3f at;
                ZeroVec(at);
                SetY(at, 1.0f);
                CActor* target = self->target;
                at = at * target->rot;
                at = at + target->pos;
                fn_80093A50(self, &at, 0, 4.0f);
                self->busyUntil = clock->prevTime + 0.1f;
                if (self->event) {
                    self->fireBone = kPartHandLeft;
                    self->event = 0;
                } else {
                    self->fireBone = kPartHandRight;
                    self->event = 1;
                }
            }
        } else {
            fn_800B6808(self, 5);
            WaitForAnim(self);
        }
        break;
    case 5: {
        Vec3f pos;
        pos = self->CActor::pos;
        AddY(pos, 0.8f);
        NextNamedPoint(self);
        fn_800B6A34(self, 4);
        ParticleEffect_Spawn("NMAnglerFadeIn", &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        CEnemy_SetState(self, kStateIdle);
        break;
    }
    }
}

// Spider: shoots every 0.15 seconds, with both hands in turn, at points around the avatar until frame 50 of the animation.
// It does so three times and jumps to another place 2.2 m from its start in between.
void fn_800CB4AC(CEnemy* self)
{
    Vec3f v;
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        self->moveOn = 0;
        CMover_MoveForward(self, 0.0f);
        if (Target(self)->inventory->guise != AVATAR_ITEM_BOAR) fn_800B6A34(self, 2);
        CActor_StartAnimation(self, 0x400, 1, 0, 0);
        fn_800B6808(self, 1);
        self->event = 0;
        self->fireBone = kPartHandLeft;
        self->busyUntil = 0.0f;
        WaitForAnim(self);
        break;
    case 1:
        if (GetFrame(&self->ts->players[0]) < 50) {
            if (gTime.prevTime > self->busyUntil) {
                self->unk_A28 = 1;
                self->unk_A34 = 0.0f;
                self->turnOn = 1;
                self->wantedYaw = self->targetYaw;
                fn_800939CC(self, kWeaponSpider);
                float x = RANDOM(-0.5f, 0.5f);
                float y = RANDOM(-0.25f, 0.5f);
                float z = RANDOM(-2.0f, 0.0f);
                Vec3f at(x, y + 1.0f, z);
                at = at * self->Rot();
                at = self->goal + at;
                fn_80093A50(self, &at, 0, 7.0f);
                self->busyUntil = gTime.prevTime + 0.15f;
                if (self->event) {
                    self->fireBone = kPartHandLeft;
                    self->event = 0;
                } else {
                    self->fireBone = kPartHandRight;
                    self->event = 1;
                }
            }
        } else {
            // Counts the rounds, from -1 to 0.2.
            self->unk_948 += 0.4f;
            if (self->unk_948 < 0.0f) {
                ZeroVec(v);
                SetZ(v, 2.2f);
                Mtx33 turn;
                turn.SetRotY(RANDOM(0.0f, kTwoPi));
                v = v * turn;
                self->aim = v + self->startPos;
                CActor_StartAnimation(self, 0x1300, 0, 0, 0);
                fn_800B6808(self, 3);
                WaitForAnim(self);
            } else {
                self->unk_948 = -1.0f;
                fn_800B6808(self, 5);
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
            fn_800B6808(self, 0);
        } else if (IsWayBlocked(self, self->aim)) {
            ZeroVec(v);
            self->vel = v;
            fn_800B6808(self, 0);
        }
        break;
    case 5:
        self->event = 0;
        CEnemy_SetState(self, kStateAlert);
        break;
    }
}

// Puffer that holds the avatar: takes 100 juju every second until the avatar is dead, then it dies too.
void fn_800CBB54(CEnemy* self)
{
    switch (self->statePhase) {
    case 0:
        self->busyUntil = gTime.prevTime + 1.0f;
        fn_800B6808(self, 5);
        break;
    case 5: {
        fn_800939F8(self, 0);
        float now = gTime.prevTime;
        if (now > self->busyUntil) {
            self->busyUntil = now + 1.0f;
            fn_8011B0F8(Target(self)->inventory, 1, 100.0f);
        }
        if (Target(self)->health <= 0.0f) {
            fn_802066D8(self, 0.0f);
            CEnemy_SetState(self, kStateDying);
        }
        break;
    }
    }
}

// Octopus: rises 5 m, flies to the avatar at 6 m/s and drops when it is nearly above it.
void fn_800CBC34(CEnemy* self)
{
    Vec3f v;
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        self->unk_A28 = 1;
        self->event = 0;
        self->unk_948 = self->CActor::pos.y;    // height of the start
        self->wantedYaw = self->targetYaw;
        self->turnOn = 1;
        self->unk_A34 = 0.0f;
        CActor_StartAnimation(self, 0x300, 1, 0, 0);
        fn_800B6808(self, 1);
        WaitForAnim(self);
        break;
    case 1:
        if (self->event == 0) {
            ZeroVec(v);
            SetY(v, 20.0f);
            self->event = 1;
            self->gravity = 0.0f;
            v = v * self->Rot();
            self->vel = v;
            break;
        }
        if (Y(self->CActor::pos) >= self->unk_948 + 5.0f) {
            SetY(self->CActor::pos, self->unk_948 + 5.0f);
            ZeroVec(v);
            self->vel = v;
        }
        if (self->targetDistSq > 2.0f) {
            self->unk_A28 = 1;
            self->turnOn = 1;
            self->wantedYaw = self->targetYaw;
            self->unk_A34 = 0.0f;
            self->moveOn = 1;
            self->wantedSpeed = 6.0f;
        } else {
            self->event = 0;
            fn_800B6808(self, 5);
        }
        break;
    case 5:
        if (self->event == 0) {
            self->event = 1;
            self->gravity = -9.81f;
            break;
        }
        if (self->onGround) {
            CEnemy_SetState(self, kStateIdle);
            WaitForAnim(self);
        } else {
            self->unk_A28 = 1;
            self->turnOn = 1;
            self->wantedYaw = self->targetYaw;
            self->unk_A34 = 0.0f;
            self->moveOn = 1;
            self->wantedSpeed = 6.0f;
        }
        break;
    }
}
}

// CEnemy::event of an angler in phase 5.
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
    fn_8010F408(avatar, &at, at.y + 1.0f);
    fn_8010F474(avatar, &at, 0.75f);
}

extern "C" {
// Angler that has swallowed the avatar, who loses 0.05 health and 100 juju every second. 16 hits without a pause of a second
// make the angler spit it out; with more than 50 juju the avatar can also blow the angler up by holding action 4 or the shift
// button for 2 seconds.
void fn_800CBED0(CEnemy* self)
{
    Vec3f v;
    if (self->unk_8F0 || CurrentAnim((CEnemy*)Target(self)) == 0x6F00) {
        CEnemy_SetState(self, kStateIdle);
        return;
    }
    AvatarInput* input = Target(self)->input;
    ControllerMap* controls = Controls(input);
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        if (gTime.mode) {
            controls->device->StopRumble(1);
            controls->device->StartRumbleFor(2000, 406, 0);
        }
        if (gWorld->setup->level == LEVEL_ST1N3) {
            fn_8003371C(&gVoiceOver, "DR3_300", 2);
            fn_8003371C(&gVoiceOver, "DR3_270", 2);
            fn_8003371C(&gVoiceOver, "DR3_280", 2);
            fn_8003371C(&gVoiceOver, "DR3_290", 2);
        }
        self->event = 0;
        self->wantedYaw = self->targetYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        CActor_StartAnimation(self, 0x800, 1, 0, 0);
        fn_800B6808(self, 1);
        WaitForAnim(self);
        break;
    case 1: {
        if ((self->target->ts->flags & kInstanceHidden) == 0) {
            Target(self)->Actor_v11(1);
            IgnoreActor(self, Interface(Target(self)));
            fn_80111894(Target(self), &self->CActor::pos, Target(self)->yaw);
            fn_8010F108(Target(self), 1);
            fn_8010F108(Target(self), 0);
            gWorld->inputDisabled = 1;
            input = Target(self)->input;
            RefreshPad(input);
            self->busyUntil = 0.0f;
            self->unk_948 = gTime.prevTime + 1.0f;
            self->respawnTime = 0.0f;
            self->gunkHits = 0;
            break;
        }
        float now = gTime.prevTime;
        if (now > self->unk_948) {
            self->unk_948 = now + 1.0f;
            fn_80115A54(Target(self), Target(self)->health - 0.05f);
            gWorld->hud->ShowHealth(0);
            fn_8011B0F8(Target(self)->inventory, 1, 100.0f);
            if (Target(self)->health <= 0.0f) {
                IgnoreActor(self, 0);
                gWorld->inputDisabled = 0;
                fn_8010F108(Target(self), 1);
                CEnemy_SetState(self, kStateIdle);
            }
        }
        // respawnTime is when the hits are forgotten, gunkHits counts them.
        if (IsActionPressed(controls, 1, 1)) {
            Vec3f pos = self->CActor::pos;
            pos.y += 0.7f;
            ParticleEffect_Spawn("NMAnglerInsideHit", &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            CActor_StartAnimation(self, 0xE00, 1, 0, 0);
            self->respawnTime = now + 1.0f;
            self->gunkHits++;
            if (self->gunkHits > 15) {
                self->event = kAnglerOpens;
                fn_800B6808(self, 5);
            }
        } else if (self->respawnTime != 0.0f && now > self->respawnTime) {
            self->respawnTime = 0.0f;
            self->gunkHits = 0;
            CActor_StartAnimation(self, 0xD00, 0, 0, 0);
        }
        if ((IsActionDown(controls, 4, 1) || IsActionDown(controls, ACTION_SHIFT, 1)) &&
            Target(self)->inventory->slots[AVATAR_ITEM_JUJU].amount > 50.0f) {
            if (self->busyUntil == 0.0f) {
                CActor_StartAnimation(self, 0xF00, 0, 0, 0);
                self->busyUntil = now + 2.0f;
            } else if (now > self->busyUntil) {
                CActor_StartAnimation(self, 0xC00, 0, 0, 0);
                fn_800B6808(self, 5);
                self->event = kAnglerExplodes;
                WaitForAnim(self);
            }
        } else if (self->busyUntil != 0.0f) {
            CActor_StartAnimation(self, 0x1000, 0, 0, 0);
            self->busyUntil = 0.0f;
        }
        break;
    }
    case 5:
        gWorld->inputDisabled = 0;
        if (self->event == kAnglerOpens) {
            self->event = kAnglerSpitsOut;
            CActor_StartAnimation(self, 0xA00, 1, 0, 0);
            WaitForAnim(self);
        } else if (self->event == kAnglerSpitsOut) {
            SetYZ(v, 0.0f, 5.5f);
            v = v * self->Rot();
            CAvatar* avatar = Target(self);
            v = v + self->Pos();
            fn_8010F108(avatar, 1);
            avatar->Actor_v11(0);
            PutDown(avatar, v);
            if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
            self->event = kAnglerLeaves;
            WaitForAnim(self);
        } else if (self->event == kAnglerExplodes) {
            Vec3f pos = self->CActor::pos;
            pos.y += 1.0f;
            Target(self)->Actor_v11(0);
            fn_8010F108(Target(self), 1);
            Sfx_Play3DAtPos("angler_explode", &self->CActor::pos, 0);
            ParticleEffect_Spawn("BarrelExp", &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            CActor_MarkForDeath(self, 0.0f);
        } else if (self->event == kAnglerLeaves) {
            Vec3f pos = self->CActor::pos;
            pos.y += 0.8f;
            NextNamedPoint(self);
            fn_800B6A34(self, 4);
            ParticleEffect_Spawn("NMAnglerFadeIn", &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            CEnemy_SetState(self, kStateIdle);
        }
        break;
    }
}

// Shaman: disappears and comes back at the place in aim, then returns to the state in event. With named points it turns to
// the next one first. A stationary shaman without such points stays where it is.
void fn_800CC7F8(CEnemy* self)
{
    if (self->busy) return;
    if (self->isStationary && !self->teleportPoints) {
        CEnemy_SetState(self, kStateIdle);
        return;
    }
    switch (self->statePhase) {
    case 0:
        fn_80252418(self);
        if (self->teleportPoints) {
            NextNamedPoint(self);
            TurnToward(self, *self->namedPoints[self->namedPoint]);
        }
        CActor_StartAnimation(self, 0xB00, 1, 0, 0);
        fn_800B6808(self, 1);
        WaitForAnim(self);
        break;
    case 1:
        self->moveOn = 0;
        CMover_MoveForward(self, 0.0f);
        if (self->unk_8F0) CEventDispatcher_SendTo(&gEvents, EVENT_TO_ACTORS | 0x148, 0, self, (void*)self->unk_8F0);
        fn_8023B16C((char*)self, &self->aim, &self->angles);
        CActor_StartAnimation(self, 0xB00, 1, 0, 0);
        fn_800B6808(self, 5);
        WaitForAnim(self);
        break;
    case 5:
        fn_802523D0(self);
        CEnemy_SetState(self, self->event);
        break;
    }
}

// Shaman that bursts: the model is replaced by its pieces, and it dies a second later.
void fn_800CC9C0(CEnemy* self)
{
    switch (self->statePhase) {
    case 0:
        fn_800D0D1C((char*)self);
        self->Actor_v11(1);
        fn_800D16B4(self, 1.0f);
        fn_80252418(self);
        self->vel = lbl_803D613C;
        self->respawnTime = gTime.prevTime + 1.0f;
        fn_800B6808(self, 1);
        break;
    case 1:
        if (self->respawnTime < gTime.prevTime) {
            CEnemy_SetState(self, kStateDying);
            self->stateFlags |= kShamanHasBurst;
        }
        break;
    }
}

// Grunt that a warrior (partner) carries: it takes part in the animation 0xB00 of the warrior. When it is thrown or falls off
// (0x1500, 0x1600) its box becomes small until it has landed.
void fn_800CCAB4(CEnemy* self)
{
    CEnemy* warrior = self->partner;
    Vec3f unused;       // the original has room for it
    if (self->busy) {
        if (gTime.prevTime - self->busySince > 6.0f) CEnemy_SetState(self, kStateIdle);
        return;
    }
    switch (self->statePhase) {
    case 0:
        self->event = CurrentAnim(self);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (CurrentAnim(self) == 0x1500 || CurrentAnim(self) == 0x1600) {
            fn_800D7AF4(self, 0.5f, 0.1f, 0.5f, -100.0f);
            self->gravity = -9.81f;
            fn_800B6808(self, 5);
            self->busy = 1;
            self->health = 1.2f;
            self->busySince = gTime.prevTime;
        } else {
            if (CurrentAnim(self) != self->event) CActor_StartAnimation(self, (U16)self->event, 1, 0, 0);
            if (CurrentAnim(warrior) == 0xB00) fn_802B01AC((char*)&self->ts->players[0], 1.0f);
            else fn_802B01AC((char*)&self->ts->players[0], 0.0f);
        }
        break;
    case 5:
        fn_800D7AF4(self, 0.5f, 0.8f, 0.5f, -100.0f);
        CEnemy_SetState(self, kStateIdle);
        break;
    }
}

// Grunt that a warrior (partner) picks up: waits for it, climbs onto it from its place and takes the pose for its number
// (event, from 1).
void fn_800CCC6C(CEnemy* self)
{
    CEnemy* warrior = self->partner;
    Vec3f v;
    if (CurrentAnim(self) == 0x1500 || CurrentAnim(self) == 0x1600) {
        ZeroVec(v);
        self->vel = v;
        self->moveOn = 0;
        CEnemy_SetState(self, kStateSpecialEnd);
        return;
    }
    if (self->busy) {
        if (gTime.prevTime - self->busySince > 6.0f) CEnemy_SetState(self, kStateIdle);
        return;
    }
    switch (self->statePhase) {
    case 0:
        self->moveOn = 0;
        self->wantedSpeed = 0.0f;
        CActor_StartAnimation(self, 0x100, 0, 0, 0);
        fn_800B6808(self, 4);
        break;
    case 4:
        // The warrior sets phase 1.
        if (warrior && warrior->state != kStateSpecial) CEnemy_SetState(self, kStateIdle);
        break;
    case 1:
        self->rot.Assign(warrior->rot);
        self->CActor::pos = warrior->CActor::pos;
        CActor_StartAnimation(self, 0xE00, 0, 0, 0);
        fn_800B6808(self, 5);
        WaitForAnim(self);
        break;
    case 5:
        if (CurrentAnim(self) == 0xF00 || CurrentAnim(self) == 0x1100 || CurrentAnim(self) == 0x1300) {
            switch (self->event) {
            case 1: CActor_StartAnimation(self, 0x1000, 1, 0, 0); break;
            case 2: CActor_StartAnimation(self, 0x1200, 1, 0, 0); break;
            case 3: CActor_StartAnimation(self, 0x1400, 1, 0, 0); break;
            }
            CEnemy_SetState(self, kStateSpecialEnd);
        } else {
            ZeroVec(v);
            self->gravity = 0.0f;
            self->onGround = 0;
            self->ts->scriptFlags &= ~0x10000000;
            switch (self->event) {
            case 1: CActor_StartAnimation(self, 0xF00, 0, 0, 0); break;
            case 2: CActor_StartAnimation(self, 0x1100, 0, 0, 0); break;
            case 3: CActor_StartAnimation(self, 0x1300, 0, 0, 0); break;
            }
            WaitForAnim(self);
        }
        break;
    }
}

// Warrior: goes to a grunt (partner), picks it up when it is within 2 m and ties it to the bone for riders. Gives up when the
// way is blocked or the grunt is more than 10 m away.
void fn_800CCF98(CEnemy* self)
{
    if (self->busy) {
        if (gGame->cutscenePlayer->flags & kCutsceneRunning) {
            self->busy = 0;
            CEnemy_SetState(self, kStateIdle);
        }
        return;
    }
    TurnToward(self, self->partner->CActor::pos);
    switch (self->statePhase) {
    case 0:
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = Abs(self->aimTurn) * 0.125f;
        self->unk_A28 = 1;
        CActor_StartAnimation(self, 0x600, 0, 0, 0);
        fn_800B6808(self, 1);
        WaitForAnim(self);
        break;
    case 1: {
        float distSq = LenSq(self->Pos() - self->partner->CActor::pos);
        if (distSq > 4.0f) {
            if (CurrentAnim(self) != 0x200 && CurrentAnim(self) != 0xA00) CActor_StartAnimation(self, 0x200, 1, 0, 0);
            self->moveOn = 1;
            self->wantedSpeed = 2.5f;
        }
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        if (fn_800D5BC8(self, 1.5f)) {
            self->teleportPoints = 0;       // for a warrior: collects grunts
            self->moveOn = 0;
            CMover_MoveForward(self, 0.0f);
            CEnemy_SetState(self, kStateIdle);
            break;
        }
        if (distSq > 100.0f) {
            CEnemy_SetState(self, kStateIdle);
            break;
        }
        if (distSq < 4.0f || CurrentAnim(self) == 0xA00) {
            if (CurrentAnim(self) != 0xA00) {
                CMover_MoveForward(self, 0.0f);
                self->moveOn = 0;
                CActor_StartAnimation(self, 0xA00, 1, 0, 0);
                WaitForAnim(self);
            } else {
                CEnemy* grunt = self->partner;
                ActorInterface& body = *self;
                IgnoreActor(grunt, &body);
                grunt->CActor::pos = self->CActor::pos;
                fn_80250BD4(grunt, self);
                fn_800B6808(grunt, 1);
                // gunkHits is the number of helpers here.
                self->helpers[self->gunkHits] = grunt;
                self->gunkHits++;
                fn_800B6830(grunt, self);
                fn_800B6838((char*)grunt, self->gunkHits);
                CMover_MoveForward(self, 0.0f);
                self->moveOn = 0;
                fn_800B6808(self, 5);
                WaitForAnim(self);
            }
        }
        break;
    }
    case 5:
        if (!self->trails[self->gunkHits - 1]) {
            U8 bone;
            CActor_GetBoneMatrix(self, "riderbone", &bone);
            self->trails[self->gunkHits - 1] = fn_8028646C(self->partner, self, fn_8023B9D0(self, bone), 0, 0.0f, 0.0f);
            WaitForAnim(self);
        } else {
            CEnemy_SetState(self, kStateIdle);
        }
        break;
    }
}

// State "holdingbridge": only an animation.
void fn_800CD408(CEnemy* self)
{
    if (self->statePhase == 0) {
        CActor_StartAnimation(self, 0x1800, 1, 0, 0);
        fn_800B6808(self, 1);
    }
}

// State "jumptopoint": jumps to the point in effectPos, turns to the nearest avatar after the landing and unlocks the state.
void fn_800CD45C(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0: {
        if (self->kind == ENEMY_GRUNT) CActor_StartAnimation(self, 0x1600, 0, 0, 0);
        Vec3f* vel = &self->vel;
        float up = RANDOM(4.0f, 6.0f);
        vel->Set(0.0f, up, 0.0f);
        fn_801B6534(&self->ballistic, &self->CActor::pos, &self->effectPos, vel, 0, 0, self->gravity);
        TurnToward(self, self->effectPos);
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = 0.25f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        self->statePhase = 1;
        break;
    }
    case 1: {
        if (!self->onGround) return;
        self->vel = lbl_803D613C;
        Vec3f point = self->CActor::pos;
        point = ((CActor*)fn_80118788(&point))->pos;
        CEnemy_TurnToward(self, &point);
        self->wantedYaw = self->aimYaw;
        self->unk_A28 = 1;
        self->turnOn = 1;
        switch (self->kind) {
        case ENEMY_GRUNT:
            CActor_StartAnimation(self, 0x400, 1, 0, 0);
            WaitForAnim(self);
            self->unk_A34 = Abs(self->aimTurn) * (1.0f / 9.0f);
            break;
        case ENEMY_WARRIOR:
            CActor_StartAnimation(self, 0x600, 1, 0, 0);
            WaitForAnim(self);
            self->unk_A34 = Abs(self->aimTurn) * (1.0f / 8.0f);
            break;
        }
        fn_800B6808(self, 5);
        break;
    }
    case 5:
        self->stateLocked = 0;
        CEnemy_SetState(self, kStateIdle);
        break;
    }
}

// State "freeze": stands still and is not updated any more.
void fn_800CD6BC(CEnemy* self)
{
    if (self->statePhase) return;
    switch (self->kind) {
    case ENEMY_GRUNT:
        CActor_StartAnimation(self, 0x800, 1, 0, 0);
        break;
    case ENEMY_SHAMAN:
        CActor_StartAnimation(self, 0x400, 1, 0, 0);
        break;
    }
    self->moveOn = 0;
    self->turnOn = 0;
    fn_8020B5C8(self, 1);
    fn_801E3D78(self, 1);
    self->envActive = 0;
    self->envActiveLocked = 1;
    CSimple_UpdateCollisionMask(self);
    fn_800B6808(self, 1);
}

// State "AttackActor": the actor to attack is in partner. Runs the attack for the kind of the enemy.
void fn_800CD780(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_IMP: fn_800CDC4C(self); break;
    case ENEMY_STALKER: fn_800CDA28(self); break;
    case ENEMY_SPIDER: fn_800CD7D8(self); break;
    }
}

// Spider: hits with the right hand in the first 15 frames of the attack, then with the left one.
void fn_800CD7D8(CEnemy* self)
{
    ts_Actor* ts = self->ts;
    if (ts->threads[TS_THREAD_ANIM]->label == 0x300) {
        if (GetFrame(&ts->players[0]) >= 15) self->fireBone = kPartHandLeft;
        else self->fireBone = kPartHandRight;
    }
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        self->event = 0;
        TurnToward(self, self->partner->CActor::pos);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (!self->event) {
            self->unk_A28 = 1;
            self->turnOn = 1;
            self->wantedYaw = self->aimYaw;
            self->unk_A34 = 0.25f;
            CActor_StartAnimation(self, 0xB00, 1, 0, 0);
            self->event = 1;
        } else {
            TurnToward(self, self->partner->CActor::pos);
            self->wantedSpeed = 3.0f;
            self->wantedYaw = self->aimYaw;
            self->moveOn = 1;
            self->unk_A28 = 1;
            self->turnOn = 1;
            self->unk_A34 = 0.0f;
            if (self->aimDistSq <= self->attackRangeSq) {
                self->moveOn = 0;
                CMover_MoveForward(self, 0.0f);
                fn_800B6808(self, 5);
                self->event = 2;
            }
        }
        break;
    case 5:
        TurnToward(self, self->partner->CActor::pos);
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        if (self->aimDistSq > self->attackRangeSq + 1.5f) {
            fn_800B6808(self, 0);
        } else {
            CActor_StartAnimation(self, 0x300, 1, 0, 0);
            WaitForAnim(self);
        }
        break;
    }
}

// Stalker: walks to the actor at 1 m/s and hits with the right hand.
void fn_800CDA28(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        self->event = 0;
        TurnToward(self, self->partner->CActor::pos);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (!self->event) {
            self->unk_A28 = 1;
            self->turnOn = 1;
            self->wantedYaw = self->aimYaw;
            self->unk_A34 = 0.25f;
            CActor_StartAnimation(self, 0x900, 1, 0, 0);
            self->event = 1;
        } else {
            TurnToward(self, self->partner->CActor::pos);
            self->wantedSpeed = 1.0f;
            self->wantedYaw = self->aimYaw;
            self->moveOn = 1;
            self->unk_A28 = 1;
            self->turnOn = 1;
            self->unk_A34 = 0.0f;
            if (self->aimDistSq <= self->attackRangeSq) {
                self->moveOn = 0;
                CMover_MoveForward(self, 0.0f);
                fn_800B6808(self, 5);
                self->event = 2;
            }
        }
        break;
    case 5:
        TurnToward(self, self->partner->CActor::pos);
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        if (self->aimDistSq > self->attackRangeSq + 1.5f) {
            fn_800B6808(self, 0);
        } else {
            self->fireBone = kPartHandRight;
            CActor_StartAnimation(self, 0x500, 1, 0, 0);
            WaitForAnim(self);
        }
        break;
    }
}

// Imp: runs to the actor at 4.83 m/s and attacks. The part that hits depends on the animation.
void fn_800CDC4C(CEnemy* self)
{
    switch (CurrentAnim(self)) {
    case 0xA00: self->fireBone = kPartFootLeft; break;
    case 0xB00: self->fireBone = kPartHandLeft; break;
    case 0x900: self->fireBone = kPartJaw; break;
    default: self->fireBone = kPartJaw; break;
    }
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        self->event = 0;
        TurnToward(self, self->partner->CActor::pos);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (!self->event) {
            self->unk_A28 = 1;
            self->turnOn = 1;
            self->wantedYaw = self->aimYaw;
            self->unk_A34 = 0.25f;
            CActor_StartAnimation(self, 0x200, 1, 0, 0);
            self->event = 1;
        } else {
            TurnToward(self, self->partner->CActor::pos);
            self->wantedSpeed = 4.83f;
            self->wantedYaw = self->aimYaw;
            self->moveOn = 1;
            self->unk_A28 = 1;
            self->turnOn = 1;
            self->unk_A34 = 0.0f;
            if (self->aimDistSq <= self->attackRangeSq) {
                self->moveOn = 0;
                CMover_MoveForward(self, 0.0f);
                fn_800B6808(self, 5);
                self->event = 2;
            }
        }
        break;
    case 5:
        TurnToward(self, self->partner->CActor::pos);
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        if (self->aimDistSq > self->attackRangeSq + 1.5f) {
            fn_800B6808(self, 0);
        } else {
            CActor_StartAnimation(self, 0x800, 1, 0, 0);
            WaitForAnim(self);
        }
        break;
    }
}
}
