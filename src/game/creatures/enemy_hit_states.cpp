// States of CEnemy: it rises again (6), a shaman casts on another enemy (12), and what the weapons do to it: stunned (13, 30),
// pulled by a grapnel bola (14), lifted by a MERV bola (24), bound by a juju bola (25).
#define OWNS_800C8128
#include "game/functions.h"
#include "game/offset.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/rigid_body.h"
#include "game/script.h"

// CEnemy::state, the ones used here.
enum {
    kStateIdle = 1,
    kStateAlert = 2,
    kStateDead = 5,
    kStateRespawn = 6
};

// CEnemy::statePhase of these states.
enum {
    kPhaseStart = 0,
    kPhaseActive = 1,
    kPhaseRise = 3,             // MERV bola only
    kPhaseEnd = 5
};

// CEnemy::event in state 12: what the shaman does for its partner.
enum {
    kCastShield = 0,
    kCastRespawn = 3
};

enum { kHitBola = 0x24 };                   // EnemyHit::kind, the weapon type of the plain bola
enum { kDeathBig = 2 };                     // CEnemy::stateFlags of a dying grunt: bursts at once and with more force
enum { kScriptOnGround = 0x10000000 };      // ts_Actor::scriptFlags

// A piece of a burst enemy, element of the list at 0xA78.
struct EnemyPiece {
    GP(CRigidBody) body;
    GP(EnemyPiece) next;
    F32 readyTime;              // 0x08, until then it comes in slowly
};

// Swinging of a hanging enemy, at 0x8F4.
struct EnemySwing {
    F32 pitch;
    F32 roll;
    F32 pitchRate;              // radians per second
    F32 rollRate;
};

extern "C" {
void fn_800C9988(CEnemy* self);
void fn_800C9B68(CEnemy* self);
void fn_800C9D8C(CEnemy* self);
void fn_800C9F78(CEnemy* self);
void fn_800CA19C(CEnemy* self);
void fn_800CA3D8(CEnemy* self);
void fn_800CA598(CEnemy* self);
void fn_800CA9FC(CEnemy* self, float pitch, float roll, float pitchRate, float rollRate);
void fn_800CAA10(CEnemy* self, float maxPitch, float maxRoll);

U32 CreateEmitter(const char* name, Vec3f* pos, int, int, int, int, int, int, int) asm("ParticleEmitter_Create");
void KillEmitter(U32 emitter) asm("ParticleEmitter_Kill");
SwooshGenerator* CreateSwooshes(const char* name, Vec3f* center, int) asm("fn_802A1054");
}

#define SWING(self) OFF(EnemySwing, self, 0x8F4)

// A macro: as a function it would load the constants in another order.
#define SpawnEffect(name, pos) ParticleEffect_Spawn(name, pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0)

// Stars around the head for the next four seconds; `up` is not used. Also a macro: a function gives other code for the vectors.
#define START_STUN_EFFECT(self)                                                        \
    {                                                                                  \
        self->busyUntil = gTime.prevTime + 4.0f;                                       \
        Vec3f up;                                                                      \
        ZeroVec(up);                                                                   \
        SetY(up, 1.0f);                                                                \
        if (self->effects[1] != 0) KillEmitter(self->effects[1]);                      \
        Vec3f head;                                                                    \
        head = CActor_GetBonePos(self, CActor_GetBoneMatrixAlt(self, "head"));         \
        self->effects[1] = CreateEmitter("WoodyStunned", &head, 0, 0, 0, 0, 1, 0, -1); \
    }

