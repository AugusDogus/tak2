// Enemy states: burning (26) with a routine for each kind, falling (27) and waiting for the end of its health (28). Also the
// settings an enemy has when the level gives none.
#define OWNS_800CDEB0
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/engine.h"
#include "game/floater.h"
#include "math/geom.h"

// Values of CEnemy::state that are set here.
enum {
    kStateIdle = 1,
    kStateAlerted = 2,           // chooses what to do about the target
    kStateDying = 5
};

// Values of CEnemy::statePhase.
enum {
    kPhaseStart = 0,
    kPhaseRun = 1,
    kPhaseEnd = 5
};

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern const F32 kPi asm("lbl_80406F68");
extern const F32 kHalfPi asm("lbl_80406F70");

U32 CreateEmitter(const char* effect, const Vec3f* pos, const char*, const Vec3f* velocity, int, int, int, int, int)
    asm("ParticleEmitter__Create");
int KillEmitter(U32 id) asm("ParticleEmitter__Kill");

void CEnemy__OnFireGrunt(CEnemy* self);
void CEnemy__OnFireWarrior(CEnemy* self);
void CEnemy__OnFireShaman(CEnemy* self);
void CEnemy__OnFireStalker(CEnemy* self);
void CEnemy__OnFireAngler(CEnemy* self);
void CEnemy__OnFireImp(CEnemy* self);
void CEnemy__OnFirePuffer(CEnemy* self);
void CEnemy__OnFireSpawner(CEnemy* self);
void CEnemy__OnFireOctopus(CEnemy* self);
void CEnemy__OnFireSpider(CEnemy* self);
void CEnemy__OnFireSpiderAngler(CEnemy* self);
void CEnemy__OnFireHappy(CEnemy* self);
}

static inline void SetUp(Vec3f& v, float y) { v.x = 0.0f; v.z = 0.0f; v.y = y; }
static inline void SetZY(Vec3f& v, float z, float y) { v.x = 0.0f; v.z = z; v.y = y; }

static inline void RemoveFire(CEnemy* self)
{
    if (self->effects[0]) {
        KillEmitter(self->effects[0]);
        self->effects[0] = 0;
    }
}

static inline float Square(float x) { return x * x; }

