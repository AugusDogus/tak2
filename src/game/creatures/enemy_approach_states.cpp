// States 7 to 10 of the enemies: coming near the target, no place in the group, backing away, and going to help a partner.
#define OWNS_800BCB3C
#include "game/functions.h"
#include "math/geom.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/query.h"
#include "game/script.h"

// CEnemy::state
enum {
    kEnemyIdle = 1,
    kEnemyAlert = 2,
    kEnemyAttack = 3,
    kEnemyDead = 5,
    kEnemyNoPlace = 8,              // the group has no free place around the target
    kEnemyBackAway = 9,
    kEnemyCast = 12,                // a shaman acts on its partner, CEnemy::event says how
    kEnemyTeleport = 16             // CEnemy::event is the state that follows
};

// CEnemy::event in kEnemyCast
enum { kCastShield = 0, kCastRevive = 3 };

extern "C" {
extern S32 lbl_80405F88;            // seed of the random numbers

void* CreateEmitter(const char* name, Vec3f* pos, Vec3f* vel, Vec3f* accel, int, int, int, int, int) asm("ParticleEmitter_Create");

void fn_800BCC28(CEnemy* self);
void fn_800BCF88(CEnemy* self);
void fn_800BD158(CEnemy* self);
void fn_800BD370(CEnemy* self);
void fn_800BD594(CEnemy* self);
void fn_800BDC14(CEnemy* self);
void fn_800BDEAC(CEnemy* self);
void fn_800BE580(CEnemy* self);
void fn_800BEAEC(CEnemy* self);
void fn_800BEE90(CEnemy* self);
void fn_800BF710(CEnemy* self);
void fn_800BF974(CEnemy* self);
void fn_800BFC74(CEnemy* self);
}

// Nothing happens in the state until the animation that was started sends its event.
static inline void WaitForAnimation(CEnemy* self)
{
    self->busy = 1;
    self->busySince = gTime.prevTime;
}
static inline CAvatar* Target(CEnemy* self) { return (CAvatar*)(CActor*)self->target; }
static inline int CurrentAnim(CEnemy* self) { return self->ts->threads[TS_THREAD_ANIM]->label; }
static inline const Vec3f& Aim(const CEnemy* self) { return self->aim; }
static inline void SetVel(CEnemy* self, const Vec3f& vel) { self->vel = vel; }
static inline void Stop(CEnemy* self) { self->vel = Vec3f(0.0f, 0.0f, 0.0f); }

extern "C" {
// State 7: comes near enough to the target to attack.
void fn_800BCB3C(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_SHAMAN: fn_800BEE90(self); break;
    case ENEMY_WARRIOR: fn_800BF710(self); break;
    case ENEMY_STALKER: fn_800BEAEC(self); break;
    case ENEMY_GRUNT:
    case ENEMY_IMP: fn_800BE580(self); break;
    case ENEMY_PUFFER: fn_800BDEAC(self); break;
    case ENEMY_OCTOPUS: fn_800BDC14(self); break;
    case ENEMY_SPAWNER: fn_800BD594(self); break;
    case ENEMY_SPIDER: fn_800BD370(self); break;
    case ENEMY_ANGLER: fn_800BCF88(self); break;
    case ENEMY_SPIDER_ANG: fn_800BD158(self); break;
    case ENEMY_HAPPY: fn_800BCC28(self); break;
    }
}

// Happy: goes to the point it aims at. One that attacks (bHappyAttacks) aims half a unit above the target.
void fn_800BCC28(CEnemy* self)
{
    if (self->busy) return;
    Vec3f d;
    switch (self->statePhase) {
    case 0:
        CActor_StartAnimation(self, 0x100, 0, 0, 0);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (self->teleportPoints) {
            Vec3f above = self->goal;
            above.y = Y(self->goal) + 0.5f;
            Vec3f p(above);
            CEnemy_TurnToward(self, &p);
            if (self->targetDistSq > self->alertDistSq * 1.25) {
                CEnemy_SetState(self, kEnemyIdle);
                return;
            }
        }
        if (LenSq(self->aim - self->Pos()) > self->attackRangeSq) {
            d = self->aim - self->CActor::pos;
            d.Normalize();
            SetVel(self, d * 3.0f);
            fn_80205B5C(self, self->aimYaw, 1.0f, 0.0f);
        } else {
            fn_800B6808(self, 5);
            d.Set(0.0f, 0.0f, 0.0f);
            self->vel = d;
        }
        break;
    case 5:
        CEnemy_SetState(self, kEnemyAttack);
        break;
    }
}