// State 6, an enemy rises from its pieces: for two seconds they are pulled to it, then it is whole again.
extern "C" void fn_800C8F94(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->isStationary) self->CActor::pos = self->home;
        self->ignoreInterface = 0;
        self->ignoreActor = 0;
        self->ignoredActor = 0;
        fn_801E8C54(self, 0.0f);
        // The original has no breaks here: a grunt gets the effects of all three.
        switch (self->kind) {
        case ENEMY_GRUNT:
            self->respawnTime = gTime.prevTime + 2.0f;
            Sfx_Play3DAtPos("grunt_respawn", &self->CActor::pos, 0);
            SpawnEffect("WoodyResSM", &self->CActor::pos);
            fn_800B6808(self, kPhaseActive);
        case ENEMY_SHAMAN:
            self->respawnTime = gTime.prevTime + 2.0f;
            Sfx_Play3DAtPos("shaman_respawn", &self->CActor::pos, 0);
            SpawnEffect("shaman_respawn", &self->CActor::pos);
            fn_800B6808(self, kPhaseActive);
        case ENEMY_WARRIOR:
            self->respawnTime = gTime.prevTime + 2.0f;
            Sfx_Play3DAtPos("warrior_respawn", &self->CActor::pos, 0);
            SpawnEffect("warrior_respawn", &self->CActor::pos);
            fn_800B6808(self, kPhaseActive);
            break;
        }
        break;
    case kPhaseActive:
        switch (self->kind) {
        case ENEMY_GRUNT:
        case ENEMY_WARRIOR:
        case ENEMY_SHAMAN:
            if (gTime.prevTime >= self->respawnTime) fn_800B6808(self, kPhaseEnd);
            for (EnemyPiece* piece = OFF(EnemyPiece*, self, 0xA78); piece; piece = piece->next) {
                if (piece->body->Pos().y < self->Pos().y - 3.0f) SetY(piece->body->pos, self->Pos().y);
                if (piece->readyTime < gTime.prevTime + 1.0f) {
                    Vec3f v;
                    v = self->CActor::pos - piece->body->pos;
                    Mtx33& rot = piece->body->rot;
                    rot.SetRotY(YawN(v));
                    ZeroVec(v);
                    // Mostly sideways, so that it circles around the enemy.
                    if (piece->readyTime < gTime.prevTime) {
                        SetZ(v, 3.5f);
                        v.x = 9.0f;
                    } else {
                        SetZ(v, 3.5f - (piece->readyTime - gTime.prevTime));
                        v.x = 4.0f;
                    }
                    v = v * piece->body->Rot();
                    float dy = piece->body->pos.y - Y(self->CActor::pos);
                    if (dy < 1.0f) {
                        // The first test is always true.
                        if (dy < 1.5f) SetY(v, 0.5f);
                        else SetY(v, 1.0f);
                    }
                    piece->body->vel = v;
                    piece->body->Actor_v20();
                    piece->body->Actor_v17();
                }
            }
            break;
        }
        break;
    case kPhaseEnd:
        self->Actor_v11(0);
        fn_802523D0(self);
        fn_800D2E30(self, 0.0f);
        self->health = 1.0f;
        CEnemy_SetState(self, kStateIdle);
        switch (self->kind) {
        case ENEMY_WARRIOR:
            break;
        case ENEMY_SHAMAN:
            fn_800D0D48((char*)self);
            fn_8020B538(self, 0.5f, 0.8f);
            break;
        case ENEMY_GRUNT:
            fn_8020B538(self, 0.5f, 0.8f);
            CActor_StartAnimation(self, 0x900, 0, 0, 0);
            fn_800D0D48((char*)self);
            self->busy = 1;
            self->busySince = gTime.prevTime;
            break;
        }
        break;
    }
}

