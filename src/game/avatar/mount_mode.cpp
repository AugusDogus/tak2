// The mode of an avatar on a mount: which mount it takes, the four states of the mode, and the base of these states.
#define OWNS_80129B1C
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/devices.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/script.h"

// The states of AvatarModeMount as they are numbered in a saved game.
enum MountStateId {
    MOUNT_STATE_RIDE = 0,
    MOUNT_STATE_ATTACHED = 1,
    MOUNT_STATE_THRONE = 2      // saved, but not restored
};

// What AvatarModeMount::Save writes.
struct MountSaveRecord {
    S32 mountKey;               // CActor::saveKey, not written without a mount
    S32 state;                  // MountStateId
    S32 unused[2];
};

extern template struct LazyValue<AvatarModeMount, CActor*>;
extern template struct LazyValue<AvatarModeMount, void*>;

extern "C" {
void AvatarModeMount__BeginStep(AvatarModeMount* self, F32 dt);
void AvatarModeMount__Step(AvatarModeMount* self, F32 dt);
void AvatarModeMount__EndStep(AvatarModeMount* self, F32 dt);
int AvatarModeMount__SetMount(AvatarModeMount* self, CActor* mount);
int AvatarModeMount__IsCatapult(AvatarModeMount* self);
int AvatarModeMount__SaveRecordSize();
int AvatarModeMount__GetStateId(AvatarModeMount* self);
void AvatarModeMount__SetStateId(AvatarModeMount* self, int state);
}

static inline int IsRemoved(CAvatar* avatar)
{
    int removed = 0;
    if (avatar->dying && avatar->holdCount <= 0) removed = 1;
    return removed;
}

static inline int WearsGuise(AvatarInventory* inventory)
{
    int wears = 1;
    if (inventory->guise == 0) wears = 0;
    return wears;
}

static inline void SetMountShape(CAvatar* avatar, int x)
{
    S32 v = x;
    avatar->mountShape->Set(&v);
}

static inline void SetIsOnGround(CAvatar* avatar, int x)
{
    S32 v = x;
    avatar->isOnGround->Set(&v);
}

static inline void SelectState(AvatarModeMount* self, AvatarMountState* state) { self->state = self->next = state; }

// The avatar does not collide with its mount and hears when the mount is removed.
static inline void HoldMount(AvatarModeMount* self)
{
    CActor* mount = self->mount;
    self->avatar->ignoreActor = mount;
    if (mount) mount->deathEvents |= EVENT_TO_AVATARS;
}

AvatarModeMount::AvatarModeMount(CAvatar* avatar)
    : AvatarMode(avatar), ride(avatar, this), attached(avatar, this), seat(avatar, this), throne(avatar, this)
{
    mount = 0;
    unk_540 = 0;
    unk_53C = 0;
}

void AvatarModeMount::Init()
{
    onMount.Init(this, &AvatarModeMount::ComputeMount);
    avatar->mount = &onMount;
    onShape.Init(this, &AvatarModeMount::ComputeMountShape);
    avatar->mountShape = &onShape;
    SetMountShape(avatar, 0);
    ride.AvatarMountState_36BC58::Init();
    state = &ride;
    next = &ride;
}

void AvatarModeMount::TuningChanged() {}
int AvatarModeMount::AcceptsStart(Vec3f* pos, float heading) { return 0; }
void AvatarModeMount::Place(Vec3f* pos, float heading) {}