// Angler: turns to the target and walks to it; stands while the way is blocked.
void fn_800BCF88(CEnemy* self)
{
    if (self->busy) return;
    Vec3f p;
    p = self->goal;
    CEnemy_TurnToward(self, &p);
    switch (self->statePhase) {
    case 0:
        self->wantedYaw = self->aimYaw;
        self->unk_A28 = 1;
        self->unk_A34 = Abs(self->aimTurn) * 0.125f;
        CActor_StartAnimation(self, 0x400, 0, 0, 0);
        fn_800B6808(self, 1);
        WaitForAnimation(self);
        break;
    case 1:
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = Abs(self->aimTurn) * 0.125f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        self->wantedSpeed = 3.0f;
        if (!fn_800D5BC8(self, 1.0f)) {
            CActor_StartAnimation(self, 0x500, 0, 0, 0);
        } else {
            CActor_StartAnimation(self, 0x100, 0, 0, 0);
            CMover_MoveForward(self, 0.0f);
            self->moveOn = 0;
        }
        if (self->targetDistSq <= self->attackRangeSq) {
            self->fireBone = 22;
            CActor_StartAnimation(self, 0x700, 0, 0, 0);
            fn_800B6808(self, 5);
            WaitForAnimation(self);
        }
        break;
    case 5:
        CEnemy_SetState(self, kEnemyAttack);
        break;
    }
}

// Angler spider: walks to the target. It teleports when the way is blocked, and at random while it is more than 6 units away.
void fn_800BD158(CEnemy* self)
{
    if (self->busy) return;
    Vec3f p;
    p = self->goal;
    CEnemy_TurnToward(self, &p);
    switch (self->statePhase) {
    case 0:
        self->wantedYaw = self->aimYaw;
        self->unk_A28 = 1;
        self->unk_A34 = Abs(self->aimTurn) * 0.125f;
        CActor_StartAnimation(self, 0x800, 0, 0, 0);
        fn_800B6808(self, 1);
        WaitForAnimation(self);
        break;
    case 1:
        self->wantedYaw = self->aimYaw;
        self->unk_A28 = 1;
        self->unk_A34 = 0.0f;
        self->turnOn = 1;
        self->wantedSpeed = 3.0f;
        if (fn_800D5BC8(self, 1.0f)) {
            CEnemy_SetState(self, kEnemyTeleport);
            self->moveOn = 0;
            CMover_MoveForward(self, 0.0f);
            return;
        }
        CActor_StartAnimation(self, 0xA00, 0, 0, 0);
        if (self->targetDistSq > 36.0f && RandRange(&lbl_80405F88, 0.0f, 100.0f) < 5.0f) {
            CEnemy_SetState(self, kEnemyTeleport);
            return;
        }
        if (self->targetDistSq <= self->attackRangeSq) {
            self->fireBone = 21;
            fn_800939CC(self, 0x19);
            CActor_StartAnimation(self, 0xC00, 0, 0, 0);
            fn_800B6808(self, 5);
            WaitForAnimation(self);
        }
        break;
    case 5:
        CEnemy_SetState(self, kEnemyAttack);
        break;
    }
}