// State 12, a shaman casts on its partner: a shield, or back to life. For another shaman it waits a second first.
extern "C" void fn_800C9640(CEnemy* self)
{
    if (self->busy) return;
    switch (self->statePhase) {
    case kPhaseStart: {
        if (self->kind != ENEMY_SHAMAN) return;
        CEnemy* partner = self->partner;
        Vec3f d;
        d = partner->Pos() - self->Pos();
        self->wantedYaw = YawN(d);
        self->unk_A28 = 1;
        self->turnOn = 1;
        self->unk_A34 = 0.0f;
        if (partner->kind == ENEMY_SHAMAN && self->stateTime + 1.0f > gTime.prevTime) return;
        CActor_StartAnimation(self, 0x800, 1, 0, 0);
        switch (self->event) {
        case kCastRespawn: SpawnEffect("WoodyResDR_Spell", &self->CActor::pos); break;
        case kCastShield: SpawnEffect("WoodyResDR_Spell", &self->CActor::pos); break;
        }
        fn_800B6808(self, kPhaseActive);
        self->busy = 1;
        self->busySince = gTime.prevTime;
        break;
    }
    case kPhaseActive:
        switch (self->event) {
        case kCastRespawn: CEnemy_SetState(self->partner, kStateRespawn); break;
        case kCastShield: fn_800B5FD8(self->partner); break;
        }
        fn_800B6808(self, kPhaseEnd);
        self->busy = 1;
        self->busySince = gTime.prevTime;
        break;
    case kPhaseEnd:
        if (self->kind == ENEMY_SHAMAN) CEnemy_SetState(self, kStateIdle);
        break;
    }
}

// States 13 and 30, stunned for four seconds. The plain bola binds the enemy, anything else makes it see stars.
extern "C" void fn_800C98EC(CEnemy* self)
{
    switch (self->kind) {
    case ENEMY_SHAMAN: fn_800C9988(self); break;
    case ENEMY_GRUNT: fn_800C9B68(self); break;
    case ENEMY_IMP: fn_800C9D8C(self); break;
    case ENEMY_STALKER: fn_800C9F78(self); break;
    case ENEMY_SPIDER: fn_800CA19C(self); break;
    case ENEMY_ANGLER: fn_800CA3D8(self); break;
    case ENEMY_SPIDER_ANG: fn_800CA598(self); break;
    }
}

// Shaman. It is not stopped and has no animation for waking up.
extern "C" void fn_800C9988(CEnemy* self)
{
    if (self->busy != 0) return;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        if (self->event == kHitBola) {
            CActor_StartAnimation(self, 0xD00, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 4.0f;
            fn_800B6808(self, kPhaseActive);
        } else {
            START_STUN_EFFECT(self);
            CActor_StartAnimation(self, 0xA00, 0, 0, 0);
            fn_800B6808(self, kPhaseActive);
        }
        break;
    case kPhaseActive:
        if (gTime.prevTime > self->busyUntil) {
            if (self->event != kHitBola && self->effects[1] != 0) KillEmitter(self->effects[1]);
            fn_800B6808(self, kPhaseEnd);
        }
        break;
    case kPhaseEnd:
        CEnemy_SetState(self, kStateIdle);
        break;
    }
}

// Grunt.
extern "C" void fn_800C9B68(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover_MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        if (self->event == kHitBola) {
            CActor_StartAnimation(self, 0x1D00, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 4.0f;
            fn_800B6808(self, kPhaseActive);
        } else {
            START_STUN_EFFECT(self);
            CActor_StartAnimation(self, 0x1E00, 0, 0, 0);
            fn_800B6808(self, kPhaseActive);
        }
        break;
    case kPhaseActive: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            if (self->event == kHitBola) {
                fn_800B6808(self, kPhaseEnd);
            } else {
                if (self->effects[1] != 0) KillEmitter(self->effects[1]);
                CActor_StartAnimation(self, 0x1F00, 0, 0, 0);
                fn_800B6808(self, kPhaseEnd);
                self->busy = 1;
                self->busySince = clock->prevTime;
            }
        }
        break;
    }
    case kPhaseEnd:
        CEnemy_SetState(self, kStateIdle);
        break;
    }
}

// Imp. It has no animation for waking up.
extern "C" void fn_800C9D8C(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover_MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        if (self->event == kHitBola) {
            CActor_StartAnimation(self, 0x1100, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 4.0f;
            fn_800B6808(self, kPhaseActive);
        } else {
            START_STUN_EFFECT(self);
            CActor_StartAnimation(self, 0x1300, 0, 0, 0);
            fn_800B6808(self, kPhaseActive);
        }
        break;
    case kPhaseActive:
        if (gTime.prevTime > self->busyUntil) {
            if (self->event != kHitBola && self->effects[1] != 0) KillEmitter(self->effects[1]);
            fn_800B6808(self, kPhaseEnd);
        }
        break;
    case kPhaseEnd:
        CEnemy_SetState(self, kStateIdle);
        break;
    }
}