extern "C" {
// State 26: the enemy burns. The fire sound starts with the state, the rest depends on the kind.
void CEnemy__StateOnFire(CEnemy* self)
{
    if (self->statePhase == kPhaseStart) {
        self->envActive = 1;
        self->envActiveLocked = 1;
        CSimple__UpdateCollisionMask(self);
        if (self->loopSounds[0]) SfxLoop__Stop(&self->loopSounds[0]);
        Sfx__Play3D("on_fire_loop", self, 1.0f, 0.0f, &self->loopSounds[0]);
        Sfx__Play3D("ignite_fire", self, 1.0f, 0.0f, 0);
    }
    switch (self->kind) {
    case ENEMY_GRUNT: CEnemy__OnFireGrunt(self); break;
    case ENEMY_WARRIOR: CEnemy__OnFireWarrior(self); break;
    case ENEMY_SHAMAN: CEnemy__OnFireShaman(self); break;
    case ENEMY_STALKER: CEnemy__OnFireStalker(self); break;
    case ENEMY_ANGLER: CEnemy__OnFireAngler(self); break;
    case ENEMY_IMP: CEnemy__OnFireImp(self); break;
    case ENEMY_PUFFER: CEnemy__OnFirePuffer(self); break;
    case ENEMY_SPAWNER: CEnemy__OnFireSpawner(self); break;
    case ENEMY_OCTOPUS: CEnemy__OnFireOctopus(self); break;
    case ENEMY_SPIDER: CEnemy__OnFireSpider(self); break;
    case ENEMY_SPIDER_ANG: CEnemy__OnFireSpiderAngler(self); break;
    case ENEMY_HAPPY: CEnemy__OnFireHappy(self); break;
    }
}

// The routines below have the same plan: run about in panic for some seconds, away from the target when it is near and in
// circles otherwise, and lose health in steps. stateValue is the time of the next step. The turn takes turnTime seconds; wantedYaw is
// a heading when turnAbsolute is set and an angle to turn by when it is not.

// A grunt burns for 5 seconds.
void CEnemy__OnFireGrunt(CEnemy* self)
{
    Vec3f d;
    switch (self->statePhase) {
    case kPhaseStart:
        self->busyUntil = gTime.prevTime + 5.0f;
        self->stateValue = gTime.prevTime + 0.25f;
        CActor__StartAnimation(self, 0x300, 0, 0, 0);
        if (self->effects[0]) KillEmitter(self->effects[0]);
        self->effectPos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "head"));
        SetYZ(d, 2.0f, 1.0f);
        self->effects[0] = CreateEmitter("NMEonFire", &self->effectPos, 0, &d, 0, 0, 0, 0, -1);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        SetYZ(d, 0.0f, 0.1f);
        d = d * self->Rot();
        self->effectPos = CActor__GetBonePosOffset(self, CActor__GetBoneMatrixAlt(self, "head"), &d);
        if (gTime.prevTime > self->busyUntil) {
            CEnemy__SetPhase(self, kPhaseEnd);
            break;
        }
        if (gTime.prevTime > self->stateValue) {
            if (RandRange(&lbl_80405F88, 0.0f, 100.0f) < 75.0f) Sfx__Play3D("woody_on_fire_voice", self, 1.0f, 1.0f, 0);
            self->stateValue = gTime.prevTime + 0.25f;
            self->health -= 0.1f;
            if (self->health <= 0.0f) CEnemy__SetPhase(self, kPhaseEnd);
        }
        self->wantedSpeed = 4.0f;
        self->moveOn = 1;
        self->turnOn = 1;
        if (self->targetDistSq < 36.0f) {
            self->wantedYaw = self->targetYaw + kPi;
            self->turnAbsolute = 1;
            self->turnTime = 0.25f;
        } else {
            self->turnAbsolute = 0;
            self->wantedYaw = kHalfPi;
            self->turnTime = 0.5f;
        }
        break;
    case kPhaseEnd:
        self->moveOn = 0;
        self->turnTime = 0.0f;
        self->wantedSpeed = 0.0f;
        self->turnOn = 0;
        RemoveFire(self);
        if (self->health <= 0.0f) CEnemy__SetState(self, kStateDying);
        else CEnemy__SetState(self, kStateAlerted);
        break;
    }
}

// A warrior burns for 5 seconds.
void CEnemy__OnFireWarrior(CEnemy* self)
{
    Vec3f d;
    switch (self->statePhase) {
    case kPhaseStart:
        self->busyUntil = gTime.prevTime + 5.0f;
        self->stateValue = gTime.prevTime + 0.25f;
        CActor__StartAnimation(self, 0x1300, 0, 0, 0);
        if (self->effects[0]) KillEmitter(self->effects[0]);
        self->effectPos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "head"));
        AddY(self->effectPos, 1.0f);
        SetUp(d, 2.0f);
        self->effects[0] = CreateEmitter("NMEonFire", &self->effectPos, 0, &d, 0, 0, 0, 0, -1);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        SetZY(d, 0.1f, 0.75f);
        d = d * self->Rot();
        self->effectPos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "head"));
        self->effectPos += d;
        if (gTime.prevTime > self->busyUntil) {
            CEnemy__SetPhase(self, kPhaseEnd);
            break;
        }
        if (gTime.prevTime > self->stateValue) {
            if (RandRange(&lbl_80405F88, 0.0f, 100.0f) < 75.0f) Sfx__Play3D("warrior_on_fire_voice", self, 1.0f, 1.0f, 0);
            self->stateValue = gTime.prevTime + 0.25f;
            self->health -= 0.05f;
            if (self->health <= 0.0f) CEnemy__SetPhase(self, kPhaseEnd);
        }
        self->moveOn = 1;
        self->wantedSpeed = 3.0f;
        self->turnOn = 1;
        if (self->targetDistSq < 50.0f) {
            self->wantedYaw = self->targetYaw + kPi;
            self->turnAbsolute = 1;
            self->turnTime = 0.5f;
        } else {
            self->turnAbsolute = 0;
            self->wantedYaw = kHalfPi;
            self->turnTime = 0.6f;
        }
        break;
    case kPhaseEnd:
        self->moveOn = 0;
        self->turnTime = 0.0f;
        self->wantedSpeed = 0.0f;
        self->turnOn = 0;
        RemoveFire(self);
        if (self->health <= 0.0f) CEnemy__SetState(self, kStateDying);
        else CEnemy__SetState(self, kStateAlerted);
        break;
    }
}

