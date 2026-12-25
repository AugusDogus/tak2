// CActor: creation and removal, the model instance, placing it on the stage, and the motion files.
#define OWNS_80239820
#include "game/functions.h"
#include "game/actor.h"
#include "game/animation.h"
#include "game/chain.h"
#include "game/events.h"
#include "game/files.h"
#include "game/model.h"
#include "game/script.h"

enum { kMixerEntries = 7 };

extern "C" {
extern U32 lbl_8040576C;            // EVENT_ACTOR_REMOVED
void* memset(void*, int, unsigned);

void BoneChainSet__Destroy(BoneChainSet* self, int flags);
BoneChainSet* BoneChainSet__CreateFromModel(ts_Actor* ts);
void CActor__ctor_8023A9C0(CActor* self);
int CActor__CreateInstance(CActor* self, ModelRef* model);
void CActor__ReleaseModel(CActor* self);
void CActor__ResetPlacement(CActor* self);
}

CActor::CActor(const TypeId& id) : CStageEntity(id, 0) { CActor__ctor_8023A9C0(this); }

CActor::~CActor()
{
    if (chains) BoneChainSet__Destroy(chains, 3);
    AnimMixer__Destroy(ts->mixer);
    for (int i = 0; i < TS_THREAD_COUNT; i++) {
        if (ts->threads[i]) AnimScript__DestroyThread((char*)(ts_Actor*)ts, i);
    }
    CActor__ReleaseModel(this);
    CActor__RemoveFromLists((char*)this);
    if (deathEvents && lbl_8040576C) CEventDispatcher__SendToAll(&gEvents, deathEvents | lbl_8040576C, 0, this);
    delete (CActorSoundEmitter*)sounds;
    MemFree(ts);
}

extern "C" {
// The part of the constructor after the base class.
void CActor__ctor_8023A9C0(CActor* self)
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
    self->category |= kLayer10000000;
    self->serial = gActorSerial++;
    self->chains = 0;
    self->secondaryModels = 0;
    self->collision = 0;
    self->forceUpdate = 0;
    self->active = 1;
    self->saveKey = IdGenerator__Allocate((char*)&gScriptSystem);
    self->unk_118 = 0;
    self->sounds = new CActorSoundEmitter(self, (int)Sfx__GetEnvGroupName());
}
}

int CActor::Actor_v07(ModelRef* model)
{
    if (!CActor__CreateInstance(this, model)) return 0;
    Skeleton* skeleton = ts->skeleton;
    if (skeleton) ts->mixer = (AnimMixer*)AnimMixer__Create(kMixerEntries, (int)skeleton);
    else ts->mixer = 0;
    chains = BoneChainSet__CreateFromModel(ts);
    Actor_v18();
    for (int i = 0; i < 4; i++) AnimPlayer__SetRate((char*)&ts->players[i], 1.0f);
    for (int i = 0; i < TS_THREAD_COUNT; i++) ts->threads[i] = 0;
    light.source = 0;
    light.floor = 0.0f;
    CActor__ResetLight(this);
    deathDelay = 0.0f;
    deathEvents = 0;
    unk_118 = (S32)(LightSet*)ts->lights;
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
        failed:     // one shared exit, as in the original
            return 0;
        }
        Instance__InitDummy(self->ts, &self->ts->actorInfo);
        self->ts->actorInfo.actor = self;
    }
    if (secondary > 0) {
        self->secondaryModels = (SecondaryModelSet*)SecondaryModelSet__Construct((char*)Heap_New(sizeof(SecondaryModelSet)), secondary,
            (int)(ts_Actor*)self->ts);
        rest = model->model;
        while (rest && rest->type == kObjectSecondaryModel) {
            if (!SecondaryModelSet__AddModel(self->secondaryModels, rest, self)) goto failed;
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
        RenderInstance__FreeInstanceData(self->ts);
    }
    if (self->secondaryModels) SecondaryModelSet__Destroy(self->secondaryModels, 3);
    self->secondaryModels = 0;
}

// Puts the model into the visibility set with this name.
void CActor__SetVisibilitySetByName(CActor* self, const char* name)
{
    ts_Actor* ts = self->ts;
    if (ts && !self->secondaryModels) SceneMgr__AttachInstance(ts, 0, (int)name);
    if (self->secondaryModels) SecondaryModelSet__SetVisibilitySetByName(self->secondaryModels, (int)name);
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
    else self->dying = self->Actor_v08();
}

// Places it at the origin, at rest.
void CActor__ResetPlacement(CActor* self)
{
    self->pos.Zero();
    self->rot.SetIdentity();
    self->vel.Zero();
    self->angVel.Zero();
    self->Actor_v17();
    self->Actor_v20();
}
}

// yaw is in radians.
void CActor::Actor_v09(F32 x, F32 z, F32 yaw)
{
    pos.Set(x, 0.0f, z);
    rot.SetRotY(yaw);
    vel.Zero();
    angVel.Zero();
    Actor_v17();
    Actor_v20();
}

extern "C" {
// Places it at rest. The angles are in degrees and turn it about z, then x (with the sign reversed), then y.
void CActor__PlaceEuler(CActor* self, const Vec3f* pos, const Vec3f* angles)
{
    self->pos = *pos;
    self->rot.SetRotZ(Rad(angles->z));
    self->rot.RotateX(Rad(-angles->x));
    self->rot.RotateY(Rad(angles->y));
    ZeroVec(self->vel);
    ZeroVec(self->angVel);
    self->Actor_v17();
    self->Actor_v20();
}

// Places it at rest.
void CActor__Place(CActor* self, const Vec3f* pos, const Mtx33* rot)
{
    self->pos = *pos;
    self->rot.Assign(*rot);
    ZeroVec(self->vel);
    ZeroVec(self->angVel);
    self->Actor_v17();
    self->Actor_v20();
}

// Loads the animations and up to two scripts for the first two animation threads. Each script starts at its entry, 0xFFFF for
// none. A null or empty name loads nothing.
void CActor__LoadMotion(CActor* self, const char* animations, const char* script, int entry, const char* script2, int entry2)
{
    LoadContext__LoadActorMotion(&gDataPath, (int)(ts_Actor*)self->ts, (int)animations, (int)script, entry, (int)script2, entry2);
}

// The same from another directory, if one is given. Returns 0 if nothing was loaded.
int CActor__LoadMotionFrom(CActor* self, const char* path, const char* animations, const char* script, int entry, const char* script2, int entry2)
{
    if (path) LoadContext__PushPath(&gDataPath, path);
    int loaded = LoadContext__LoadActorMotion(&gDataPath, (int)(ts_Actor*)self->ts, (int)animations, (int)script, entry,
        (int)script2, entry2);
    if (path) LoadContext__PopPath(&gDataPath);
    return loaded;
}

// Starts an animation, by its number in the table, on one of the four players. flags: kAnim bits. Without allGroups it moves
// only the bone groups that it has tracks for.
void CActor__StartAnimationById(CActor* self, int id, int flags, int allGroups, int priority, int player)
{
    ts_Actor* ts = self->ts;
    void* animation = (void*)AnimationTable__GetById(ts->animations, id);
    Instance__StartAnimation(self, ts, animation, flags, allGroups, priority, player);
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
