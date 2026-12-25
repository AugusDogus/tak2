// The dying state of the enemies: how each kind is thrown back and bursts. respawnTime holds the time of the burst here.
#define OWNS_800C5FA4
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/script.h"
#include "game/world.h"
#include "math/geom.h"

// CEnemy::stateFlags
enum { kEnemyBurstNow = 2 };        // dies without the usual delay

// CEnemy::state
enum {
    kEnemyStateHoldTarget = 16,     // an angler has caught the avatar
    kEnemyStateBurning = 26
};

extern "C" {
int PlayLoop(const char* name, CActor* actor, S32* handle) asm("Sfx__Play3DDefault");   // without volume and pitch, as the original
Vec3f BonePoint(CActor* actor, int bone, const Vec3f& offset) asm("CActor__GetBonePosOffset");
int CreateEmitter(const char* name, Vec3f* pos, int, Vec3f* vel, int, int, int, int, int) asm("ParticleEmitter__Create");
int AttachEffect(const char* name, CActor* actor, void* bone, float t, float unk) asm("Attacher__AttachEmitterToBone");

void CEnemy__DyingStalker(CEnemy* self);
void CEnemy__DyingHappy(CEnemy* self);
void CEnemy__DyingSpawner(CEnemy* self);
void CEnemy__DyingPuffer(CEnemy* self);
void CEnemy__DyingSpiderAngler(CEnemy* self);
void CEnemy__DyingSpider(CEnemy* self);
void CEnemy__DyingAngler(CEnemy* self);
void CEnemy__DyingOctopus(CEnemy* self);
void CEnemy__DyingImp(CEnemy* self);
}