// A shaman burns for 5 seconds. It always runs away, and after half a second it loses health in every frame, since the time of
// the next step is not set again.
void CEnemy__OnFireShaman(CEnemy* self)
{
    Vec3f d;
    switch (self->statePhase) {
    case kPhaseStart:
        self->busyUntil = gTime.prevTime + 5.0f;
        self->stateValue = gTime.prevTime + 0.5f;
        CActor__StartAnimation(self, 0x300, 0, 0, 0);
        if (self->effects[0]) KillEmitter(self->effects[0]);
        self->effectPos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "head"));
        SetYZ(d, 2.0f, 1.0f);
        d = d * self->Rot();
        self->effects[0] = CreateEmitter("NMEonFire", &self->effectPos, 0, &d, 0, 0, 0, 0, -1);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        SetYZ(d, 0.0f, 0.1f);
        d = d * self->Rot();
        self->effectPos = CActor__GetBonePosOffset(self, CActor__GetBoneMatrixAlt(self, "head"), &d);
        if (gTime.prevTime > self->busyUntil) {
            CEnemy__SetPhase(self, kPhaseEnd);
            break;
        }
        if (gTime.prevTime > self->stateValue) {
            if (RandRange(&lbl_80405F88, 0.0f, 100.0f) < 50.0f) Sfx__Play3D("shaman_on_fire_voice", self, 1.0f, 1.0f, 0);
            self->health -= 0.1f;
            if (self->health <= 0.0f) CEnemy__SetPhase(self, kPhaseEnd);
        }
        self->moveOn = 1;
        self->wantedSpeed = 4.0f;
        self->turnOn = 1;
        self->turnAbsolute = 1;
        self->wantedYaw = self->targetYaw + kPi;
        self->turnTime = 0.5f;
        break;
    case kPhaseEnd:
        self->moveOn = 0;
        self->turnTime = 0.0f;
        self->wantedSpeed = 0.0f;
        self->turnOn = 0;
        RemoveFire(self);
        if (self->health <= 0.0f) CEnemy__SetState(self, kStateDying);
        else CEnemy__SetState(self, kStateAlerted);
        break;
    }
}

// A stalker burns for 3 seconds, without a cry.
void CEnemy__OnFireStalker(CEnemy* self)
{
    Vec3f d;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->phasingState != 0) CEnemy__StartPhasing(self, 0);
        self->busyUntil = gTime.prevTime + 3.0f;
        self->stateValue = gTime.prevTime + 0.25f;
        CActor__StartAnimation(self, 0x1200, 0, 0, 0);
        if (self->effects[0]) KillEmitter(self->effects[0]);
        self->effectPos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "pelvis"));
        SetYZ(d, 2.0f, 1.0f);
        d = d * self->Rot();
        self->effects[0] = CreateEmitter("NMEonFire", &self->effectPos, 0, &d, 0, 0, 0, 0, -1);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        SetYZ(d, 0.0f, 0.1f);
        d = d * self->Rot();
        self->effectPos = CActor__GetBonePosOffset(self, CActor__GetBoneMatrixAlt(self, "pelvis"), &d);
        if (gTime.prevTime > self->busyUntil) {
            CEnemy__SetPhase(self, kPhaseEnd);
            break;
        }
        if (gTime.prevTime > self->stateValue) {
            self->stateValue = gTime.prevTime + 0.5f;
            self->health -= 0.1f;
            if (self->health <= 0.0f) CEnemy__SetPhase(self, kPhaseEnd);
        }
        self->moveOn = 1;
        self->wantedSpeed = 4.0f;
        self->turnOn = 1;
        if (self->targetDistSq < 36.0f) {
            self->wantedYaw = self->targetYaw + kPi;
            self->turnAbsolute = 1;
            self->turnTime = 0.25f;
        } else {
            self->turnAbsolute = 0;
            self->wantedYaw = kHalfPi;
            self->turnTime = 0.75f;
        }
        break;
    case kPhaseEnd:
        self->moveOn = 0;
        self->turnTime = 0.0f;
        self->wantedSpeed = 0.0f;
        self->turnOn = 0;
        RemoveFire(self);
        if (self->health <= 0.0f) CEnemy__SetState(self, kStateDying);
        else CEnemy__SetState(self, kStateAlerted);
        break;
    }
}

