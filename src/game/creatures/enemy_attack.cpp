// The attack state of each kind of enemy, and the state after an attack that some kinds have.
#define OWNS_800C018C
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/model.h"
#include "game/script.h"

// CEnemy::state, the ones used here.
enum {
    kEnemyIdle = 1,
    kEnemyAlert = 2,
    kEnemyAttack = 3,
    kEnemyDead = 5,
    kEnemyApproach = 7,
    kEnemyHelpPartner = 10,
    kEnemyAfterAttack = 15,
    kEnemyTeleport = 16             // continues with the state in CEnemy::event; a puffer holds its target in it
};

// Squared distances of the target.
const float kFollowDistSq = 150.0f;     // beyond it an enemy becomes idle after an attack, below it approaches again
const float kLostDistSq = 1000000.0f;   // beyond it a puffer gives up

extern "C" {
Vec3f BoneWorldPosition(CActor* actor, int bone) asm("fn_8023BF5C");
unsigned AnimationFrame(AnimPlayer* player) asm("fn_802AFFB4");

void fn_800C0280(CEnemy* self);
void fn_800C0438(CEnemy* self);
void fn_800C068C(CEnemy* self);
void fn_800C08D8(CEnemy* self);
void fn_800C0EF4(CEnemy* self);
void fn_800C1004(CEnemy* self);
void fn_800C1138(CEnemy* self);
void fn_800C127C(CEnemy* self);
void fn_800C14EC(CEnemy* self);
void fn_800C171C(CEnemy* self);
void fn_800C1828(CEnemy* self);
void fn_800C1974(CEnemy* self);
void fn_800C1C58(CEnemy* self);
void fn_800C1C7C(CEnemy* self);
void fn_800C1CA0(CEnemy* self);
void fn_800C1CC4(CEnemy* self);
void fn_800C1D88(CEnemy* self);
}

static inline CAvatar* Target(CEnemy* self) { return (CAvatar*)(CActor*)self->target; }
static inline void SetVel(CEnemy* self, const Vec3f& v) { self->vel = v; }

// The enemy waits until its animation is over.
static inline void SetBusy(CEnemy* self)
{
    self->busy = 1;
    self->busySince = gTime.prevTime;
}

// Turns to the target within this time, at once for 0.
static inline void FaceTarget(CEnemy* self, float seconds)
{
    self->wantedYaw = self->targetYaw;
    self->unk_A34 = seconds;
    self->unk_A28 = 1;
    self->turnOn = 1;
}

extern "C" {
// Attack state: one step for the kind of the enemy.
void fn_800C018C(CEnemy* self)
{
    Vec3f unused;                   // the original has room for it
    switch (self->kind) {
    case ENEMY_WARRIOR: fn_800C1974(self); break;
    case ENEMY_GRUNT: fn_800C171C(self); break;
    case ENEMY_SHAMAN: fn_800C14EC(self); break;
    case ENEMY_IMP: fn_800C1828(self); break;
    case ENEMY_OCTOPUS: fn_800C127C(self); break;
    case ENEMY_SPIDER: fn_800C1138(self); break;
    case ENEMY_SPIDER_ANG: fn_800C1004(self); break;
    case ENEMY_ANGLER: fn_800C0EF4(self); break;
    case ENEMY_PUFFER: fn_800C08D8(self); break;
    case ENEMY_STALKER: fn_800C068C(self); break;
    case ENEMY_SPAWNER: fn_800C0438(self); break;
    case ENEMY_HAPPY: fn_800C0280(self); break;
    }
}

// Happy: attacks in the direction of its aim for 4 seconds with the setting bHappyAttacks, 3 seconds without. In the second
// case the partner is a power tower: it repeats the attack until the script variable numGunkHit of the tower is negative.
void fn_800C0280(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0: {
        if (self->teleportPoints) self->busyUntil = gTime.time + 4.0f;
        else self->busyUntil = gTime.time + 3.0f;
        Vec3f to;
        to = self->aim;
        CEnemy_TurnToward(self, &to);
        self->turnOn = 1;
        self->unk_A28 = 1;
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = 0.1f;
        CActor_StartAnimation(self, 0x200, 1, 0, 0);
        fn_800B6808(self, 1);
        SetBusy(self);
        break;
    }
    case 1:
        if (self->teleportPoints) {
            if (self->busyUntil < gTime.time) CEnemy_SetState(self, kEnemyApproach);
        } else if (self->partner && self->partner->actorType == ACTOR_POWERTOWER) {
            if (ts_GetVarInt(self->partner->ts, 3, "numGunkHit") < 0) {
                CEnemy_SetState(self, kEnemyDead);
                self->patrol = 0;
            } else if (self->busyUntil < gTime.time) {
                fn_800B6808(self, 0);
            }
        } else {
            CEnemy_SetState(self, kEnemyIdle);
        }
        break;
    case 2:
        break;
    }
}