// Stalker.
extern "C" void fn_800C9F78(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover_MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        if (self->event == kHitBola) {
            CActor_StartAnimation(self, 0xE00, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 4.0f;
            fn_800B6808(self, kPhaseActive);
        } else {
            START_STUN_EFFECT(self);
            CActor_StartAnimation(self, 0xF00, 0, 0, 0);
            fn_800B6808(self, kPhaseActive);
        }
        break;
    case kPhaseActive: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            if (self->event == kHitBola) {
                fn_800B6808(self, kPhaseEnd);
            } else {
                if (self->effects[1] != 0) KillEmitter(self->effects[1]);
                CActor_StartAnimation(self, 0x1000, 0, 0, 0);
                fn_800B6808(self, kPhaseEnd);
                self->busy = 1;
                self->busySince = clock->prevTime;
            }
        }
        break;
    }
    case kPhaseEnd:
        CEnemy_SetState(self, kStateIdle);
        break;
    }
}

// Spider. It is fully visible while it is stunned.
extern "C" void fn_800CA19C(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover_MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        fn_800B6A34(self, 0);
        self->event = self->hit.kind;
        if (self->event == kHitBola) {
            CActor_StartAnimation(self, 0xF00, 0, 0, 0);
            self->busyUntil = gTime.prevTime + 4.0f;
            fn_800B6808(self, kPhaseActive);
        } else {
            START_STUN_EFFECT(self);
            CActor_StartAnimation(self, 0x1000, 0, 0, 0);
            fn_800B6808(self, kPhaseActive);
        }
        break;
    case kPhaseActive: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            fn_800B6A34(self, 2);
            if (self->event == kHitBola) {
                fn_800B6808(self, kPhaseEnd);
            } else {
                if (self->effects[1] != 0) KillEmitter(self->effects[1]);
                CActor_StartAnimation(self, 0x1100, 0, 0, 0);
                fn_800B6808(self, kPhaseEnd);
                self->busy = 1;
                self->busySince = clock->prevTime;
            }
        }
        break;
    }
    case kPhaseEnd:
        CEnemy_SetState(self, kStateAlert);
        break;
    }
}

// Angler. The bola does not bind it.
extern "C" void fn_800CA3D8(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover_MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        START_STUN_EFFECT(self);
        CActor_StartAnimation(self, 0x1100, 0, 0, 0);
        fn_800B6808(self, kPhaseActive);
        break;
    case kPhaseActive: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            if (self->effects[1] != 0) KillEmitter(self->effects[1]);
            CActor_StartAnimation(self, 0x1200, 0, 0, 0);
            fn_800B6808(self, kPhaseEnd);
            self->busy = 1;
            self->busySince = clock->prevTime;
        }
        break;
    }
    case kPhaseEnd:
        CEnemy_SetState(self, kStateIdle);
        break;
    }
}

// Spider angler. The bola does not bind it.
extern "C" void fn_800CA598(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover_MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        self->event = self->hit.kind;
        START_STUN_EFFECT(self);
        CActor_StartAnimation(self, 0xF00, 0, 0, 0);
        fn_800B6808(self, kPhaseActive);
        break;
    case kPhaseActive: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            if (self->effects[1] != 0) KillEmitter(self->effects[1]);
            CActor_StartAnimation(self, 0x1000, 0, 0, 0);
            fn_800B6808(self, kPhaseEnd);
            self->busy = 1;
            self->busySince = clock->prevTime;
        }
        break;
    }
    case kPhaseEnd:
        CEnemy_SetState(self, kStateIdle);
        break;
    }
}