// An angler burns for 5 seconds.
void CEnemy__OnFireAngler(CEnemy* self)
{
    Vec3f d;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->phasingState == 4) CEnemy__StartPhasing(self, 0);
        self->busyUntil = gTime.prevTime + 5.0f;
        self->stateValue = gTime.prevTime + 0.25f;
        CActor__StartAnimation(self, 0x500, 0, 0, 0);
        if (self->effects[0]) KillEmitter(self->effects[0]);
        self->effectPos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "pelvis"));
        SetYZ(d, 2.0f, 1.0f);
        d = d * self->Rot();
        self->effects[0] = CreateEmitter("NMEonFire", &self->effectPos, 0, &d, 0, 0, 0, 0, -1);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        SetYZ(d, 0.0f, 0.1f);
        d = d * self->Rot();
        self->effectPos = CActor__GetBonePosOffset(self, CActor__GetBoneMatrixAlt(self, "pelvis"), &d);
        if (gTime.prevTime > self->busyUntil) {
            CEnemy__SetPhase(self, kPhaseEnd);
            break;
        }
        if (gTime.prevTime > self->stateValue) {
            if (RandRange(&lbl_80405F88, 0.0f, 100.0f) < 75.0f) Sfx__Play3D("angler_on_fire_voice", self, 1.0f, 1.0f, 0);
            self->stateValue = gTime.prevTime + 0.5f;
            self->health -= 0.1f;
            if (self->health <= 0.0f) CEnemy__SetPhase(self, kPhaseEnd);
        }
        self->moveOn = 1;
        self->wantedSpeed = 4.0f;
        self->turnOn = 1;
        if (self->targetDistSq < 25.0f) {
            self->wantedYaw = self->targetYaw + kPi;
            self->turnAbsolute = 1;
            self->turnTime = 0.25f;
        } else {
            self->turnAbsolute = 0;
            self->wantedYaw = kHalfPi;
            self->turnTime = 0.5f;
        }
        break;
    case kPhaseEnd:
        self->moveOn = 0;
        self->turnTime = 0.0f;
        self->wantedSpeed = 0.0f;
        self->turnOn = 0;
        RemoveFire(self);
        if (self->health <= 0.0f) CEnemy__SetState(self, kStateDying);
        else CEnemy__SetState(self, kStateAlerted);
        break;
    }
}