// Spawner: like the octopus, but it does no damage and gives up as soon as the target is out of its attack range.
void fn_800C0438(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 2:
        break;
    case 0:
        self->unk_A28 = 1;
        self->event = 0;
        self->wantedYaw = self->targetYaw;
        self->unk_A34 = 0.0f;
        self->wantedSpeed = 10.0f;
        self->turnOn = 1;
        self->busyUntil = gTime.prevTime + 2.0f;
        self->unk_AC4 = 1;
        fn_800B6808(self, 1);
        break;
    case 1:
        if (self->targetDistSq > self->attackRangeSq || self->busyUntil < gTime.prevTime) {
            self->unk_AC4 = 0;
            CEnemy_SetState(self, kEnemyApproach);
        }
        if (self->event) {
            CAvatar* avatar = Target(self);
            self->event = 0;
            Sfx_Play3DAtPos("spawner_hit_tak", &self->CActor::pos, 0);
            Vec3f to;
            ZeroVec(to);
            to.x = -8.0f;
            SetY(to, 1.0f);
            to = to * self->rot;
            to = to + self->goal;
            fn_8010F408(avatar, &to, Y(to) + 1.0f);
            fn_8010F474(avatar, &to, 0.75f);
            if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
        }
        if (self->vel.y > 0.1f) self->gravity = -9.0f;
        break;
    }
}

// Stalker: swings (animation 0x600) at a target within 2 units, otherwise strikes from farther away (0x500). When the
// target is dead it becomes visible again.
void fn_800C068C(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        if (self->effects[0]) {
            ParticleEmitter_Kill((void*)self->effects[0]);
            self->effects[0] = 0;
        }
        self->unk_A34 = 0.05f;
        self->wantedYaw = self->targetYaw;
        self->unk_A28 = 1;
        self->turnOn = 1;
        if (self->targetDistSq > 4.0f) {
            self->fireBone = 1;
            CActor_StartAnimation(self, 0x500, 1, 0, 0);
        } else {
            self->fireBone = 13;
            fn_800939CC(self, 25);
            CActor_StartAnimation(self, 0x600, 1, 0, 0);
        }
        fn_800B6808(self, 1);
        SetBusy(self);
        break;
    case 1:
        FaceTarget(self, 0.05f);
        fn_800B5FAC(self);
        if (Target(self)->health <= 0.0f) {
            if (self->phasingState) fn_800B6A34(self, 0);
            fn_800B6808(self, 5);
        } else if (self->targetDistSq <= self->attackRangeSq) {
            fn_800B6808(self, 0);
            break;
        } else if (self->targetDistSq > kFollowDistSq) {
            CEnemy_SetState(self, kEnemyIdle);
        } else {
            CEnemy_SetState(self, kEnemyApproach);
        }
        if (self->ts->threads[0]->label == 0x600) SetBusy(self);
        break;
    case 5:
        CActor_StartAnimation(self, 0xC00, 0, 0, 0);
        if (Target(self)->health > 0.0f) {
            if (self->targetDistSq > kFollowDistSq) CEnemy_SetState(self, kEnemyIdle);
            else CEnemy_SetState(self, kEnemyApproach);
        }
        break;
    }
}