// State 14, hit by a grapnel bola: a grunt or an imp flies along its ballistic path until it lands or is near the target.
extern "C" void fn_800CA758(CEnemy* self)
{
    Vec3f v;
    Vec3f unused;   // takes its place in the frame of the original
    int anim;       // not set for the other kinds, as in the original
    if (self->busy) return;
    // Both ways are the same.
    if (self->targetTurn < 1.5f) {
        switch (self->kind) {
        case ENEMY_GRUNT: anim = 0xB00; break;
        case ENEMY_IMP: anim = 0xD00; break;
        }
    } else {
        switch (self->kind) {
        case ENEMY_GRUNT: anim = 0xB00; break;
        case ENEMY_IMP: anim = 0xD00; break;
        }
    }
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->kind == ENEMY_GRUNT) Sfx_Play3D("Grunt_Grapnel", self, 1.0f, 1.0f, 0);
        else if (self->kind == ENEMY_IMP) Sfx_Play3D("Imp_Grapnel", self, 1.0f, 1.0f, 0);
        self->wantedYaw = self->targetYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        CActor_StartAnimation(self, anim, 1, 0, 0);
        fn_800B6808(self, kPhaseActive);
        self->busyUntil = gTime.prevTime;
        self->event = 0;
        break;
    case kPhaseActive:
        // event: the flight has begun
        if (self->event == 0) {
            if (self->ballistic.active) self->event = 1;
            break;
        }
        if (self->targetDistSq < 5.0f) self->ballistic.active = 0;
        if (self->ballistic.active) break;
        ZeroVec(v);
        self->vel = v;
        self->onGround = 1;
        self->ts->scriptFlags |= kScriptOnGround;
        if (self->kind == ENEMY_GRUNT) CActor_StartAnimation(self, 0x1900, 0, 0, 0);
        if (self->kind == ENEMY_IMP) CActor_StartAnimation(self, 0xE00, 0, 0, 0);
        fn_800B6808(self, kPhaseEnd);
        self->busy = 1;
        self->busySince = gTime.prevTime;
        break;
    case kPhaseEnd:
        ZeroVec(v);
        self->vel = v;
        CEnemy_SetState(self, kStateIdle);
        break;
    }
}

// Starts the swinging of an enemy that hangs in the air.
extern "C" void fn_800CA9FC(CEnemy* self, float pitch, float roll, float pitchRate, float rollRate)
{
    SWING(self).pitch = pitch;
    SWING(self).roll = roll;
    SWING(self).pitchRate = pitchRate;
    SWING(self).rollRate = rollRate;
}

// One frame of the swinging: each angle turns back at its limit.
extern "C" void fn_800CAA10(CEnemy* self, float maxPitch, float maxRoll)
{
    maxPitch = Abs(maxPitch);
    maxRoll = Abs(maxRoll);
    float pitch = gTime.dt * SWING(self).pitchRate + SWING(self).pitch;
    SWING(self).pitch = pitch;
    SWING(self).roll = gTime.dt * SWING(self).rollRate + SWING(self).roll;
    if (pitch > maxPitch || pitch < -maxPitch) SWING(self).pitchRate = -SWING(self).pitchRate;
    if (SWING(self).roll > maxRoll || SWING(self).roll < -maxRoll) SWING(self).rollRate = -SWING(self).rollRate;
    fn_802057D4(self, SWING(self).pitch, 0.0f, 0.0f);
    fn_80205F14((char*)self, SWING(self).roll, 0.0f, 0.0f);
}