// Takes over when there is a mount, or something to be attached to. An avatar in a guise cannot ride. Most mounts are
// only entered from the air; the power cannon and the nutcracker have their own states.
int AvatarModeMount::WantsControl()
{
    if (IsRemoved(avatar)) return 0;
    if (WearsGuise(avatar->inventory)) return 0;
    if (mount) return 1;
    CActor* found;
    found = 0;
    avatar->mount->Get(&found);
    if (found) {
        S32 onGround;
        avatar->isOnGround->Get(&onGround);
        CActor* actor = found;
        if (IsType(actor, kClass_Simple)) {
            switch (((CSimple*)actor)->actorType) {
            case 15:    // not in the table of type names
                if (onGround) return 0;
                SelectState(this, &ride);
                AvatarModeMount__SetMount(this, actor);
                return 1;
            case ACTOR_RHINO:
                if (onGround) return 0;
                if (((CMover*)actor)->onGround == 0) {
                    DebugPrintf("Mounting rhino - not on ground\n");
                    return 0;
                }
                SelectState(this, &ride);
                AvatarModeMount__SetMount(this, actor);
                return 1;
            case ACTOR_PHOENIX:
                if (onGround) return 0;
                if (((CMover*)actor)->rider) return 0;
                if (ts_GetVarInt(actor->ts, TS_THREAD_AI, "controlActor")) return 0;
                SelectState(this, &ride);
                AvatarModeMount__SetMount(this, actor);
                return 1;
            case ACTOR_BOAR:
                if (onGround) return 0;
                if (!(actor->ts->scriptFlags & 0x10)) return 0;
                SelectState(this, &ride);
                AvatarModeMount__SetMount(this, actor);
                return 1;
            case ACTOR_POWERCANNON:
                if (((CPowerCannon*)actor)->occupied == 1) return 0;
                if (((CPowerCannon*)actor)->manned == 0) return 0;
                mount = actor;
                SelectState(this, &seat);
                AvatarModeMount__SetMount(this, actor);
                return 1;
            case ACTOR_NUTCRACKER:
                mount = actor;
                SelectState(this, &throne);
                AvatarModeMount__SetMount(this, actor);
                return 1;
            }
        } else if (IsType(actor, kClass_Catapult)) {
            if (onGround) return 0;
            if (((CCatapult*)actor)->unk_2BC4 == 0) return 0;
            SelectState(this, &ride);
            AvatarModeMount__SetMount(this, actor);
            return 1;
        }
    }
    void* shape;
    shape = 0;
    avatar->mountShape->Get(&shape);
    if (shape) {
        SelectState(this, &attached);
        return 1;
    }
    return 0;
}

AvatarState* AvatarModeMount::Begin()
{
    state->Begin();
    HoldMount(this);
    return state;
}

void AvatarModeMount::End()
{
    SetIsOnGround(avatar, 0);
    state->End();
    AvatarModeMount__SetMount(this, 0);
}

AvatarState* AvatarModeMount::Continue()
{
    AvatarMountState* old = state;
    if (next != old) {
        old->End();
        next->Begin();
        state = next;
    }
    HoldMount(this);
    return state;
}