// Puffer: drops onto the head of the player and holds it, unless the player already has something in CAvatar::held; the head
// shrinks to a tenth. Near the ground without a catch it goes on to the state after the attack, which takes it up again.
void fn_800C08D8(CEnemy* self)
{
    if (self->targetDistSq > kLostDistSq) {
        if (self->envActiveLocked) self->envActiveLocked = 0;
        CEnemy_SetState(self, kEnemyIdle);
        return;
    }
    int head = CActor_GetBoneMatrixAlt(self->target, "head");
    self->aim = BoneWorldPosition(self->target, head);
    Vec3f d = self->aim - self->Pos();
    Vec3f v = d;
    float dy = Y(d);
    SetY(d, 0.0f);
    // Towards the head while it is above it and within 0.8 of its axis, otherwise straight down.
    if (dy <= 0.0f && LenSq(d) < 0.64000005f) {
        v.Normalize();
        v *= 20.0f;
        SetVel(self, v);
    } else {
        ZeroVec(v);
        SetY(v, -20.0f);
        SetVel(self, v);
    }
    switch (self->statePhase) {
    case 2:
        break;
    case 0:
        self->effects[0] = (U32)ParticleEmitter_Create("PufferTrail", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
        fn_800D7AF4(self, 1.0f, 0.25f, 1.0f, -100.0f);
        fn_802066D8(self, 0.0f);
        fn_800B6808(self, 1);
        self->envActive = 1;
        self->envActiveLocked = 1;
        CSimple_UpdateCollisionMask(self);
        break;
    case 1:
        if (DistSq(self->CActor::pos, self->aim) < 0.1f) {
            if (Target(self)->held == 0) {
                if ((S16)ts_GetCurrentScript((char*)(ts_Actor*)self->target->ts, 0) == 0x4400) {
                    ZeroVec(v);
                    SetY(v, -20.0f);
                    SetVel(self, v);
                    break;
                }
                ZeroVec(v);
                SetVel(self, v);
                if (self->effects[0]) ParticleEmitter_Kill((void*)self->effects[0]);
                self->fireBone = 13;
                fn_800939F8(self, 1);
                CActor_StartAnimation(self, 0x500, 0, 0, 0);
                self->trails[0] = fn_8028646C(self, self->target, fn_8023B9D0(self, head), 1, 0.0f, 0.0f);
                fn_8028775C((unsigned)PORT_ADDR(self->trails[0]));
                Target(self)->headScale = 0.1f;
                Target(self)->headScaleRest = 0.1f;
                Target(self)->unk_6374 = 0;
                Target(self)->held = self;
                self->holding = 1;
                SceneMgr__ReattachInstance(self->ts, 0);
                ZeroVec(v);
                SetVel(self, v);
                fn_800D7AF4(self, 1.0f, 1.0f, 1.0f, -100.0f);
                CEnemy_SetState(self, kEnemyTeleport);
                if (self->envActiveLocked) self->envActiveLocked = 0;
                break;
            }
        }
        if (fn_800D3B44(self) > 0.1f) break;
        ZeroVec(v);
        SetVel(self, v);
        if (self->effects[0]) ParticleEmitter_Kill((void*)self->effects[0]);
        CEnemy_SetState(self, kEnemyAfterAttack);
        if (self->envActiveLocked) self->envActiveLocked = 0;
        break;
    }
}

// Angler.
void fn_800C0EF4(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        self->wantedYaw = self->targetYaw;
        self->fireBone = 0;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        CActor_StartAnimation(self, 0xB00, 1, 0, 0);
        fn_800B6808(self, 1);
        SetBusy(self);
        break;
    case 2:
        break;
    case 1:
        FaceTarget(self, 0.0f);
        if (self->targetDistSq <= self->attackRangeSq) fn_800B6808(self, 0);
        else if (self->targetDistSq > kFollowDistSq) CEnemy_SetState(self, kEnemyIdle);
        else CEnemy_SetState(self, kEnemyApproach);
        break;
    }
}

// Spider of the kind ENEMY_SPIDER_ANG.
void fn_800C1004(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        FaceTarget(self, 0.0f);
        CActor_StartAnimation(self, 0x200, 1, 0, 0);
        fn_800B6808(self, 1);
        break;
    case 1:
        fn_800B6808(self, 5);
        SetBusy(self);
        break;
    case 5:
        FaceTarget(self, 0.0f);
        if (self->targetDistSq <= self->attackRangeSq) fn_800B6808(self, 0);
        else if (self->targetDistSq > kFollowDistSq) CEnemy_SetState(self, kEnemyIdle);
        else CEnemy_SetState(self, kEnemyApproach);
        break;
    }
}

// Spider: fireBone is 1 up to frame 14 of the animation and 0 after it.
void fn_800C1138(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        FaceTarget(self, 0.0f);
        CActor_StartAnimation(self, 0x200, 1, 0, 0);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (AnimationFrame(&self->ts->players[0]) > 14) {
            if (AnimationFrame(&self->ts->players[0]) > 33) {
                fn_800B6808(self, 5);
                SetBusy(self);
            }
            self->fireBone = 0;
        } else {
            self->fireBone = 1;
        }
        break;
    case 5:
        FaceTarget(self, 0.0f);
        if (self->targetDistSq <= self->attackRangeSq) fn_800B6808(self, 0);
        else CEnemy_SetState(self, kEnemyApproach);
        break;
    }
}

