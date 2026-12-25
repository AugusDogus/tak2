// CPowerCannon, the cannon that an avatar gets into: aiming, firing a shot or a chicken, and saving.
#define OWNS_800DA920
#include "game/functions.h"
#include "game/avatar.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/level.h"
#include "game/model.h"
#include "game/script.h"
#include "game/world.h"
#include "math/geom.h"

enum {
    kActionFire = 1,                    // of the ControllerMap
    kNumWatchers = 3
};

// Weapon types of the shot (WeaponDef::type), kept in CPowerCannon::fireAnimation.
enum {
    kWeaponCannonSmall = 0x3B,
    kWeaponCannonLarge = 0x3C
};

// What a cannon saves in front of the data of CFighter.
struct PowerCannonRecord {
    S32 manned;
    S32 occupied;
    S32 large;
    S32 nextWatcher;                    // 0x0C
    S32 watchers[kNumWatchers];         // 0x10, CActor::saveKey, -1 for none
    S32 unk_1C;                         // never written
};
SIZE_CHECK(PowerCannonRecord, 0x20);

// A bone that a script turns, see ControlSurface__BindBone.
struct ControlSurface {
    GP(Bone) bone;
    Mtx44 rest;                         // 0x04
};
SIZE_CHECK(ControlSurface, 0x44);