extern "C" {
// What the mode itself does in the three parts of a step: nothing.
void AvatarModeMount__BeginStep(AvatarModeMount* self, F32 dt) {}
void AvatarModeMount__Step(AvatarModeMount* self, F32 dt) {}
void AvatarModeMount__EndStep(AvatarModeMount* self, F32 dt) {}

// Sets the mount, 0 for none, and what kind it is: unk_53C a mover, unk_540 a catapult.
int AvatarModeMount__SetMount(AvatarModeMount* self, CActor* mount)
{
    self->mount = mount;
    if (mount) {
        if (IsType(mount, kClass_Mover)) {
            self->unk_53C = 1;
            self->unk_540 = 0;
        } else if (IsType(mount, kClass_Catapult)) {
            self->unk_540 = 1;
            self->unk_53C = 0;
        }
        self->mount->deathEvents |= EVENT_TO_AVATARS;
    } else {
        self->unk_540 = 0;
        self->unk_53C = 0;
    }
    if (!self->mount) self->avatar->mount->Set(&self->mount);
    return 1;
}

// Is the mount a mover?
int AvatarModeMount__IsMover(AvatarModeMount* self) { return self->unk_53C; }

// Is the mount a catapult?
int AvatarModeMount__IsCatapult(AvatarModeMount* self) { return self->unk_540; }

// The mount if it is a mover, otherwise 0.
CMover* CAvatar__GetMount(AvatarModeMount* self)
{
    if (self->unk_53C) return (CMover*)self->mount;
    return 0;
}

// The mount if it is a catapult, otherwise 0.
CCatapult* AvatarModeMount__GetCatapult(AvatarModeMount* self)
{
    if (self->unk_540) return (CCatapult*)self->mount;
    return 0;
}

// AvatarModeMount::ComputeMount: the value of CAvatar::mount is the mount of this mode.
void AvatarModeMount__ComputeMount(AvatarModeMount* self) { self->avatar->mount->Set(&self->mount); }

// The model instance of the mount.
ts_Actor* AvatarModeMount__GetMountInstance(AvatarModeMount* self)
{
    CActor* mount = self->mount;
    if (mount) {
        if (self->unk_53C) return mount->ts;
        if (self->unk_540) return mount->ts;
    }
    return 0;
}

// The mount as a receiver of events.
EventHandler* AvatarModeMount__GetMountEventHandler(AvatarModeMount* self)
{
    CActor* mount = self->mount;
    if (mount) {
        if (self->unk_53C) return &(EventHandler&)*(CMover*)mount;
        if (self->unk_540) return &(EventHandler&)*(CCatapult*)mount;
    }
    return 0;
}

// AvatarModeMount::ComputeMountShape: the value stays as it was set.
void AvatarModeMount__ComputeMountShape(AvatarModeMount* self) { self->onShape.valid = 1; }

// Size of the save record in bytes.
int AvatarModeMount__SaveRecordSize() { return sizeof(MountSaveRecord); }
}

int AvatarModeMount::GetSaveSize() { return AvatarModeMount__SaveRecordSize(); }

int AvatarModeMount::Save(void* data, int save)
{
    MountSaveRecord* record = (MountSaveRecord*)data;
    if (save) {
        if (mount) record->mountKey = mount->saveKey;
        record->state = AvatarModeMount__GetStateId(this);
    } else {
        if (record->mountKey) mount = (CActor*)CActorMgr__FindBySaveKey(record->mountKey);
        AvatarModeMount__SetStateId(this, record->state);
        Begin();
    }
    return AvatarModeMount::GetSaveSize();
}

extern "C" {
// Number of the state that runs. The seat of the power cannon is saved as MOUNT_STATE_RIDE.
int AvatarModeMount__GetStateId(AvatarModeMount* self)
{
    AvatarMountState* state = self->state;
    if (state == &self->ride) return MOUNT_STATE_RIDE;
    if (state == &self->attached) return MOUNT_STATE_ATTACHED;
    if (state == &self->throne) return MOUNT_STATE_THRONE;
    return MOUNT_STATE_RIDE;
}

void AvatarModeMount__SetStateId(AvatarModeMount* self, int state)
{
    switch (state) {
    case MOUNT_STATE_RIDE:
        SelectState(self, &self->ride);
        break;
    case MOUNT_STATE_ATTACHED:
        SelectState(self, &self->attached);
        break;
    }
}
}

// Only the driver of a catapult is hurt, others are protected by their mount.
void AvatarModeMount::Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power)
{
    if (AvatarModeMount__IsCatapult(this) && avatar->healthState <= 2) {
        CAvatar__AdjustHealth(avatar, -power);
        PlayHitVoiceOver((char*)avatar);
    }
}

AvatarMountState::AvatarMountState(CAvatar* avatar, AvatarModeMount* mode) : AvatarState(avatar) { this->mode = mode; }

void AvatarMountState::Begin() { CAvatar__SetInputMap(avatar, &inputs); }
void AvatarMountState::Think() {}
void AvatarMountState::BeginStep(F32 dt) { AvatarModeMount__BeginStep(mode, dt); }
void AvatarMountState::Step(F32 dt) { AvatarModeMount__Step(mode, dt); }
void AvatarMountState::EndStep(F32 dt) { AvatarModeMount__EndStep(mode, dt); }
void AvatarMountState::AfterSteps() {}