// Octopus: has 2 seconds to hit the player (CEnemy::event). A hit takes 0.1 of the health and makes the player jump to a
// point 8 units to the side.
void fn_800C127C(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 2:
        break;
    case 0:
        self->unk_A28 = 1;
        self->event = 0;
        self->wantedYaw = self->targetYaw;
        self->unk_A34 = 0.0f;
        self->wantedSpeed = 10.0f;
        self->turnOn = 1;
        self->busyUntil = gTime.prevTime + 2.0f;
        self->unk_AC4 = 1;
        fn_800B6808(self, 1);
        break;
    case 1:
        if (self->targetDistSq > self->attackRangeSq + 25.0f || self->busyUntil < gTime.prevTime) {
            self->unk_AC4 = 0;
            CEnemy_SetState(self, kEnemyApproach);
        }
        if (self->event == 1) {
            CAvatar* avatar = Target(self);
            self->event = 0;
            Sfx_Play3DAtPos("octopus_hit_tak", &self->CActor::pos, 0);
            fn_80115880(avatar, -0.1f);
            Vec3f to;
            ZeroVec(to);
            to.x = -8.0f;
            SetY(to, 1.0f);
            to = to * self->rot;
            to = to + self->goal;
            fn_8010F408(avatar, &to, Y(to) + 1.0f);
            fn_8010F474(avatar, &to, 0.75f);
            if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
            if (self->vel.y > 0.1f) self->gravity = -9.0f;
        }
        break;
    }
}

// Shaman: teleports away from a target within 4 units if it can and then attacks from there. Between two attacks it looks
// for a dead member of its group to help.
void fn_800C14EC(CEnemy* self)
{
    if (self->teleportPoints && self->targetDistSq < 16.0f) {
        self->event = kEnemyAttack;
        CEnemy_SetState(self, kEnemyTeleport);
        return;
    }
    if (self->busy) return;
    switch (self->statePhase) {
    case 0: {
        FaceTarget(self, 0.05f);
        Vec3f to;
        to = self->goal;
        CEnemy_TurnToward(self, &to);
        AddY(self->aim, 1.0f);
        CActor_StartAnimation(self, 0x900, 1, 0, 0);
        fn_800B6808(self, 1);
        SetBusy(self);
        break;
    }
    case 2:
        break;
    case 1: {
        if (Target(self)->health <= 0.0f) {
            CActor_StartAnimation(self, 0xC00, 0, 0, 0);
            return;
        }
        CEnemy* dead;
        if (self->group) dead = (CEnemy*)fn_800DA5B8(self->group, self, kEnemyDead);
        else dead = 0;
        if (dead && dead->statePhase == 5) {
            self->partner = dead;
            CEnemy_SetState(self, kEnemyHelpPartner);
            return;
        }
        if (self->targetDistSq > kFollowDistSq || self->goal.y - self->CActor::pos.y > 5.0f) {
            if (self->group) fn_800DA1F0(self->group, self);
            CEnemy_SetState(self, kEnemyIdle);
        } else if (self->targetDistSq <= self->attackRangeSq) {
            fn_800B6808(self, 0);
        } else {
            if (self->group) fn_800DA1F0(self->group, self);
            CEnemy_SetState(self, kEnemyApproach);
        }
        break;
    }
    }
}

// Grunt. It sets a new yaw but not turnOn.
void fn_800C171C(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        self->wantedYaw = self->targetYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        CActor_StartAnimation(self, 0x500, 1, 0, 0);
        fn_800B6808(self, 1);
        SetBusy(self);
        break;
    case 2:
        break;
    case 1:
        if (Target(self)->health <= 0.0f) {
            CActor_StartAnimation(self, 0xD00, 0, 0, 0);
            break;
        }
        self->wantedYaw = self->targetYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        if (self->targetDistSq <= self->attackRangeSq) fn_800B6808(self, 0);
        else CEnemy_SetState(self, kEnemyApproach);
        break;
    }
}

// Imp: the bone that hits depends on the animation that the script chose.
void fn_800C1828(CEnemy* self)
{
    switch (self->ts->threads[0]->label) {
    case 0x900: self->fireBone = 13; break;
    case 0xA00: self->fireBone = 20; break;
    case 0xB00: self->fireBone = 0; break;
    default: self->fireBone = 13; break;
    }
    if (self->busy) return;
    switch (self->statePhase) {
    case 2:
        break;
    case 0:
        self->wantedYaw = self->targetYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        CActor_StartAnimation(self, 0x800, 1, 0, 0);
        fn_800B6808(self, 1);
        SetBusy(self);
        break;
    case 1:
        if (Target(self)->health <= 0.0f) {
            CEnemy_SetState(self, kEnemyIdle);
            break;
        }
        FaceTarget(self, 0.0f);
        if (self->targetDistSq <= self->attackRangeSq) fn_800B6808(self, 0);
        else CEnemy_SetState(self, kEnemyApproach);
        break;
    }
}