extern "C" {
Vec3f BoneWorldPosition(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
int PlayLoop(const char* name, CActor* actor, S32* handle) asm("Sfx__Play3DDefault");  // without volume and pitch, as the original
void* CreateEmitter(const char* name, Vec3f* pos, Vec3f* vel, Vec3f* dir, int, int, int, int, int) asm("ParticleEmitter__Create");
CSimple* CreateActor(const char* type, const char* model, const char*, const char* script, const Vec3f* pos, int visibilitySet,
                     float yaw) asm("Simple__CreateFromType");

void CPowerCannon__StopMoving(CPowerCannon* self);
int CPowerCannon__GetRecordSize(CPowerCannon* self);
}

// CPowerCannon::aimPad is the ControllerMap of the gunner.
static inline ControllerMap* Controls(CPowerCannon* self) { return (ControllerMap*)(void*)self->aimPad; }
static inline void StopTurnSound(CPowerCannon* self)
{
    if (self->turnSound) {
        SfxLoop__Stop(&self->turnSound);
        self->turnSound = 0;
    }
}

CPowerCannon::CPowerCannon() : CFighter(kClass_PowerCannon[0])
{
    for (int i = 0; i < 4; i++) {}      // the constructors of the four vectors at 0x7CC
}

CPowerCannon::~CPowerCannon() { StopTurnSound(this); }

// Setup: points where the level placed it, and is always active unless that is locked.
int CPowerCannon::Simple_v45()
{
    if (!CFighter::Simple_v45()) return 0;
    char surface[] = "throne";
    surfaceType = SurfaceType__ResolveKineticName((char*)(void*)gSurfaces, surface, -1, sizeof(surface));
    SetZ(aimAngles, 0.0f);
    SetY(aimAngles, Atan2(rot.m[6], rot.m[8]));
    aimAngles.x = 0.0f;
    startHeading = Y(aimAngles);
    mountSet = 0;
    large = 0;
    turnSound = 0;
    EventHandler& handler = *this;
    CEventDispatcher__Register((char*)&gEvents, (char*)&handler, EVENT_TO_ACTORS);
    manned = 0;
    occupied = 0;
    aimPad = 0;
    unk_880 = 0.0f;
    unk_864 = 0;
    unk_888 = 0.0f;
    ZeroVec(unk_830);
    startPosition = CActor::pos;
    fireAnimation = -1;
    unk_86C = 0;
    nextWatcher = 0;
    for (int i = 0; i < kNumWatchers; i++) watchers[i] = 0;
    CSimple__AddShadow(this, 0.75f, 0.75f);
    if (envActiveLocked == 0) {
        envActive = 1;
        CSimple__UpdateCollisionMask(this);
    }
    followingPath = 0;
    gravity = 0.0f;
    CPowerCannon__StopMoving(this);
    unk_8A8 = 0;
    firing = 0;
    cooldown = 0.0f;
    return 1;
}

// A hit hurts the gunner.
void CPowerCannon::HandleEvent(int id, void* data, CActor* sender)
{
    switch (id) {
    case EVENT_TO_AVATARS | 0x2C:
        resetting = 1;
        break;
    case EVENT_TO_ACTORS | 0x0F:
        if (occupied) {
            CAvatar__AdjustHealth(gunner, -0.1f);
            CAvatar* avatar = gunner;
            if (avatar->healthState <= 2) {
                CAvatar__StartAnimation(avatar, 0x6E00, 1, 1, 0, 1);
                Sound__Play3DWithSourceAndVolumePitch("hit_grunt", &gunner->CActor::pos, 1.0f, 0.0f, 0);
            }
        }
        break;
    default:
        CFighter::HandleEvent(id, data, sender);
        break;
    }
}

extern "C" {
// An avatar gets in.
void CPowerCannon__Enter(CPowerCannon* self, ControllerMap* controls)
{
    self->aimPad = (InputDevice*)(void*)controls;
    self->unk_884 = 0.0f;
    self->unk_830.Zero();
    self->unk_868 = 0;
    self->occupied = 1;
    self->resetting = 0;
}

// The avatar gets out.
void CPowerCannon__Leave(CPowerCannon* self)
{
    StopTurnSound(self);
    self->aimPad = 0;
    self->occupied = 0;
    self->unk_868 = 1;
    self->resetting = 1;
}
}

void CPowerCannon::Actor_v12() { CFighter::Actor_v12(); }

static inline void SetVelocity(CActor* actor, const Vec3f& v)
{
    Vec3f& vel = actor->vel;
    vel.z = v.z;
    vel.y = v.y;
    vel.x = v.x;
}
static inline int MarkStarted(ts_Thread* thread)
{
    U8 flags = thread->flags;
    thread->flags = flags | TS_STARTED;
    return flags;
}

// Every frame: the stick turns the cannon, the button fires it. In the dinky games it shoots chickens, otherwise the
// weapon that it holds. The rotation is roll, then pitch, then heading.
void CPowerCannon::Actor_v14()
{
    CFighter::Actor_v14();
    float dt = gTime.dt;
    if (resetting) {
        resetTime += dt;
        if (resetTime > 0.3f) CPowerCannon__StopMoving(this);
    }
    if (!manned) return;
    if (aimPad && CWorld__IsAnyPlayerControlled(gWorld)) {
        turnInput = -Controls(this)->stickX;
        tiltInput = Controls(this)->stickY;
        if (cooldown == 0.0f && !firing && ControllerMap__IsHeld((char*)Controls(this), kActionFire, 1)) {
            if (!large) {
                fireAnimation = kWeaponCannonSmall;
                PlayLoop("elec_bang", this, 0);
            } else {
                fireAnimation = kWeaponCannonLarge;
                PlayLoop("elec_bang", this, 0);
            }
            firing = 1;
        } else if ((gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME) && firing && cooldown == 0.0f) {
            firing = 0;
            cooldown = 0.125f;
            U8 bone;
            CActor__GetBoneMatrix(this, "cannon", &bone);
            Vec3f base = BoneWorldPosition(this, bone);
            Vec3f tip = CActor__GetBonePos(this, bone);
            CSimple* chicken =
                CreateActor("chicken", "chicken", "", "environ\\chicken\\chickenProjectile.adb", &base, -1, Y(aimAngles));
            Vec3f velocity = (tip - base) * 45.0f;
            SetVelocity(chicken, velocity);
            Vec3f size(1.5f, 1.5f, 1.5f);
            CSimple__SetScale(chicken, &size);
            CSimple__RunAIScript(chicken);
            U8 flags = MarkStarted(chicken->ts->threads[TS_THREAD_AI]);
            ts_SetVarInt(chicken->ts, TS_THREAD_AI, "avatarID", (int)(CAvatar*)gunner);
            chicken->ts->threads[TS_THREAD_AI]->flags = flags;
            Vec3f up(0.0f, 2.0f, 0.0f);
            Vec3f dir = tip - base;
            Emitter__SetLife((char*)CreateEmitter("ChickCanShoot", &tip, &up, &dir, 0, 0, 1, 0, -1), 1.0f);
        } else if (firing && cooldown == 0.0f) {
            firing = 0;
            cooldown = 1.0f;
            CFighter__AddWeapon(this, fireAnimation);
            CFighter__SelectWeapon(this, fireAnimation);
            CFighter__EnableWeapon(this, 1);
            CFighter__FireWeapon(this, 0, 0, 10.0f);
        } else if (cooldown > 0.0f) {
            cooldown -= dt;
            if (cooldown < 0.0f) cooldown = 0.0f;
        } else if (cooldown < 0.0f) {
            cooldown += dt;
            if (cooldown > 0.0f) cooldown = 0.0f;
        }
    } else {
        tiltInput = turnInput = 0.0f;
    }
    if ((turnInput != 0.0f || tiltInput != 0.0f) && !turnSound) {
        PlayLoop("cannon_turn", this, &turnSound);
    } else if (turnInput == 0.0f && tiltInput == 0.0f && turnSound) {
        SfxLoop__Stop(&turnSound);
        turnSound = 0;
    }
    float turnSpeed = turnInput * 0.9f;
    SetY(aimAngles, Y(aimAngles) + turnSpeed * dt);
    float tiltSpeed = tiltInput * 0.6f;
    aimAngles.x += tiltSpeed * dt;
    aimAngles.x = Clamp(aimAngles.x, -0.75f, 0.53f);
    if (turnRange < 360.0f) {
        float half = Rad(turnRange * 0.5f);
        SetY(aimAngles, Clamp(Y(aimAngles), startHeading - half, startHeading + half));
    }
    rot.SetRotZ(Z(aimAngles));
    rot.RotateX(aimAngles.x);
    rot.RotateY(Y(aimAngles));
    lastHeading = Y(aimAngles);
}

// Without the movement of a mover.
void CPowerCannon::Actor_v16() { CActor::Actor_v16(); }

// The seat is a little below and in front of the bone. It is looked up once, with the variable cannonType of the AI script.
void CPowerCannon::Mover_v59(Vec3f* out)
{
    if (mountSet == 0) {
        F32 scaleX, scaleY, scaleZ, shearXY, shearXZ, shearYZ;
        Matrix__Decompose(&riderBone->bone->def->bind, &mountRotation, &mountPosition, &scaleX, &scaleY, &scaleZ, &shearXY, &shearXZ,
                    &shearYZ);
        large = ts_GetVarInt(ts, TS_THREAD_AI, "cannonType");
        if (large == 0) mountPosition += Vec3f(0.0f, -0.25f, 0.85f);
        else mountPosition += Vec3f(0.0f, -0.35f, 0.9f);
        mountSet = 1;
    }
    Vec3f seat = mountPosition * rot + CActor::pos;
    *out = seat;
}

void CPowerCannon::Mover_v60(Mtx33* out) { out->Assign(mountRotation * rot); }

extern "C" {
// Stops it, and ends the reset.
void CPowerCannon__StopMoving(CPowerCannon* self)
{
    self->PathFollower_v12(0.0f);
    self->moveSpeed = 0.0f;
    self->PathFollower_v16(0.0f);
    self->PathFollower_v15(0.0f);
    self->resetTime = 0.0f;
    self->resetting = 0;
}

// Remembers an actor in place of the oldest of the last three, which gets a message to go (event 0xF1).
void CPowerCannon__AddWatcher(CPowerCannon* self, CActor* watcher)
{
    int i = self->nextWatcher % kNumWatchers;
    if (self->watchers[i]) CEventDispatcher__SendTo(&gEvents, EVENT_TO_ACTORS | 0xF1, 0, self, self->watchers[i]);
    self->watchers[i] = watcher;
    self->nextWatcher++;
}

int CPowerCannon__GetRecordSize(CPowerCannon* self) { return sizeof(PowerCannonRecord); }
}

int CPowerCannon::Actor_v22() { return CPowerCannon__GetRecordSize(this) + CFighter::Actor_v22(); }

int CPowerCannon::Actor_v23(void* data, int save)
{
    PowerCannonRecord* record = (PowerCannonRecord*)data;
    int i;
    if (save) {
        record->occupied = occupied;
        record->manned = manned;
        record->nextWatcher = nextWatcher;
        record->large = large;
        for (i = 0; i < kNumWatchers; i++) {
            if (watchers[i]) record->watchers[i] = watchers[i]->saveKey;
            else record->watchers[i] = -1;
        }
    } else {
        manned = record->manned;
        nextWatcher = record->nextWatcher;
        large = record->large;
        occupied = record->occupied;
        for (i = 0; i < kNumWatchers; i++) {
            if (record->watchers[i] != -1) watchers[i] = (CActor*)CActorMgr__FindBySaveKey(record->watchers[i]);
        }
    }
    CFighter::Actor_v23((char*)record + CPowerCannon__GetRecordSize(this), save);
    return CPowerCannon::Actor_v22();
}