// An imp burns for 5 seconds.
void CEnemy__OnFireImp(CEnemy* self)
{
    Vec3f d;
    switch (self->statePhase) {
    case kPhaseStart:
        self->busyUntil = gTime.prevTime + 5.0f;
        self->stateValue = gTime.prevTime + 0.25f;
        CActor__StartAnimation(self, 0x200, 0, 0, 0);
        if (self->effects[0]) KillEmitter(self->effects[0]);
        self->effectPos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "pelvis"));
        SetYZ(d, 2.0f, 1.0f);
        d = d * self->Rot();
        self->effects[0] = CreateEmitter("NMEonFire", &self->effectPos, 0, &d, 0, 0, 0, 0, -1);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        SetYZ(d, 0.0f, 0.1f);
        d = d * self->Rot();
        self->effectPos = CActor__GetBonePosOffset(self, CActor__GetBoneMatrixAlt(self, "pelvis"), &d);
        if (gTime.prevTime > self->busyUntil) {
            CEnemy__SetPhase(self, kPhaseEnd);
            break;
        }
        if (gTime.prevTime > self->stateValue) {
            if (RandRange(&lbl_80405F88, 0.0f, 100.0f) < 75.0f) Sfx__Play3D("imp_on_fire_voice", self, 1.0f, 1.0f, 0);
            self->stateValue = gTime.prevTime + 0.5f;
            self->health -= 0.1f;
            if (self->health <= 0.0f) CEnemy__SetPhase(self, kPhaseEnd);
        }
        self->moveOn = 1;
        self->wantedSpeed = 6.0f;
        self->turnOn = 1;
        if (self->targetDistSq < 25.0f) {
            self->wantedYaw = self->targetYaw + kPi;
            self->turnAbsolute = 1;
            self->turnTime = 0.25f;
        } else {
            self->turnAbsolute = 0;
            self->wantedYaw = kHalfPi;
            self->turnTime = 0.5f;
        }
        break;
    case kPhaseEnd:
        self->moveOn = 0;
        self->turnTime = 0.0f;
        self->wantedSpeed = 0.0f;
        self->turnOn = 0;
        RemoveFire(self);
        if (self->health <= 0.0f) CEnemy__SetState(self, kStateDying);
        else CEnemy__SetState(self, kStateAlerted);
        break;
    }
}

// A puffer is thrown away from its target and burns until its health is gone. Without a target near it dies at once.
void CEnemy__OnFirePuffer(CEnemy* self)
{
    if (self->targetDistSq > 1000000.0f) {
        CEnemy__SetState(self, kStateDying);
        return;
    }
    Vec3f d;
    switch (self->statePhase) {
    case kPhaseStart:
        self->stateValue = gTime.prevTime + 0.25f;
        CActor__StartAnimation(self, 0x300, 1, 0, 0);
        if (self->effects[0]) KillEmitter(self->effects[0]);
        self->effectPos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "pelvis"));
        SetYZ(d, 2.0f, 1.0f);
        d = d * self->Rot();
        self->effects[0] = CreateEmitter("BurningHappy", &self->effectPos, 0, &d, 0, 0, 0, 0, -1);
        d = self->Pos() - self->goal;
        AddY(d, 1.0f);
        d.Normalize();
        d *= 9.0f;
        self->vel = d;
        self->gravity = -2.0f;
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        SetYZ(d, 0.0f, 0.1f);
        d = d * self->Rot();
        self->effectPos = CActor__GetBonePosOffset(self, CActor__GetBoneMatrixAlt(self, "pelvis"), &d);
        if (self->health <= 0.0f) {
            CEnemy__SetPhase(self, kPhaseEnd);
        } else if (gTime.prevTime > self->stateValue) {
            self->stateValue = gTime.prevTime + 0.5f;
            self->health -= 0.1f;
            if (self->health <= 0.0f) CEnemy__SetPhase(self, kPhaseEnd);
        }
        break;
    case kPhaseEnd:
        RemoveFire(self);
        CEnemy__SetState(self, kStateDying);
        break;
    }
}

// A spawner does not burn.
void CEnemy__OnFireSpawner(CEnemy* self) {}

// Nor does an octopus.
void CEnemy__OnFireOctopus(CEnemy* self) {}

