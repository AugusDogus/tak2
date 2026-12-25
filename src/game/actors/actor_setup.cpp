// CActor: creation and removal, the model instance, placing it on the stage, and the motion files.
#include "game/functions.h"
#include "game/actor.h"
#include "game/animation.h"
#include "game/chain.h"
#include "game/events.h"
#include "game/files.h"
#include "game/model.h"
#include "game/script.h"
#include "game/inline/actor.h"

enum { kMixerEntries = 7 };

extern "C" void* memset(void*, int, unsigned);

S32 gActorSerial = 0;
S32 gEventActorRemoved = 0;

CActor::CActor(const TypeId& id) : CStageEntity(id) { CActor__Construct(this); }

CActor::~CActor()
{
    if (chains) BoneChainSet__Destroy(chains, 3);
    AnimMixer__Destroy(ts->mixer);
    for (int i = 0; i < TS_THREAD_COUNT; i++) {
        if (ts->threads[i]) AnimScript__DestroyThread((ts_Actor*)ts, i);
    }
    CActor__ReleaseModel(this);
    CActor__RemoveFromLists(this);
    if (deathEvents && gEventActorRemoved) CEventDispatcher__SendToAll(&gEvents, deathEvents | gEventActorRemoved, 0, this);
    delete (CActorSoundEmitter*)sounds;
    MemFree(ts);
}

extern "C" {
// The part of the constructor after the base class.
void CActor__Construct(CActor* self)
{
    ts_Actor* ts = (ts_Actor*)MemAlloc(sizeof(ts_Actor), 8);
    self->ts = ts;
    memset(ts, 0, sizeof(ts_Actor));
    self->ts->info = &self->ts->actorInfo;
    self->ts->self = self->ts;
    CActor__ResetPlacement(self);
    self->listNodes = 0;
    self->maxStep = 100.0f;
    self->deleteWhenUnlisted = 0;
    self->dying = 0;
    self->holdCount = 0;
    self->deathEvents = 0;
    self->unk_AC = 0;
    self->category |= kLayerActors;
    self->serial = gActorSerial++;
    self->chains = 0;
    self->secondaryModels = 0;
    self->collision = 0;
    self->forceUpdate = 0;
    self->active = 1;
    self->saveKey = IdGenerator__Allocate(&gScriptSystem);
    self->firstLights = 0;
    self->sounds = new CActorSoundEmitter(self, (int)Sfx__GetEnvGroupName());
}
}

int CActor::CreateInstance(ModelRef* model)
{
    if (!CActor__CreateInstance(this, model)) return 0;
    Skeleton* skeleton = ts->skeleton;
    if (skeleton) ts->mixer = (AnimMixer*)AnimMixer__Create(kMixerEntries, skeleton);
    else ts->mixer = 0;
    chains = (BoneChainSet*)BoneChainSet__CreateFromModel(ts);
    SetupChains();
    for (int i = 0; i < 4; i++) AnimPlayer__SetRate(&ts->players[i], 1.0f);
    for (int i = 0; i < TS_THREAD_COUNT; i++) ts->threads[i] = 0;
    light.source = kLightNone;
    light.floor = 0.0f;
    CActor__ResetLight(this);
    deathDelay = 0.0f;
    deathEvents = 0;
    firstLights = ts->lights;
    return 1;
}

extern "C" {
// Creates the instance from a model, and the secondary model if it is one. Returns 0 if there is nothing to show.
// The loops over the models run at most once: a reference holds one.
int CActor__CreateInstance(CActor* self, ModelRef* model)
{
    if (!model) return 0;
    int secondary = 0;
    CActor__ReleaseModel(self);
    Model* rest = 0;
    ModelRef main = *model;
    while (main.model && main.model->type == kObjectSecondaryModel) {
        secondary++;
        main.model = 0;
    }
    int found = 0;
    if (main.model || main.lods) {
        if (!Instance__InitFromModel(&main, self->ts, &self->ts->actorInfo, 0)) goto failed;
        self->ts->actorInfo.actor = self;
        found = 1;
        SceneMgr__AttachInstance(self->ts, 0, 0);
    }
    while (rest) {
        if (rest->type != kObjectSecondaryModel) found++;
        else secondary++;
    }
    if (!found) {
        if (!secondary) {
        failed:     // one shared exit
            return 0;
        }
        Instance__InitDummy(self->ts, &self->ts->actorInfo);
        self->ts->actorInfo.actor = self;
    }
    if (secondary > 0) {
        self->secondaryModels = SecondaryModelSet__Construct((SecondaryModelSet*)Heap_New(sizeof(SecondaryModelSet)), secondary,
            (ts_Actor*)self->ts);
        rest = model->model;
        while (rest && rest->type == kObjectSecondaryModel) {
            if (!SecondaryModelSet__AddModel(self->secondaryModels, (ClothDef*)rest, self)) goto failed;
            break;
        }
        self->ts->model = self->secondaryModels->instances->model;
    }
    self->ts->modelSlots[0] = *model;
    self->ts->modelSlotState[0] = self->ts->lodData[0][0];
    self->unk_11C = 0;
    return 1;
}

// Takes the model off the stage and frees it.
void CActor__ReleaseModel(CActor* self)
{
    CActor__ClearModelSlots(self, self->ts);
    ts_Actor* ts = self->ts;
    if (ts && !self->secondaryModels) {
        SceneMgr__DetachInstance(ts, 0);
        RenderInstance__FreeSkeleton(self->ts);
    }
    if (self->secondaryModels) SecondaryModelSet__Destroy(self->secondaryModels, 3);
    self->secondaryModels = 0;
}

// Puts the model into the visibility set with this name.
void CActor__SetVisibilitySetByName(CActor* self, const char* name)
{
    ts_Actor* ts = self->ts;
    if (ts && !self->secondaryModels) SceneMgr__AttachInstance(ts, 0, name);
    if (self->secondaryModels) SecondaryModelSet__SetVisibilitySetByName(self->secondaryModels, name);
}

// The same with the number of the set.
void CActor__SetVisibilitySetByIndex(CActor* self, int index)
{
    ts_Actor* ts = self->ts;
    if (ts && !self->secondaryModels) SceneMgr__AttachInstanceToPartition(ts, index, 0);
    if (self->secondaryModels) SecondaryModelSet__SetVisibilitySetByIndex(self->secondaryModels, index);
}

// Shows another instance in place of the current one, which it returns.
ts_Actor* CActor__ReplaceInstance(CActor* self, ts_Actor* ts)
{
    SceneMgr__DetachInstance(self->ts, 0);
    ts_Actor* old = self->ts;
    self->ts = ts;
    SceneMgr__AttachInstance(ts, 0, 0);
    ShadowMgr__ReplaceInstance(old, ts);
    return old;
}

// Has the actor deleted after a delay in seconds, or right away if that is 0 and the actor allows it.
void CActor__MarkForDeath(CActor* self, float delay)
{
    if (delay > 0.0f) self->deathDelay = delay;
    else self->dying = self->CanRemove();
}

// Places it at the origin, at rest.
void CActor__ResetPlacement(CActor* self)
{
    self->pos.Zero();
    self->rot.SetIdentity();
    self->Stop();
    self->OnMoved();
    self->UpdateInstanceMatrix();
}
}