// State 24, hit by a MERV bola: the enemy rises for two seconds, hangs for two more and dies in an explosion, from which
// an avatar as the attacker fires at up to three others.
extern "C" void fn_800CAAE4(CEnemy* self)
{
    Vec3f v;
    self->stateLocked = 1;
    ZeroVec(v);
    if (self->busy) return;
    CMover_MoveForward(self, 0.0f);
    self->moveOn = 0;
    switch (self->statePhase) {
    case kPhaseStart:
        switch (self->kind) {
        case ENEMY_GRUNT: CActor_StartAnimation(self, 0x1E00, 0, 0, 0); break;
        case ENEMY_SHAMAN: CActor_StartAnimation(self, 0xA00, 0, 0, 0); break;
        case ENEMY_STALKER: CActor_StartAnimation(self, 0xF00, 0, 0, 0); break;
        case ENEMY_IMP: CActor_StartAnimation(self, 0x1300, 0, 0, 0); break;
        }
        // Here partner is the attacker and event the id of the emitter.
        self->partner = (CEnemy*)self->hit.by;
        self->onGround = 0;
        self->ts->scriptFlags &= ~kScriptOnGround;
        SetY(v, 0.9f);
        self->gravity = 0.0f;
        self->vel = v;
        fn_800CA9FC(self, 0.05f, 0.15f, 0.4f, -0.4f);
        self->event = CreateEmitter("MERVTimer", &self->CActor::pos, 0, 0, 0, 0, 0, 0, -1);
        self->busyUntil = gTime.prevTime + 2.0f;
        fn_800B6808(self, kPhaseRise);
        break;
    case kPhaseRise: {
        fn_800CAA10(self, 0.2f, 0.2f);
        Clock* clock = &gTime;
        if (clock->prevTime > self->busyUntil) {
            self->vel = v;
            self->busyUntil = clock->prevTime + 2.0f;
            fn_800B6808(self, kPhaseActive);
        }
        break;
    }
    case kPhaseActive:
        fn_800CAA10(self, 0.2f, 0.2f);
        if (gTime.prevTime > self->busyUntil) {
            if (self->event) KillEmitter(self->event);
            SpawnEffect("MERVExp", &self->CActor::pos);
            if (IsType(self->partner, kClass_Avatar)) fn_8007B054(self->partner, &self->CActor::pos, self);
            fn_800B6808(self, kPhaseEnd);
        }
        break;
    case kPhaseEnd:
        self->health = 0.0f;
        self->stateLocked = 0;
        CEnemy_SetState(self, kStateDead);
        self->stateFlags |= kDeathBig;
        break;
    }
}

// State 25, hit by a juju bola: the enemy is bound for four seconds, with a puff at every third of the time that is left,
// and dies. unk_948 is the time of the next puff, partner the generator of the swooshes around it.
extern "C" void fn_800CAE1C(CEnemy* self)
{
    if (self->busy != 0) return;
    CMover_MoveForward(self, 0.0f);
    self->moveOn = 0;
    self->turnOn = 0;
    self->unk_A28 = 0;
    switch (self->statePhase) {
    case kPhaseStart: {
        switch (self->kind) {
        case ENEMY_GRUNT: CActor_StartAnimation(self, 0x1D00, 0, 0, 0); break;
        case ENEMY_SHAMAN: CActor_StartAnimation(self, 0xD00, 0, 0, 0); break;
        case ENEMY_STALKER: CActor_StartAnimation(self, 0xE00, 0, 0, 0); break;
        case ENEMY_IMP: CActor_StartAnimation(self, 0x1100, 0, 0, 0); break;
        }
        OFF(SwooshGenerator*, self, 0x94C) = CreateSwooshes("BolaBind", &self->CActor::pos, 1);
        Clock* clock = &gTime;
        self->busyUntil = clock->prevTime + 4.0f;
        self->unk_948 = (self->busyUntil - clock->prevTime) * 0.33333334f + clock->prevTime;
        fn_800B6808(self, kPhaseActive);
        break;
    }
    case kPhaseActive: {
        Clock* clock = &gTime;
        if (clock->prevTime > self->unk_948) {
            SpawnEffect("BindTimer", &self->CActor::pos);
            self->unk_948 = (self->busyUntil - clock->prevTime) * 0.33333334f + clock->prevTime;
        }
        if (clock->prevTime > self->busyUntil) {
            if (self->partner != 0) SwooshGenerator__Remove(self->partner);
            SpawnEffect("BindExp", &self->CActor::pos);
            fn_800B6808(self, kPhaseEnd);
        }
        break;
    }
    case kPhaseEnd:
        self->health = 0.0f;
        CEnemy_SetState(self, kStateDead);
        if (self->kind == ENEMY_GRUNT) self->stateFlags &= kDeathBig;
        break;
    }
}