// A spider burns for 3.5 seconds.
void CEnemy__OnFireSpider(CEnemy* self)
{
    Vec3f d;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->phasingState != 0) CEnemy__StartPhasing(self, 0);
        self->busyUntil = gTime.prevTime + 3.5f;
        self->stateValue = gTime.prevTime + 0.25f;
        CActor__StartAnimation(self, 0xB00, 0, 0, 0);
        if (self->effects[0]) KillEmitter(self->effects[0]);
        self->effectPos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "pelvis"));
        SetYZ(d, 2.0f, 1.0f);
        d = d * self->Rot();
        self->effects[0] = CreateEmitter("NMEonFire", &self->effectPos, 0, &d, 0, 0, 0, 0, -1);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        SetYZ(d, 0.0f, 0.1f);
        d = d * self->Rot();
        self->effectPos = CActor__GetBonePosOffset(self, CActor__GetBoneMatrixAlt(self, "pelvis"), &d);
        if (gTime.prevTime > self->busyUntil) {
            CEnemy__SetPhase(self, kPhaseEnd);
            break;
        }
        if (gTime.prevTime > self->stateValue) {
            if (RandRange(&lbl_80405F88, 0.0f, 100.0f) < 75.0f) Sfx__Play3D("spider_on_fire_voice", self, 1.0f, 1.0f, 0);
            self->stateValue = gTime.prevTime + 0.5f;
            self->health -= 0.1f;
            if (self->health <= 0.0f) CEnemy__SetPhase(self, kPhaseEnd);
        }
        self->moveOn = 1;
        self->wantedSpeed = 4.0f;
        self->turnOn = 1;
        if (self->targetDistSq < 25.0f) {
            self->wantedYaw = self->targetYaw + kPi;
            self->turnAbsolute = 1;
            self->turnTime = 0.25f;
        } else {
            self->turnAbsolute = 0;
            self->wantedYaw = kHalfPi;
            self->turnTime = 0.5f;
        }
        break;
    case kPhaseEnd:
        self->moveOn = 0;
        self->turnTime = 0.0f;
        self->wantedSpeed = 0.0f;
        self->turnOn = 0;
        RemoveFire(self);
        if (self->health <= 0.0f) CEnemy__SetState(self, kStateDying);
        else CEnemy__SetState(self, kStateAlerted);
        break;
    }
}

// A spider angler burns for 2.5 seconds.
void CEnemy__OnFireSpiderAngler(CEnemy* self)
{
    Vec3f d;
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->phasingState == 4) CEnemy__StartPhasing(self, 0);
        self->busyUntil = gTime.prevTime + 2.5f;
        self->stateValue = gTime.prevTime + 0.25f;
        CActor__StartAnimation(self, 0xA00, 0, 0, 0);
        if (self->effects[0]) KillEmitter(self->effects[0]);
        self->effectPos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "pelvis"));
        SetYZ(d, 2.0f, 1.0f);
        d = d * self->Rot();
        self->effects[0] = CreateEmitter("NMEonFire", &self->effectPos, 0, &d, 0, 0, 0, 0, -1);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        SetYZ(d, 0.0f, 0.1f);
        d = d * self->Rot();
        self->effectPos = CActor__GetBonePosOffset(self, CActor__GetBoneMatrixAlt(self, "pelvis"), &d);
        if (gTime.prevTime > self->busyUntil) {
            CEnemy__SetPhase(self, kPhaseEnd);
            break;
        }
        if (gTime.prevTime > self->stateValue) {
            if (RandRange(&lbl_80405F88, 0.0f, 100.0f) < 75.0f) Sfx__Play3D("spiderAngler_on_fire_voice", self, 1.0f, 1.0f, 0);
            self->stateValue = gTime.prevTime + 0.5f;
            self->health -= 0.1f;
            if (self->health <= 0.0f) CEnemy__SetPhase(self, kPhaseEnd);
        }
        self->moveOn = 1;
        self->wantedSpeed = 4.0f;
        self->turnOn = 1;
        if (self->targetDistSq < 50.0f) {
            self->wantedYaw = self->targetYaw + kPi;
            self->turnAbsolute = 1;
            self->turnTime = 0.25f;
        } else {
            self->turnAbsolute = 0;
            self->wantedYaw = kHalfPi;
            self->turnTime = 0.5f;
        }
        break;
    case kPhaseEnd:
        self->moveOn = 0;
        self->turnTime = 0.0f;
        self->wantedSpeed = 0.0f;
        self->turnOn = 0;
        RemoveFire(self);
        if (self->health <= 0.0f) CEnemy__SetState(self, kStateDying);
        else CEnemy__SetState(self, kStateAlerted);
        break;
    }
}

// A happy dies at once.
void CEnemy__OnFireHappy(CEnemy* self) { CEnemy__SetState(self, kStateDying); }