// Spider: runs at the target after two animations, half transparent unless the target is the guardian.
void fn_800BD370(CEnemy* self)
{
    if (self->busy) return;
    Vec3f p;
    p = self->goal;
    CEnemy_TurnToward(self, &p);
    switch (self->statePhase) {
    case 0:
        self->wantedYaw = self->aimYaw;
        self->unk_A28 = 1;
        self->unk_A34 = Abs(self->aimTurn) * 0.125f;
        CActor_StartAnimation(self, 0xA00, 0, 0, 0);
        fn_800B6808(self, 4);
        WaitForAnimation(self);
        break;
    case 4:
        CActor_StartAnimation(self, 0xB00, 0, 0, 0);
        fn_800B6808(self, 1);
        if (Target(self)->inventory->guise != GUISE_GUARDIAN) fn_800B6A34(self, 2);
        break;
    case 1:
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        self->wantedSpeed = 3.0f;
        if (self->targetDistSq <= self->attackRangeSq) {
            self->moveOn = 0;
            self->wantedSpeed = 0.0f;
            fn_800939CC(self, 0x19);
            self->fireBone = 13;
            CActor_StartAnimation(self, 0xD00, 0, 0, 0);
            fn_800B6808(self, 5);
            WaitForAnimation(self);
        } else if (fn_800D5BC8(self, 1.0f) || self->targetDistSq > self->nearDistSq + 4.0f) {
            CEnemy_SetState(self, kEnemyAlert);
            self->moveOn = 0;
            CMover_MoveForward(self, 0.0f);
        }
        break;
    case 5:
        fn_800939CC(self, 0x19);
        CEnemy_SetState(self, kEnemyAttack);
        break;
    }
}

// Spawner: lifts off (phase 3), throws aside an avatar that it hits meanwhile, then hovers to the target. It lands (phase 5)
// when the target is too far away or when it has fewer than three helpers left.
void fn_800BD594(CEnemy* self)
{
    if (self->busy) return;
    self->wantedYaw = self->targetYaw;
    self->unk_A28 = 1;
    switch (self->statePhase) {
    case 0:
        self->moveOn = 0;
        self->turnOn = 0;
        self->event = 0;
        self->wantedSpeed = 0.0f;
        self->unk_A34 = 0.0f;
        if (!self->effects[0]) {
            self->effects[0] = (U32)CreateEmitter("OctoHover", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
            SfxLoop_Stop(&self->loopSounds[0]);
            Sfx_Play3D("spawner_rumble_loop", self, 0.0f, 0.0f, &self->loopSounds[0]);
            SfxLoop_Stop(&self->loopSounds[1]);
            Sfx_Play3D("spawner_spin_loop", self, 0.0f, 0.0f, &self->loopSounds[1]);
        }
        CActor_StartAnimation(self, 0xA00, 0, 0, 0);
        self->envActive = 1;
        self->envActiveLocked = 1;
        CSimple_UpdateCollisionMask(self);
        fn_800B6808(self, 3);
        WaitForAnimation(self);
        break;
    case 3:
        if (fn_800D6D68(self, 0.5f)) {
            fn_800D7AF4(self, 0.9f, 1.5f, 0.9f, 0.2f);
            fn_801E4CF0(self, 0.1f);
            fn_800B6808(self, 1);
            self->envActiveLocked = 0;
        } else if (self->event) {
            self->event = 0;
            Vec3f p;
            ZeroVec(p);
            SetX(p, -8.0f);
            SetY(p, 1.0f);
            p = p * self->Rot();
            CAvatar* avatar = Target(self);
            p = p + self->goal;
            fn_8010F408(avatar, &p, Y(p) + 1.0f);
            fn_8010F474(avatar, &p, 0.75f);
            if (avatar->mode == AVATAR_MODE_ROAM) avatar->mode = AVATAR_MODE_NONE;
        }
        break;
    case 1:
        if (!self->unk_7E4) fn_800D6CE4(self);
        if (self->targetDistSq > self->farDistSq + 50.0f) {
            fn_800B6808(self, 5);
        } else if (self->targetDistSq > self->farDistSq) {
            fn_800D7150(self);
            if (self->gunkHits <= 2) {
                fn_800B6808(self, 5);
                return;
            }
            self->unk_A34 = 0.2f;
            if (Abs(self->targetTurn) < Rad(90.0f)) fn_800D6D10(self, 3.0f, 0.1f, fn_800D6CFC(self));
            else fn_800D6D30(self, 1.0f, 0.5f, fn_800D6CFC(self));
        } else if (self->targetDistSq > self->nearDistSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) fn_800D6D10(self, 2.0f, 0.1f, fn_800D6CFC(self));
            else fn_800D6D30(self, 1.0f, 0.75f, fn_800D6CFC(self));
            fn_800D6D54(self, 0.75f, 4.0f);
        } else if (self->targetDistSq > self->attackRangeSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) fn_800D6D10(self, 6.0f, 0.05f, fn_800D6CFC(self));
            else fn_800D6D30(self, 3.0f, 0.75f, fn_800D6CFC(self));
            fn_800D6D54(self, 0.75f, 6.0f);
        } else if (Abs(self->targetTurn) > Rad(45.0f)) {
            fn_800D6D10(self, 6.0f, 0.5f, fn_800D6CFC(self));
            self->unk_A34 = 0.25f;
        } else {
            CEnemy_SetState(self, kEnemyAttack);
        }
        if (self->vel.y > 0.1f) self->gravity = -9.0f;
        break;
    case 5:
        fn_800D7AF4(self, 0.9f, 1.0f, 0.9f, 0.45f);
        self->moveOn = 0;
        self->turnOn = 0;
        self->gravity = -9.0f;
        CMover_MoveForward(self, 0.0f);
        SfxLoop_Stop(&self->loopSounds[0]);
        SfxLoop_Stop(&self->loopSounds[1]);
        if (self->effects[0]) {
            ParticleEmitter_Kill((void*)self->effects[0]);
            self->effects[0] = 0;
        }
        self->startPos = self->CActor::pos;
        fn_800B5FAC(self);
        CActor_StartAnimation(self, 0xC00, 0, 0, 0);
        CEnemy_SetState(self, kEnemyAlert);
        WaitForAnimation(self);
        break;
    }
}