// The burst of all enemies of this file except ENEMY_HAPPY.
static inline void SpawnDeathCloud(CEnemy* self)
{
    ParticleEffect__Spawn("NMOctoDie", &self->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}

// The target of a puffer, an avatar whose head it holds.
static inline CAvatar* Target(CEnemy* self) { return (CAvatar*)PORT_ADDR(self->target); }

extern "C" {
// One step of the dying state. A phasing enemy becomes visible, and at the start the level script and
// the actors are told which group has lost a member. CEnemy::busy ends with an event in the animation that was started.
void CEnemy__DyingState(CEnemy* self)
{
    if (self->phasing && self->phasingState != 0 && self->phasingState != 5) CEnemy__StartPhasing(self, 0);
    CEnemy__StopWeapon(self);
    if (self->statePhase == 0) CEventDispatcher__SendToAll(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | 0x153, &self->groupId, self);
    switch (self->kind) {
    case ENEMY_GRUNT: CEnemy__GruntDeath((char*)self); break;
    case ENEMY_WARRIOR: CEnemy__WarriorDeath((char*)self); break;
    case ENEMY_SHAMAN: CEnemy__ShamanDeath((char*)self); break;
    case ENEMY_IMP: CEnemy__DyingImp(self); break;
    case ENEMY_OCTOPUS: CEnemy__DyingOctopus(self); break;
    case ENEMY_SPIDER: CEnemy__DyingSpider(self); break;
    case ENEMY_SPIDER_ANG: CEnemy__DyingSpiderAngler(self); break;
    case ENEMY_ANGLER: CEnemy__DyingAngler(self); break;
    case ENEMY_PUFFER: CEnemy__DyingPuffer(self); break;
    case ENEMY_SPAWNER: CEnemy__DyingSpawner(self); break;
    case ENEMY_STALKER: CEnemy__DyingStalker(self); break;
    case ENEMY_HAPPY: CEnemy__DyingHappy(self); break;
    }
}

// Stalker: pushed away from its goal at 2.5, falls, and bursts 1.5 seconds later or at once with kEnemyBurstNow.
void CEnemy__DyingStalker(CEnemy* self)
{
    Vec3f v;
    if (self->busy) return;
    switch (self->statePhase) {
    case 0: {
        if (self->group) EnemyGroup__ReleaseAttackPoint(self->group, self);
        Clock* clock = &gTime;
        self->respawnTime = clock->prevTime + 1.5f;
        v = self->Pos() - self->goal;
        NormFast(v);
        v = v * 2.5f;
        if (self->kind == ENEMY_STALKER) {
            if (self->effects[0]) {
                ParticleEmitter__Kill((void*)self->effects[0]);
                self->effects[0] = 0;
            }
            self->gravity = -9.8f;
            CActor__StartAnimation(self, 0x400, 1, 0, 0);
            CEnemy__SetPhase(self, 1);
            if (!(self->stateFlags & kEnemyBurstNow)) {
                self->busy = 1;
                self->busySince = clock->prevTime;
            }
        }
        self->vel = v;
        break;
    }
    case 1:
        ZeroVec(v);
        self->vel = v;
        if (self->stateFlags & kEnemyBurstNow) {
            Sfx__Play3DAtPos("stalker_explode", &self->CActor::pos, 0);
            SpawnDeathCloud(self);
            CEnemy__DropPickup(self);
            CActor__MarkForDeath(self, 0.0f);
        } else if (self->respawnTime < gTime.prevTime) {
            CEnemy__DropPickup(self);
            Sfx__Play3DAtPos("stalker_explode", &self->CActor::pos, 0);
            SpawnDeathCloud(self);
            CActor__MarkForDeath(self, 0.0f);
        } else {
            ZeroVec(v);
            self->vel = v;
        }
        break;
    }
}

// Happy: flies off spinning for 2 seconds, or 4 with a flame on its head when it was burning, and bursts in phase 5.
// Then it is removed, but one with a path hides at its home and starts again after respawnTime seconds.
void CEnemy__DyingHappy(CEnemy* self)
{
    Vec3f v, w;
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        SfxLoop__Stop(&self->loopSounds[0]);
        v.Set(0.0f, 4.0f, -2.0f);
        v = v * self->Rot();
        CActor__StartAnimation(self, 0x300, 1, 0, 0);
        Sound__Play3DWithSourceAndVolumePitch("happy_hit", (void*)&self->Pos(), 1.0f, 0.0f, 0);
        Sound__Play3DWithSourceAndVolumePitch("happy_hit_voice", (void*)&self->Pos(), 1.0f, 0.0f, 0);
        Sfx__Play3D("happy_spinning_loop", self, 1.0f, 0.0f, (int*)&self->loopSounds[0]);
        self->busyUntil = gTime.prevTime + 2.0f;
        if (self->prevState == kEnemyStateBurning) {
            if (self->effects[0]) {
                ParticleEmitter__Kill((void*)self->effects[0]);
                self->effects[0] = 0;
            }
            self->effectPos = CActor__GetBonePos(self, CActor__GetBoneMatrixAlt(self, "head"));
            self->busyUntil += 2.0f;
            ZeroVec(w);
            SetY(w, 2.0f);
            SetZ(w, 1.0f);
            self->effects[0] = CreateEmitter("BurningHappy", &self->effectPos, 0, &w, 0, 0, 0, 0, -1);
            v = self->Pos() - self->goal;
            AddY(v, 1.0f);
            v.Normalize();
            v *= 6.0f;
            self->gravity = -1.5f;
            self->followingPath = 0;
        }
        self->vel = v;
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (self->effects[0]) {
            ZeroVec(w);
            SetZ(w, 0.1f);
            w = w * self->Rot();
            self->effectPos = BonePoint(self, CActor__GetBoneMatrixAlt(self, "head"), w);
        }
        if (gTime.prevTime > self->busyUntil) {
            self->partner = 0;
            CEnemy__SetPhase(self, 5);
        }
        break;
    case 5:
        if (self->effects[0]) {
            ParticleEmitter__Kill((void*)self->effects[0]);
            self->effects[0] = 0;
        }
        SfxLoop__Stop(&self->loopSounds[0]);
        v = self->Pos();
        if (self->path) {
            self->patrol = 1;
            CFloater__SetPosition(self, &self->home);
            self->Actor_v11(1);
            self->busyUntil = gTime.prevTime + self->respawnTime;
            CEnemy__SetPhase(self, 3);
        } else {
            CActor__MarkForDeath(self, 0.0f);
        }
        Sfx__Play3DAtPos("happy_explode", (Vec3f*)&self->Pos(), 0);
        ParticleEffect__Spawn("GunkieDie", &v, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        break;
    case 3:
        if (gTime.prevTime > self->busyUntil) CEnemy__SetState(self, 1);
        break;
    }
}

// Spawner: thrown away from the hit at 6, 4 upwards, and bursts 2 seconds later. Its horizontal speed drops by 5 percent
// in every frame. With kEnemyBurstNow it bursts at the start, but is thrown as well.
void CEnemy__DyingSpawner(CEnemy* self)
{
    Vec3f v = self->vel;
    v = v * 0.95f;
    SetY(v, Y(self->vel));
    self->vel = v;
    if (self->busy) return;
    switch (self->statePhase) {
    case 0:
        SfxLoop__Stop(&self->loopSounds[0]);
        SfxLoop__Stop(&self->loopSounds[1]);
        self->envActive = 1;
        self->envActiveLocked = 1;
        CSimple__UpdateCollisionMask(self);
        if (self->effects[0]) {
            ParticleEmitter__Kill((void*)self->effects[0]);
            self->effects[0] = 0;
        }
        if (self->stateFlags & kEnemyBurstNow) {
            CEnemy__DropPickup(self);
            Sfx__Play3DAtPos("spawner_explode", &self->CActor::pos, 0);
            SpawnDeathCloud(self);
            CActor__MarkForDeath(self, 0.0f);
        }
        self->respawnTime = gTime.prevTime + 2.0f;
        v = self->Pos() - self->hit.point;
        SetY(v, 0.0f);
        v.Normalize();
        v = v * 6.0f;
        SetY(v, 4.0f);
        CActor__StartAnimation(self, 0x200, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        self->vel = v;
        self->gravity = -9.0f;
        self->turnOn = 0;
        self->moveOn = 0;
        self->busy = 1;
        self->busySince = gTime.prevTime;
        break;
    case 1:
        if (self->respawnTime < gTime.prevTime) {
            CEnemy__DropPickup(self);
            Sfx__Play3DAtPos("spawner_explode", &self->CActor::pos, 0);
            SpawnDeathCloud(self);
            CActor__MarkForDeath(self, 0.0f);
        }
        break;
    case 5:
        break;
    }
}

// Puffer: lets go of the avatar, whose head gets its normal size back, and is thrown away from the hit at 6, 11 upwards.
// While it is busy it is removed as soon as it is 25 below its home. With kEnemyBurstNow it bursts at once.
void CEnemy__DyingPuffer(CEnemy* self)
{
    if (self->busy != 0) {
        if (self->CActor::pos.y < self->home.y - 25.0f) CActor__MarkForDeath(self, 0.0f);
        return;
    }
    Vec3f v;
    switch (self->statePhase) {
    case 0:
        if (self->effects[0]) ParticleEmitter__Kill((void*)self->effects[0]);
        Target(self)->headScale = 1.0f;
        Target(self)->headScaleRest = 1.0f;
        if (self->holding) {
            Target(self)->held = 0;
            self->holding = 0;
        }
        self->envActive = 1;
        self->envActiveLocked = 1;
        CSimple__UpdateCollisionMask(self);
        self->unk_948 = self->Pos().y;
        if (self->trails[0]) Attacher__FreeById(self->trails[0]);
        if (self->stateFlags & kEnemyBurstNow) {
            CEnemy__DropPickup(self);
            Sfx__Play3DAtPos("puffer_explode", &self->CActor::pos, 0);
            SpawnDeathCloud(self);
            CActor__MarkForDeath(self, 0.0f);
        } else {
            self->gravity = -15.0f;
            v = self->Pos() - self->hit.point;
            NormFast(v);
            v = v * 6.0f;
            SetY(v, 11.0f);
            AddY(self->CActor::pos, 0.5f);
            self->unk_A28 = 0;
            self->turnOn = 1;
            self->wantedYaw = 0.0f;
            self->unk_A34 = 0.0f;
            CActor__StartAnimation(self, 0x600, 1, 0, 0);
            SfxLoop__Stop(&self->loopSounds[0]);
            PlayLoop("puffer_dead_spin_loop", self, &self->loopSounds[0]);
            CEnemy__SetPhase(self, 1);
            self->vel = v;
            self->busy = 1;
            self->busySince = gTime.prevTime;
        }
        break;
    case 1:
        SfxLoop__Stop(&self->loopSounds[0]);
        self->gravity = -9.81f;
        ZeroVec(v);
        self->vel = v;
        self->ignoreInterface = 0;
        self->ignoreActor = 0;
        self->ignoredActor = 0;
        CEnemy__SetPhase(self, 5);
        break;
    case 5:
        break;
    }
}

// Angler spider: hops away from its goal, 6 upwards, and bursts when it is no longer busy. respawnTime is set, but not used here.
void CEnemy__DyingSpiderAngler(CEnemy* self)
{
    if (self->busy != 0) return;
    Vec3f v;
    switch (self->statePhase) {
    case 0: {
        Clock* clock = &gTime;
        self->respawnTime = clock->prevTime + 3.0f;
        v = self->Pos() - self->goal;
        NormFast(v);
        SetY(v, 6.0f);
        self->vel = v;
        CActor__StartAnimation(self, 0x700, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        self->busy = 1;
        self->busySince = clock->prevTime;
        break;
    }
    case 1:
        CActor__MarkForDeath(self, 0.0f);
        v = self->CActor::pos;
        AddY(v, 1.0f);
        CEnemy__DropPickup(self);
        Sfx__Play3DAtPos("spiderAngler_explode", &self->CActor::pos, 0);
        SpawnDeathCloud(self);
        break;
    }
}

// Spider: slides away from its goal and bursts when it is no longer busy.
void CEnemy__DyingSpider(CEnemy* self)
{
    if (self->busy != 0) return;
    Vec3f v;
    switch (self->statePhase) {
    case 0: {
        Clock* clock = &gTime;
        self->respawnTime = clock->prevTime + 3.0f;
        v = self->Pos() - self->goal;
        NormFast(v);
        SetY(v, 0.0f);
        self->vel = v;
        CActor__StartAnimation(self, 0x500, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        self->busy = 1;
        self->busySince = clock->prevTime;
        break;
    }
    case 1:
        CActor__MarkForDeath(self, 0.0f);
        v = self->CActor::pos;
        AddY(v, 1.0f);
        CEnemy__DropPickup(self);
        Sfx__Play3DAtPos("spider_explode", &self->CActor::pos, 0);
        SpawnDeathCloud(self);
        break;
    }
}

// Angler: hops away from its goal, 6 upwards, and bursts when it is no longer busy. An avatar that it has caught and hidden
// appears again and gets its controls back.
void CEnemy__DyingAngler(CEnemy* self)
{
    if (self->busy != 0) return;
    Vec3f v;
    switch (self->statePhase) {
    case 0:
        self->respawnTime = gTime.prevTime + 3.0f;
        v = self->Pos() - self->goal;
        NormFast(v);
        SetY(v, 6.0f);
        self->vel = v;
        CActor__StartAnimation(self, 0x900, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        if (self->prevState == kEnemyStateHoldTarget) {
            CActor* caught = self->target;
            if (caught->ts->flags & kInstanceHidden) {
                gWorld->inputDisabled = 0;
                CAvatar__EnableControl(caught, 1);
                caught->Actor_v11(0);
            }
        }
        self->busy = 1;
        self->busySince = gTime.prevTime;
        break;
    case 1:
        CActor__MarkForDeath(self, 0.0f);
        v = self->CActor::pos;
        AddY(v, 1.0f);
        CEnemy__DropPickup(self);
        Sfx__Play3DAtPos("bamboo_gate_smash", &self->CActor::pos, 0);
        SpawnDeathCloud(self);
        break;
    }
}

// Octopus: its missiles disappear, it is blown away from its goal at 6, 4 upwards, without gravity, and bursts a quarter of
// a second later.
void CEnemy__DyingOctopus(CEnemy* self)
{
    if (self->busy != 0) return;
    Vec3f v;
    switch (self->statePhase) {
    case 0:
        CActor__RemoveMissiles((int)self);
        CFighter__EnableWeapon(self, 0);
        SfxLoop__Stop(&self->loopSounds[0]);
        SfxLoop__Stop(&self->loopSounds[1]);
        self->respawnTime = gTime.prevTime + 0.25f;
        v = self->Pos() - self->goal;
        NormFast(v);
        self->gravity = 0.0f;
        v = v * 6.0f;
        SetY(v, 4.0f);
        self->vel = v;
        self->Actor_v17();
        self->Actor_v20();
        if (self->effects[0]) {
            ParticleEmitter__Kill((void*)self->effects[0]);
            self->effects[0] = 0;
        }
        CActor__StartAnimation(self, 0x500, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        break;
    case 1:
        if (gTime.prevTime > self->respawnTime) {
            self->gravity = -9.81f;
            CActor__MarkForDeath(self, 0.0f);
            v = self->vel;
            CEnemy__DropPickup(self);
            Sfx__Play3DAtPos("octopus_explode", &self->CActor::pos, 0);
            SpawnDeathCloud(self);
        }
        break;
    }
}

// Imp: leaves its group, fades to nothing while it is blown away from its goal at 4.5, 4 upwards, without gravity and with
// an effect on its head, and bursts half a second later.
void CEnemy__DyingImp(CEnemy* self)
{
    if (self->busy != 0) return;
    Vec3f v;
    switch (self->statePhase) {
    case 0:
        if (self->group) EnemyGroup__ReleaseAttackPoint(self->group, self);
        self->respawnTime = gTime.prevTime + 0.5f;
        v = self->Pos() - self->goal;
        NormFast(v);
        v = v * 4.5f;
        CProtagonist__DisableCollision(self);
        self->wantedYaw = self->targetYaw;
        self->unk_A34 = 0.0f;
        self->unk_A28 = 1;
        self->turnOn = 1;
        SetY(v, 4.0f);
        self->gravity = 0.0f;
        CSimple__AlphaToTarget(self, 0.0f, 0.35f, 0);
        CActor__StartAnimation(self, 0xC00, 1, 0, 0);
        CEnemy__SetPhase(self, 1);
        self->vel = v;
        v = -v;
        self->trails[0] = (void*)AttachEffect("ImpDieBlowBack", self, CActor__GetBoneById(self, CActor__GetBoneMatrixAlt(self, "head")),
            0.0f, 0.0f);
        break;
    case 1:
        self->onGround = 0;
        self->ts->scriptFlags &= ~0x10000000;
        if (self->respawnTime < gTime.prevTime) {
            self->gravity = -9.81f;
            if (self->trails[0]) Attacher__FreeById(self->trails[0]);
            CActor__MarkForDeath(self, 0.0f);
            Sfx__Play3DAtPos("imp_explode", &self->CActor::pos, 0);
            SpawnDeathCloud(self);
            v = self->CActor::pos;
            SetY(v, self->goal.y + 1.0f);
            CSimple__DestroyShadow(self);
            CEnemy__DropPickup(self);
        }
        break;
    }
}
}