// Takes the kind of the enemy from its actor type and gives it the settings of that kind.
void CEnemy__SetDefaultSettings(CEnemy* self)
{
    self->kind = self->actorType - ACTOR_TIKIMENGRUNT;
    switch (self->kind) {
    case ENEMY_GRUNT:
        self->alertDist = 10.0f;
        self->attackRange = 1.0f;
        self->ranged = 0;
        self->health = 1.0f;
        self->shield = 0;
        self->randomScale = 1;
        break;
    case ENEMY_IMP:
        self->alertDist = 10.0f;
        self->attackRange = 1.0f;
        self->ranged = 0;
        self->shield = 0;
        self->health = 1.0f;
        self->randomScale = 0;
        break;
    case ENEMY_PUFFER:
        self->alertDist = 10.0f;
        self->farDist = 4.0f;
        self->nearDist = 1.0f;
        self->ranged = 0;
        self->shield = 0;
        self->health = 1.0f;
        self->randomScale = 0;
        break;
    case ENEMY_STALKER:
        self->alertDist = 10.0f;
        self->farDist = 4.0f;
        self->nearDist = 1.0f;
        self->ranged = 0;
        self->shield = 0;
        self->health = 1.0f;
        self->randomScale = 0;
        self->attackRange = 2.0f;
        break;
    case ENEMY_SPIDER:
        self->alertDist = 15.0f;
        self->nearDist = 5.0f;
        self->attackRange = 2.0f;
        self->health = 2.4f;
        self->ranged = 0;
        self->shield = 0;
        self->randomScale = 0;
        break;
    default:
        self->alertDist = 10.0f;
        self->attackRange = 2.0f;
        self->health = 1.0f;
        self->ranged = 0;
        self->shield = 0;
        self->nearDist = 0.0f;
        self->randomScale = 0;
        self->farDist = 0.0f;
        break;
    }
    self->wander = 0;
    self->maxDistance = 0.0f;
    self->settingSpeed = 0.0f;
    self->idleBehavior = 0;
    self->alertType = 0;
    self->startInactive = 0;
    self->effects[0] = 0;
    self->effects[1] = 0;
    self->gunkHits = 0;
    self->phasing = 0;
    self->phasingBehavior = 0;
    self->phasingState = 0;
    self->groupId = 0;
    self->patrol = 0;
    self->isStationary = 0;
    self->alertDistSq = Square(self->alertDist);
    self->nearDistSq = Square(self->nearDist);
    self->farDistSq = Square(self->farDist);
    self->attackRangeSq = Square(self->attackRange);
    self->respawnTime = 0.0f;
    self->teleportPoints = 0;
    self->scaleHappy = 1.0f;
    int i;
    for (i = 0; i < 3; i++) self->helpers[i] = 0;
    for (i = 0; i < 5; i++) self->trails[i] = 0;
    self->namedPoint = 0;
}

// State 27: thrown by a script, until it reaches the ground or water.
void CEnemy__StateFalling(CEnemy* self)
{
    char unused[16];                    // only shows in the size of the frame
    switch (self->statePhase) {
    case kPhaseStart:
        if (self->kind == ENEMY_IMP) CActor__StartAnimation(self, 0x1200, 0, 0, 0);
        CEnemy__SetPhase(self, kPhaseRun);
        break;
    case kPhaseRun:
        if (self->onGround || self->percentSubmerged > 0.05) CEnemy__SetPhase(self, kPhaseEnd);
        break;
    case kPhaseEnd:
        CEnemy__SetState(self, kStateIdle);
        break;
    }
}

// State 28: stands still with endless health, until something sets the health to 0.
void CEnemy__StateInvulnerable(CEnemy* self)
{
    switch (self->statePhase) {
    case kPhaseStart:
        self->health = 3.39e38f;
        CEnemy__SetPhase(self, kPhaseRun);
        CActor__StartAnimation(self, 0x2000, 0, 0, 0);
        self->moveOn = 0;
        self->turnOn = 0;
        break;
    case kPhaseRun:
        if (self->health <= 0.0f) {
            CEnemy__SetState(self, kStateDying);
            self->stateFlags |= 2;
        }
        break;
    }
}
}