// yaw is in radians.
void CActor::PlaceAt(F32 x, F32 z, F32 yaw)
{
    pos.Set(x, 0.0f, z);
    rot.SetRotY(yaw);
    Stop();
    OnMoved();
    UpdateInstanceMatrix();
}

extern "C" {
// Places it at rest. The angles are in degrees and turn it about z, then x (with the sign reversed), then y.
void CActor__PlaceEuler(CActor* self, const Vec3f* pos, const Vec3f* angles)
{
    self->pos = *pos;
    self->rot.SetRotZ(Rad(angles->z));
    self->rot.RotateX(Rad(-angles->x));
    self->rot.RotateY(Rad(angles->y));
    self->Stop();
    self->OnMoved();
    self->UpdateInstanceMatrix();
}

// Places it at rest.
void CActor__Place(CActor* self, const Vec3f* pos, const Mtx33* rot)
{
    self->pos = *pos;
    self->rot.Assign(*rot);
    self->Stop();
    self->OnMoved();
    self->UpdateInstanceMatrix();
}

// Retail has the constants of seven more functions here, which its linker dropped: CActor__Dropped1 to CActor__Dropped7. Their code is a guess.

// Places it at rest, turned about y only.
void CActor__Dropped1(CActor* self, const Vec3f* pos, float yaw)
{
    self->pos = *pos;
    self->rot.SetRotY(yaw);
    self->Stop();
    self->OnMoved();
    self->UpdateInstanceMatrix();
}

// Stops it.
void CActor__Dropped2(CActor* self)
{
    self->Stop();
}

// Shows it at another place and leaves the actor where it is.
void CActor__Dropped3(CActor* self, const Vec3f* pos, const Mtx33* rot) { self->ts->mtx.Set(*rot, *pos); }

// Sets the rotation to none.
void CActor__Dropped4(CActor* self)
{
    self->rot.SetIdentity();
    self->UpdateInstanceMatrix();
}

// Sets the matrix of the instance to none.
void CActor__Dropped5(CActor* self) { self->ts->mtx.SetIdentity(); }

// The place of the actor as a matrix.
void CActor__Dropped6(CActor* self, Mtx44* out) { out->Set(self->rot, self->pos); }

// The rotation of the actor as a matrix.
void CActor__Dropped7(CActor* self, Mtx44* out) { out->Set(self->rot); }

// Loads the animations and up to two scripts for the first two animation threads. Each script starts at its entry, 0xFFFF for
// none. A null or empty name loads nothing.
void CActor__LoadMotion(CActor* self, const char* animations, const char* script, int entry, const char* script2, int entry2)
{
    LoadContext__LoadActorMotion(&gDataPath, self->ts, animations, script, entry, script2, entry2);
}

// The same from another directory, if one is given. Returns 0 if nothing was loaded.
int CActor__LoadMotionFrom(CActor* self, const char* path, const char* animations, const char* script, int entry,
                           const char* script2, int entry2)
{
    if (path) LoadContext__PushPath(&gDataPath, path);
    int loaded = LoadContext__LoadActorMotion(&gDataPath, self->ts, animations, script, entry,
        script2, entry2);
    if (path) LoadContext__PopPath(&gDataPath);
    return loaded;
}

// Starts an animation, by its number in the table, on one of the four players. flags: kAnim bits. Without allGroups it moves
// only the bone groups that it has tracks for.
void CActor__StartAnimationById(CActor* self, int id, int flags, int allGroups, int priority, int player)
{
    ts_Actor* ts = self->ts;
    Animation* animation = AnimationTable__GetById(ts->animations, id);
    Instance__StartAnimation((int)self, ts, animation, flags, allGroups, priority, player);
}

// Stops what a player plays: any animation if id is negative, otherwise only the one with that number.
void CActor__StopAnimationById(CActor* self, int id, int player)
{
    if (id >= 0) {
        ts_Actor* ts = self->ts;
        AnimPlayer* p = &ts->players[player];
        void* animation = (void*)AnimationTable__GetById(ts->animations, id);
        if (p->current != animation) return;
    }
    Instance__StopAnimation(self->ts, player);
}
}