// Warrior: swings its club, turns to the target and makes a shock wave where the end of the club hits the ground.
void fn_800C1974(CEnemy* self)
{
    if (self->busy) {
        if (self->armed) fn_800939F8(self, 1);
        if (self->event == 1) {
            self->event = 0;
            Sfx_Play3DAtPos("warrior_mace_hit", &self->CActor::pos, 0);
        }
        return;
    }
    switch (self->statePhase) {
    case 0:
        self->event = 0;
        self->armed = 0;
        if (self->ts->threads[0]->label == 0xB00) CActor_StartAnimation(self, 0xC00, 1, 0, 0);
        else CActor_StartAnimation(self, 0x800, 1, 0, 0);
        fn_800B6808(self, 1);
        SetBusy(self);
        break;
    case 1: {
        Vec3f to;
        to = self->goal;
        CEnemy_TurnToward(self, &to);
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = 0.2f;
        self->unk_A28 = 1;
        CActor_StartAnimation(self, 0x900, 0, 0, 0);
        fn_800B6808(self, 5);
        SetBusy(self);
        break;
    }
    case 5:
        if (self->ts->threads[0]->label == 0x700) {
            Vec3f at;
            at = CActor_GetBonePos(self, ((Bone*)fn_8023B9F8(self, "club3"))->b.id);
            Self(at).y -= 0.25f;
            fn_800B5F04(self);
            fn_800D31D8(self, &at, 2.5f, 1.5f);
            CEnemy_SetState(self, kEnemyAfterAttack);
            SetBusy(self);
        } else {
            CActor_StartAnimation(self, 0x700, 0, 0, 0);
            FaceTarget(self, 0.25f);
            SetBusy(self);
        }
        break;
    }
}

// State after an attack: one step for the kind of the enemy.
void fn_800C1BE0(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_WARRIOR: fn_800C1CC4(self); break;
    case ENEMY_OCTOPUS: fn_800C1CA0(self); break;
    case ENEMY_SPIDER: fn_800C1C7C(self); break;
    case ENEMY_SPIDER_ANG: fn_800C1C58(self); break;
    case ENEMY_PUFFER: fn_800C1D88(self); break;
    }
}

// ENEMY_SPIDER_ANG
void fn_800C1C58(CEnemy* self) { CEnemy_SetState(self, kEnemyIdle); }

// ENEMY_SPIDER
void fn_800C1C7C(CEnemy* self) { CEnemy_SetState(self, kEnemyIdle); }

// ENEMY_OCTOPUS
void fn_800C1CA0(CEnemy* self) { CEnemy_SetState(self, kEnemyIdle); }

// Warrior: recovers and throws off one of the creatures that it holds.
void fn_800C1CC4(CEnemy* self)
{
    Vec3f unused;                   // the original has room for it
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        CActor_StartAnimation(self, 0x1000, 0, 0, 0);
        fn_800B6808(self, 1);
        SetBusy(self);
        break;
    case 1:
        fn_800D3024(self);
        fn_800B6808(self, 5);
        SetBusy(self);
        break;
    case 5:
        CEnemy_SetState(self, kEnemyIdle);
        break;
    }
}

// Puffer: leaps up from the ground at 16 units per second, slows down by 30 units per second squared, and is alert again a
// second after the leap.
void fn_800C1D88(CEnemy* self)
{
    if (self->targetDistSq > kLostDistSq) {
        CEnemy_SetState(self, kEnemyIdle);
        return;
    }
    if (self->busy) {
        if (self->statePhase == 3) {
            Vec3f v;
            float y = Y(self->vel) - gTime.dt * 30.0f;
            ZeroVec(v);
            SetY(v, y);
            self->vel = v;
        }
        return;
    }
    switch (self->statePhase) {
    case 0:
        fn_802066D8(self, 0.0f);
        CActor_StartAnimation(self, 0x800, 1, 0, 0);
        fn_800B6808(self, 1);
        SetBusy(self);
        break;
    case 1: {
        Vec3f v;
        ZeroVec(v);
        SetY(v, 16.0f);
        self->vel = v;
        fn_800B6808(self, 3);
        SetBusy(self);
        break;
    }
    case 3:
        fn_800D7AF4(self, 1.0f, 1.0f, 1.0f, -100.0f);
        self->vel = Vec3f(0.0f, 0.0f, 0.0f);
        fn_800B6808(self, 5);
        self->busyUntil = gTime.time + 1.0f;
        break;
    case 5:
        if (self->busyUntil < gTime.time) CEnemy_SetState(self, kEnemyAlert);
        break;
    }
}
}