// Octopus: hovers to the target. It speeds up while the target is within 90 degrees of its front, and brakes otherwise.
void fn_800BDC14(CEnemy* self)
{
    if (self->busy) return;
    self->unk_A28 = 1;
    self->wantedYaw = self->targetYaw;
    switch (self->statePhase) {
    case 0:
        fn_800B6808(self, 1);
        break;
    case 1:
        if (self->targetDistSq > self->farDistSq) {
            CActor_StartAnimation(self, 0xD00, 0, 0, 0);
            WaitForAnimation(self);
            CEnemy_SetState(self, kEnemyAlert);
            return;
        }
        if (self->targetDistSq > self->nearDistSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) fn_800D6D10(self, 2.0f, 0.05f, fn_800D6CFC(self));
            else fn_800D6D30(self, 1.5f, 0.75f, fn_800D6CFC(self));
            fn_800D6D54(self, 1.0f, 3.0f);
        } else if (self->targetDistSq > self->attackRangeSq) {
            if (Abs(self->targetTurn) < Rad(90.0f)) fn_800D6D10(self, 5.0f, 0.05f, fn_800D6CFC(self));
            else fn_800D6D30(self, 2.0f, 0.7f, fn_800D6CFC(self));
            fn_800D6D54(self, 1.0f, 5.0f);
        } else if (Abs(self->targetTurn) > Rad(45.0f)) {
            fn_800D6D10(self, 6.0f, 0.5f, fn_800D6CFC(self));
            self->unk_A34 = 0.25f;
        } else {
            fn_800B6808(self, 5);
        }
        if (self->vel.y > 0.1f) self->gravity = -9.0f;
        break;
    case 5:
        CEnemy_SetState(self, kEnemyAttack);
        break;
    }
}

// Puffer: flies to a point 2 units above the target, then stays above it for a second.
// It leaves alone a target that holds something.
void fn_800BDEAC(CEnemy* self)
{
    if (self->targetDistSq > 1000000.0f) {
        CEnemy_SetState(self, kEnemyIdle);
        return;
    }
    Vec3f above;
    Vec3f v;
    ZeroVec(v);
    SetVel(self, v);
    self->moveOn = 0;
    CMover_MoveForward(self, 0.0f);
    Vec3f trailAccel;
    ZeroVec(trailAccel);
    SetY(trailAccel, -0.5f);
    if (self->busy) return;
    if (Target(self)->held) {
        CEnemy_SetState(self, kEnemyAlert);
        return;
    }
    switch (self->statePhase) {
    case 0:
        above = self->goal;
        AddY(above, 2.0f);
        v = above - self->CActor::pos;
        if (!self->rotatingToY) fn_80205B5C(self, self->targetYaw, 0.0f, 0.0f);
        if (LenSq(v) > 0.1f) {
            NormFast(v);
            v = v * 10.0f;
            SetVel(self, v);
        } else {
            self->moveOn = 0;
            CMover_MoveForward(self, 0.0f);
            ZeroVec(v);
            SetVel(self, v);
            self->rotatingToY = 0;
            fn_800B6808(self, 1);
            CActor_StartAnimation(self, 0x700, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 1.0f;
            if (self->effects[0]) ParticleEmitter_Kill((void*)self->effects[0]);
            self->effects[0] = (U32)CreateEmitter("PufferTrail", &self->CActor::pos, 0, &trailAccel, 0, 0, 0, 0, -1);
        }
        break;
    case 1:
        if (gTime.prevTime < self->busyUntil) {
            above = self->goal;
            AddY(above, 2.0f);
            v = above - self->CActor::pos;
            if (LenSq(v) > 0.1f) {
                NormFast(v);
                v = v * 8.0f;
                SetY(v, 0.7f);
                SetVel(self, v);
                // Has no effect: v is not used again.
                Vec3f targetVel = self->target->vel;
                float speedSq = LenSq(targetVel);
                if (speedSq > 64.0f) v *= speedSq * 0.125f;
            } else {
                v /= 2.0f;
                SetY(v, 0.7f);
                SetVel(self, v);
            }
        } else {
            if (self->effects[0]) ParticleEmitter_Kill((void*)self->effects[0]);
            self->moveOn = 0;
            CMover_MoveForward(self, 0.0f);
            ZeroVec(v);
            SetVel(self, v);
            fn_800B6808(self, 5);
        }
        break;
    case 5:
        CEnemy_SetState(self, kEnemyAttack);
        break;
    }
}

// Grunt and imp: runs to its place in the group and from there to the target (event 1), or straight to the target
// without a group. Gives up when the target is almost 16 units away.
void fn_800BE580(CEnemy* self)
{
    if (self->busy) return;
    Vec3f t;
    if (self->group && !self->event) {
        if (!fn_800D829C(self->group, self, 1)) {
            CEnemy_SetState(self, kEnemyNoPlace);
            return;
        }
        fn_800DA1A0(self->group, self, &t);
    } else {
        t = self->goal;
    }
    if (LenSq(self->Pos() - self->aim) <= 2.0f) {
        self->event = 1;
        t = self->goal;
    }
    {
        Vec3f p(t);
        CEnemy_TurnToward(self, &p);
    }
    switch (self->statePhase) {
    case 0:
        self->event = 0;
        self->wantedYaw = self->aimYaw;
        self->unk_A28 = 1;
        if (self->kind != ENEMY_GRUNT) {
            fn_800B6808(self, 1);
            break;
        }
        self->unk_A34 = Abs(self->aimTurn) * 0.11111111f;
        CActor_StartAnimation(self, 0x400, 1, 0, 0);
        fn_800B6808(self, 1);
        WaitForAnimation(self);
        break;
    case 1:
        if (!fn_800D5BC8(self, 1.0f)) {
            if (self->kind == ENEMY_GRUNT) {
                if (CurrentAnim(self) != 0x300) CActor_StartAnimation(self, 0x300, 0, 0, 0);
                self->moveOn = 1;
                self->wantedSpeed = 4.83f;
            } else {
                if (CurrentAnim(self) != 0x200) CActor_StartAnimation(self, 0x200, 0, 0, 0);
                self->moveOn = 1;
                self->wantedSpeed = 4.83f;
            }
        } else {
            if (self->kind == ENEMY_GRUNT) CActor_StartAnimation(self, 0x1C00, 0, 0, 0);
            else CActor_StartAnimation(self, 0x100, 0, 0, 0);
            CMover_MoveForward(self, 0.0f);
            self->moveOn = 0;
        }
        self->wantedYaw = self->aimYaw;
        self->unk_A28 = 1;
        self->unk_A34 = 0.0f;
        self->turnOn = 1;
        if (self->targetDistSq <= self->attackRangeSq) {
            if (self->kind != ENEMY_GRUNT) {
                CEnemy_SetState(self, kEnemyAttack);
                t.Set(0.0f, 0.0f, 0.0f);
                self->vel = t;
                self->moveOn = 0;
            } else {
                CActor_StartAnimation(self, 0x1700, 0, 0, 0);
                t.Set(0.0f, 0.0f, 0.0f);
                self->vel = t;
                self->moveOn = 0;
                fn_800B6808(self, 5);
                WaitForAnimation(self);
            }
        } else if (self->targetDistSq > 250.0f) {
            if (self->group) fn_800DA1F0(self->group, self);
            self->wantedSpeed = 0.0f;
            self->moveOn = 0;
            CMover_MoveForward(self, 0.0f);
            self->startPos = self->home;
            CEnemy_SetState(self, kEnemyIdle);
        } else if (Abs(self->Pos().y - Aim(self).y) > 1.0f) {
            // Below or above the point it runs to: waits there.
            Vec3f a = self->CActor::pos;
            Vec3f b = self->aim;
            SetY(a, 0.0f);
            SetY(b, 0.0f);
            if (LenSq(a - b) <= self->attackRangeSq) {
                if (self->kind == ENEMY_GRUNT) CActor_StartAnimation(self, 0xD00, 0, 0, 0);
                else CActor_StartAnimation(self, 0x100, 0, 0, 0);
                CMover_MoveForward(self, 0.0f);
                self->moveOn = 0;
            }
        }
        break;
    case 5:
        CEnemy_SetState(self, kEnemyAttack);
        break;
    }
}

// Stalker: goes to its place in the group, or to the target, and becomes half transparent within 6.5 units of the target.
void fn_800BEAEC(CEnemy* self)
{
    Vec3f t(0.0f, 0.0f, 0.0f);
    if (self->busy) return;
    if (self->group) {
        if (!fn_800D829C(self->group, self, 1)) {
            CEnemy_SetState(self, kEnemyNoPlace);
            return;
        }
        fn_800DA1A0(self->group, self, &t);
    } else {
        t = self->goal;
    }
    if (LenSq(self->Pos() - t) <= 1.0f) t = self->goal;
    {
        Vec3f p(t);
        CEnemy_TurnToward(self, &p);
    }
    switch (self->statePhase) {
    case 2: break;
    case 0:
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = Abs(self->aimTurn) * 0.125f;
        self->unk_A28 = 1;
        CActor_StartAnimation(self, 0x800, 0, 0, 0);
        fn_800B6808(self, 1);
        WaitForAnimation(self);
        break;
    case 1:
        self->unk_A28 = 1;
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = 0.0f;
        self->wantedSpeed = 1.0f;
        self->turnOn = 1;
        if (!fn_800D5BC8(self, 1.0f)) {
            if (!self->effects[0])
                self->effects[0] = (U32)CreateEmitter("NMStalkerMove", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
            CActor_StartAnimation(self, 0x900, 0, 0, 0);
        } else {
            if (self->effects[0]) {
                ParticleEmitter_Kill((void*)self->effects[0]);
                self->effects[0] = 0;
            }
            CActor_StartAnimation(self, 0x100, 0, 0, 0);
            CMover_MoveForward(self, 0.0f);
        }
        if (self->targetDistSq < 42.25f) {
            if (self->targetDistSq > self->attackRangeSq) {
                if (self->phasingState == 0) fn_800B6A34(self, 2);
            }
        } else if (self->phasingState == 2) {
            fn_800B6A34(self, 0);
        }
        if (self->targetDistSq <= self->attackRangeSq) {
            if (self->effects[0]) {
                ParticleEmitter_Kill((void*)self->effects[0]);
                self->effects[0] = 0;
            }
            CActor_StartAnimation(self, 0xA00, 0, 0, 0);
            CEnemy_SetState(self, kEnemyAttack);
        } else if (self->targetDistSq > 110.0f) {
            self->startPos = self->CActor::pos;
            CEnemy_SetState(self, kEnemyIdle);
        }
        break;
    }
}

// Shaman: keeps 5 units away from the target, or 10 in the direction of its place in the group. It teleports when that
// point is more than 5 units away, and backs away when the target comes nearer than 2.
// One with teleport points stays where it is and only teleports, when the target comes nearer than 5.
void fn_800BEE90(CEnemy* self)
{
    Vec3f t;
    Segment unusedSegment;
    CQueryLine unusedQuery;         // never cast
    RayHit unusedHit;
    if (self->busy) return;
    if (self->teleportPoints) {
        if (!(self->targetDistSq < 25.0f)) {
            CEnemy_SetState(self, kEnemyAttack);
            return;
        } else {
            self->event = kEnemyAttack;
            CEnemy_SetState(self, kEnemyTeleport);
            return;
        }
    }
    if (self->group) {
        if (!fn_800D829C(self->group, self, 0)) {
            CEnemy_SetState(self, kEnemyNoPlace);
            return;
        }
        fn_800DA1A0(self->group, self, &t);
        t = t - self->goal;
        NormFast(t);
        t = t * 10.0f;
        t = t + self->goal;
        SetY(t, self->Pos().y);
    } else {
        t = self->goal - self->Pos();
        t.Normalize();
        t = t * 5.0f;
        t = t + self->goal;
        SetY(t, Y(self->Pos()));
    }
    {
        Vec3f p(t);
        CEnemy_TurnToward(self, &p);
    }
    if (LenSq(t.Ref() - self->Pos()) > 25.0f) {
        self->event = kEnemyAttack;
        CEnemy_SetState(self, kEnemyTeleport);
        return;
    }
    switch (self->statePhase) {
    case 0:
        if (LenSq(self->Pos() - t.Ref()) < 2.0f) {
            fn_800B6808(self, 5);
        } else {
            self->wantedYaw = self->aimYaw;
            self->unk_A34 = 0.0f;
            self->unk_A28 = 1;
            self->turnOn = 1;
            CActor_StartAnimation(self, 0x300, 0, 0, 0);
            fn_800B6808(self, 1);
        }
        break;
    case 1:
        if (fn_800D5BC8(self, 1.0f) || LenSq(self->Pos() - t.Ref()) < 2.0f) {
            CActor_StartAnimation(self, 0x400, 1, 0, 0);
            CMover_MoveForward(self, 0.0f);
            fn_800B6808(self, 5);
            WaitForAnimation(self);
        } else if (self->targetDistSq < 4.0f) {
            CEnemy_SetState(self, kEnemyBackAway);
        } else {
            self->unk_A34 = 0.0f;
            self->wantedYaw = self->aimYaw;
            self->wantedSpeed = 4.5f;
            self->unk_A28 = 1;
            self->turnOn = 1;
            self->moveOn = 1;
        }
        break;
    case 5:
        CEnemy_SetState(self, kEnemyAttack);
        break;
    }
}

// Warrior: walks to the target. When the way is blocked it stands, or leaves the state if the target is far away or not in
// front of it. The events of the animation switch moveOn.
void fn_800BF710(CEnemy* self)
{
    Vec3f unused;                   // reserves the stack frame
    Vec3f p;
    p = self->goal;
    CEnemy_TurnToward(self, &p);
    switch (self->statePhase) {
    case 0:
        self->wantedSpeed = 2.5f;
        CActor_StartAnimation(self, 0xB00, 0, 0, 0);
        fn_800B6808(self, 1);
        break;
    case 1:
        self->wantedYaw = self->aimYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        if (fn_800D5BC8(self, 2.0f)) {
            if (self->targetDistSq > self->alertDistSq) {
                CEnemy_SetState(self, kEnemyIdle);
            } else if (Abs(self->targetTurn) > Rad(30.0f)) {
                fn_800B5F04(self);
                CEnemy_SetState(self, kEnemyAlert);
            } else {
                fn_800B5F04(self);
                CActor_StartAnimation(self, 0x100, 0, 0, 0);
            }
            self->moveOn = 0;
            CMover_MoveForward(self, 0.0f);
        } else if (self->targetDistSq <= self->attackRangeSq) {
            CEnemy_SetState(self, kEnemyAttack);
        } else if (self->targetDistSq > self->alertDistSq) {
            CEnemy_SetState(self, kEnemyIdle);
        }
        break;
    }
}

// State 8: the group had no place for it.
void fn_800BF8B8(CEnemy* self)
{
    CEnemy_SetState(self, kEnemyIdle);
}

// State 10: a shaman revives its partner, or gives it a shield if it is not dead.
void fn_800BF8DC(CEnemy* self)
{
    Vec3f unused;                   // reserves the stack frame
    if (self->partner->state == kEnemyDead) {
        self->event = kCastRevive;
        CEnemy_SetState(self, kEnemyCast);
    } else {
        self->event = kCastShield;
        CEnemy_SetState(self, kEnemyCast);
    }
}

// State 9: backs away from the target.
void fn_800BF934(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_SHAMAN: fn_800BF974(self); break;
    case ENEMY_SPAWNER: fn_800BFC74(self); break;
    }
}

// Shaman: runs to a point 10 units away from the target until the target is 9 units away. One with teleport points
// teleports instead.
void fn_800BF974(CEnemy* self)
{
    if (self->teleportPoints) {
        self->event = kEnemyIdle;
        CEnemy_SetState(self, kEnemyTeleport);
        return;
    }
    switch (self->statePhase) {
    case 0:
        CActor_StartAnimation(self, 0x300, 0, 0, 0);
        fn_800B6808(self, 1);
        break;
    case 1:
        if (self->targetDistSq < 81.0f) {
            Vec3f d;
            d = self->Pos() - self->goal;
            d.Normalize();
            d = d * 10.0f;
            d = d + self->goal;
            {
                Vec3f p(d);
                CEnemy_TurnToward(self, &p);
            }
            self->moveOn = 1;
            self->turnOn = 1;
            self->wantedYaw = self->aimYaw;
            self->unk_A34 = 0.0f;
            self->wantedSpeed = 4.5f;
            self->unk_A28 = 1;
        } else {
            CActor_StartAnimation(self, 0x400, 0, 0, 0);
            fn_800B6808(self, 5);
            WaitForAnimation(self);
        }
        break;
    case 5:
        CEnemy_SetState(self, kEnemyIdle);
        break;
    }
}

// Spawner: jumps away from the target until the target is farther than its near distance or within its attack range.
void fn_800BFC74(CEnemy* self)
{
    Vec3f away, vel;
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        CActor_StartAnimation(self, 0x500, 1, 0, 0);
        away = self->Pos() - self->goal;
        away.Normalize();
        away = away * 10.0f;
        away = away + self->goal;
        {
            Vec3f p;
            p = away;
            CEnemy_TurnToward(self, &p);
        }
        self->moveOn = 0;
        self->wantedSpeed = 0.0f;
        fn_800B6808(self, 1);
        break;
    case 1:
        // The events of the animation switch moveOn while the spawner is off the ground.
        if (self->moveOn) {
            vel = self->Pos() - self->goal;
            vel.Normalize();
            vel = vel * 6.0f;
            self->frictionEnabled = 0;
            SetVel(self, vel);
        } else {
            self->frictionEnabled = 1;
            Stop(self);
            if ((unsigned)fn_802AFFB4((char*)&self->ts->players[0]) > 25) fn_800B6808(self, 5);
        }
        break;
    case 5:
        if (self->targetDistSq > self->nearDistSq) {
            CMover_MoveForward(self, 0.0f);
            CActor_StartAnimation(self, 0x600, 0, 0, 0);
            CEnemy_SetState(self, kEnemyIdle);
        } else if (self->targetDistSq < self->attackRangeSq) {
            CMover_MoveForward(self, 0.0f);
            CActor_StartAnimation(self, 0x600, 0, 0, 0);
            CEnemy_SetState(self, kEnemyAttack);
        } else {
            fn_800B6808(self, 0);
        }
        break;
    }
}
}
