// CActor and its model instance: animations, bones, the light on it, the frame update, saving, model slots, its collision shape.
#define OWNS_8023B8C8
#include "game/functions.h"
#include "game/actor.h"
#include "game/animation.h"
#include "game/chain.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/lodbounds.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/script.h"

// ActorLight::source
enum {
    kLightNone = 0,
    kLightFloor = 1,
    kLightScript = 2,           // colour given by the script
    kLightFloorOnce = 3,        // the floor colour is read once, then the source becomes kLightFloorDone
    kLightFloorDone = 4
};

// What Actor_v23 saves. The state of the scripts follows at kActorRecordSize.
struct ActorRecord {
    Vec3f pos;
    Vec3f vel;                  // 0x0C
    Vec3f angVel;               // 0x18
    Mtx33 rot;                  // 0x24
    F32 deathDelay;             // 0x48
    U32 deathEvents;            // 0x4C
    S32 instanceHead;           // 0x50, type, state and flags of the instance
    AnimPlayer players[4];      // 0x54, without the animations
    S32 playing[4];             // 0xA4, not zero if the player had an animation
    S32 startedAnim[4];         // 0xB4
    S32 startedFrame[4];        // 0xC4
    S32 startedFlags[4];        // 0xD4
    S32 scriptSize;             // 0xE4
    U32 ignoreActor;            // 0xE8, saveKey of the actor
    S32 holdCount;              // 0xEC
    U32 deleteWhenUnlisted : 1; // 0xF0
    U32 dying : 1;
    U32 active : 1;
};
SIZE_CHECK(ActorRecord, 0xF4);
enum { kActorRecordSize = 0x100 };

extern "C" {
extern S32 lbl_803D6A94[];              // number of the frame that is drawn, compare InstanceInfo::drawnFrame
extern S32 lbl_80405770;                // debug switch: draw the axes and the box of every actor
extern Mtx44 lbl_803D5F38;              // identity

void DrawLine(const Vec3f& from, const Vec3f& to, int color) asm("fn_801BDA74");
void DrawBox(const Vec3f& lo, const Vec3f& hi, const Mtx44& mtx, int color) asm("fn_801BDE90");
void SetChainUpdateMode(BoneChainSet* chains, int mode) asm("BoneChainSet__SetUpdateMode");
void GetSecondaryModelBounds(SecondaryModelSet* models, Vec3f* lo, Vec3f* hi, int grow) asm("fn_8028060C");
void AdvanceScript(ts_Actor* ts, int thread, U16 ticks) asm("ts_Advance");
ModelRef* LoadModel(LoadContext* files, const char* name, int, int) asm("fn_801CB364");
void RegisterModel(ModelRef* model, const char* name) asm("fn_801C035C");

Bone* fn_8023B9D0(CActor* self, int bone);
Vec3f fn_8023BA5C(CActor* self, int bone);
Vec3f fn_8023BAB8(CActor* self, int bone);
Vec3f fn_8023BB14(CActor* self, const Vec3f& point);
void fn_8023C810(CActor* self);
void fn_8023C9E8(CActor* self);
void fn_8023C9FC(CActor* self);
void fn_8023CE74(CActor* self, float dt);
int fn_8023D0B8(CActor* self);
void CActor__SelectModelSlot(CActor* self, ts_Actor* ts, int slot);

// Starts a script label on a thread, again if it runs already when restart is set. With runNow its first tick runs at once.
int CActor_StartAnimation(CActor* self, int label, int restart, int runNow, int thread)
{
    ts_StartScript(self->ts, thread, label, restart);
    if (self->active && runNow) {
        ts_Actor* ts = self->ts;
        ts_Thread* t = ts->threads[thread];
        if (t && t->pc) ts_Advance(ts, thread, 1);
    }
    return 1;
}

// Gives the number of the bone with this name, 0xFF if there is none. Returns whether it exists.
int CActor_GetBoneMatrix(CActor* self, const char* name, U8* bone) { return fn_802AF19C(self->ts->skeleton, bone, name) != 0; }

// The number of the bone with this name, 0xFF if there is none.
U8 CActor_GetBoneMatrixAlt(CActor* self, const char* name)
{
    U8 bone;
    fn_802AF19C(self->ts->skeleton, &bone, name);
    return bone;
}

Bone* fn_8023B9D0(CActor* self, int bone) { return (Bone*)Skeleton__GetBoneById(self->ts->skeleton, bone); }

// The bone with this name, or 0.
Bone* fn_8023B9F8(CActor* self, const char* name)
{
    U8 id = 0;
    Bone* bone;
    if (fn_802AF19C(self->ts->skeleton, &id, name)) bone = (Bone*)Skeleton__GetBoneById(self->ts->skeleton, id);
    else bone = 0;
    return bone;
}

// The end of a bone in model space.
Vec3f fn_8023BA5C(CActor* self, int bone)
{
    Vec3f end;
    Skeleton__GetBoneModelOffsetPosition(self->ts->skeleton, bone, &end);
    return end;
}

// The start of a bone in model space.
Vec3f fn_8023BAB8(CActor* self, int bone)
{
    Vec3f start;
    Skeleton__GetBoneModelPosition(self->ts->skeleton, bone, &start);
    return start;
}

// A point of the model in the world.
Vec3f fn_8023BB14(CActor* self, const Vec3f& point) { return self->ts->mtx.Transform(point); }

// Rotation of the movement of a bone, from the rest pose to the current one, in model space.
void fn_8023BB9C(CActor* self, int bone, Mtx33* out)
{
    PORT_TEMP0(Mtx44, mtx);
    Skeleton__GetBoneWorldMatrix(self->ts->skeleton, bone, &mtx);
    out->Set(mtx);
}

// The same for the parent of the bone.
void fn_8023BC20(CActor* self, int bone, Mtx33* out)
{
    PORT_TEMP0(Mtx44, mtx);
    Skeleton__GetBoneWorldRotation(self->ts->skeleton, bone, &mtx);
    out->Set(mtx);
}

// The matrix of a bone in model space.
int fn_8023BCA4(CActor* self, int bone, Mtx44* out) { return fn_802AF3BC(self->ts->skeleton, bone, out); }

// The rotation of a bone in model space.
void fn_8023BCCC(CActor* self, int bone, Mtx33* out)
{
    PORT_TEMP0(Mtx44, mtx);
    fn_802AF3BC(self->ts->skeleton, bone, &mtx);
    out->Set(mtx);
}

// Shows or hides a bone; 0xFF is no bone.
void fn_8023BD50(CActor* self, int bone, int show)
{
    if (bone != 0xFF) Bone__SetHidden(fn_8023B9D0(self, bone), show);
}

int fn_8023BD8C(CActor* self, int bone)
{
    if (bone == 0xFF) return 0;
    return Bone__IsRenderable(fn_8023B9D0(self, bone));
}

// Sets the place in an animation that is controlled by the game, 0 to 1.
void fn_8023BDC4(CActor* self, int player, float fraction) { Animation__SetFrameFraction(&self->ts->players[player], fraction); }

// The same for player 1.
void fn_8023BDF4(CActor* self, float fraction) { Animation__SetFrameFraction(&self->ts->players[1], fraction); }

// The end of a bone in the world, moved by an offset in model space.
Vec3f fn_8023BE1C(CActor* self, int bone, const Vec3f& offset) { return fn_8023BB14(self, fn_8023BA5C(self, bone) + offset); }

// The end of a bone in the world.
Vec3f CActor_GetBonePos(CActor* self, int bone)
{
    Vec3f end = fn_8023BA5C(self, bone);
    return fn_8023BB14(self, end);
}

// The start of a bone in the world, moved by an offset in model space.
Vec3f fn_8023BEE0(CActor* self, int bone, const Vec3f& offset) { return fn_8023BB14(self, fn_8023BAB8(self, bone) + offset); }

// The start of a bone in the world.
Vec3f fn_8023BF5C(CActor* self, int bone)
{
    Vec3f start = fn_8023BAB8(self, bone);
    return fn_8023BB14(self, start);
}
}

// Places the model, counts deathDelay down, and draws the debug display.
void CActor::Actor_v16()
{
    Actor_v20();
    if (deathDelay > 0.0f) {
        deathDelay -= gTime.dt;
        if (deathDelay <= 0.0f) {
            deathDelay = 0.0f;
            CActor_MarkForDeath(this, 0.0f);
        }
    }
    if (lbl_80405770) {
        Vec3f x(1.0f, 0.0f, 0.0f);
        Vec3f y(0.0f, 1.0f, 0.0f);
        Vec3f z(0.0f, 0.0f, 1.0f);
        DrawLine(pos, x * Rot() + pos, 0);
        DrawLine(pos, y * Rot() + pos, 1);
        DrawLine(pos, z * Rot() + pos, 2);
        DrawBox(ts->box.lo, ts->box.hi, lbl_803D5F38, 6);
    }
}

void CActor::Actor_v20()
{
    ts->mtx.Set(rot);
    ts->mtx.SetPos(pos);
    Actor_v21();
}

// Changes its argument; MinN gives other code here.
static inline float AtMostOne(float v)
{
    if (v > 1.0f) v = 1.0f;
    return v;
}

extern "C" {
// Resets the light to full white.
void fn_8023C32C(CActor* self)
{
    self->light.intensity = 1.0f;
    self->light.targetIntensity = 1.0f;
    self->light.intensityReached = 1;
    self->light.current.x = 1.0f;
    self->light.current.y = 1.0f;
    self->light.current.z = 1.0f;
    self->light.color.x = 1.0f;
    self->light.color.y = 1.0f;
    self->light.intensityRate = 0.05f;
    self->light.targetReached = 1;
    self->light.rate = 0.02f;
    self->light.floorColor = -1;
    self->light.color.z = 1.0f;
}

// Changes where the light colour comes from. The colour is kept, converted to the form that the new source uses.
void fn_8023C384(CActor* self, int source)
{
    switch (source) {
    case kLightNone:
        break;
    case kLightFloorDone:
        break;
    case kLightFloor:
    case kLightFloorOnce:
        switch (self->light.source) {
        case kLightNone:
            fn_8023C32C(self);
            break;
        case kLightScript:
            self->light.color.x = AtMostOne(self->light.color.x);
            self->light.color.y = AtMostOne(self->light.color.y);
            self->light.color.z = AtMostOne(self->light.color.z);
            self->light.floorColor = ((int)(self->light.color.x * 31.0f) & 31) | (((int)(self->light.color.y * 63.0f) & 63) << 5) |
                                     (((int)(self->light.color.z * 31.0f) & 31) << 11);
            break;
        }
        break;
    case kLightScript:
        switch (self->light.source) {
        case kLightNone:
            fn_8023C32C(self);
            break;
        case kLightFloor:
        case kLightFloorOnce:
        case kLightFloorDone:
            self->light.color.x = (float)((U16)self->light.floorColor & 31) * (1.0f / 31.0f);
            self->light.color.y = (float)(((U16)self->light.floorColor >> 5) & 63) * (1.0f / 63.0f);
            self->light.color.z = (float)((U16)self->light.floorColor >> 11) * (1.0f / 31.0f);
            break;
        }
        break;
    }
    self->light.source = source;
}

// Sets the light from the colour of the ground, made brighter by a quarter. The colour has 5, 6 and 5 bits, red in the low ones.
void fn_8023C578(CActor* self, U16 packed)
{
    if (packed != (U16)self->light.floorColor) {
        Vec3f color;
        color.x = (float)(packed & 31) * (1.0f / 31.0f);
        color.y = (float)((packed >> 5) & 63) * (1.0f / 63.0f);
        color.z = (float)(packed >> 11) * (1.0f / 31.0f);
        self->light.floorColor = packed;
        if (color.x < 0.0f) color.x = 0.0f;
        else if (color.x > 0.8f) color.x = 1.0f;
        else color.x *= 1.25f;
        if (color.y < 0.0f) color.y = 0.0f;
        else if (color.y > 0.8f) color.y = 1.0f;
        else color.y *= 1.25f;
        if (color.z < 0.0f) color.z = 0.0f;
        else if (color.z > 0.8f) color.z = 1.0f;
        else color.z *= 1.25f;
        self->light.color = color;
        fn_8023C810(self);
    }
}

// Sets the light to a colour given by a script. The floor colour becomes 0x1F, full red, whatever the colour is.
void fn_8023C734(CActor* self, const Vec3f* color)
{
    if (color->x != self->light.color.x || color->y != self->light.color.y || color->z != self->light.color.z) {
        self->light.color = *color;
        self->light.floorColor = 0x1F;
        fn_8023C810(self);
    }
}

// The ambient light on the actor.
Vec3f fn_8023C7B0(CActor* self)
{
    const Vec3f& base = *(const Vec3f*)self->light.baseAmbient;
    Vec3f r;
    r.x = base.x * self->light.current.x;
    r.y = base.y * self->light.current.y;
    r.z = base.z * self->light.current.z;
    return r;
}

// Starts the change to light.color. A colour that is darker than light.floor is scaled up to that brightness.
void fn_8023C810(CActor* self)
{
    self->light.target = self->light.color;
    float brightness = self->light.color.x * 0.299f + self->light.color.y * 0.587f + self->light.color.z * 0.114f;
    float floor = self->light.floor;
    if (brightness < floor) {
        float scale;
        if (Abs(brightness) < 1e-7f) scale = 0.0f;
        else scale = floor / brightness;
        self->light.target.x = self->light.target.x * scale;
        self->light.target.y = self->light.target.y * scale;
        self->light.target.z = self->light.target.z * scale;
        brightness = self->light.floor;
    }
    self->light.targetIntensity = brightness;
    self->light.targetReached = 0;
    self->light.intensityReached = 0;
}

// Moves the colour and the brightness in use one step towards their targets. Called each time the actor is drawn.
void fn_8023C8D4(CActor* self)
{
    if (self->light.targetReached == 0) {
        float dx = self->light.target.x - self->light.current.x;
        float dy = self->light.target.y - self->light.current.y;
        float dz = self->light.target.z - self->light.current.z;
        // Written out, because Abs and Max give other code here.
        float largestXY;
        if (__builtin_fabsf(dx) > __builtin_fabsf(dy)) largestXY = __builtin_fabsf(dx);
        else largestXY = __builtin_fabsf(dy);
        float largest;
        if (largestXY > __builtin_fabsf(dz)) largest = largestXY;
        else largest = __builtin_fabsf(dz);
        float rate = self->light.rate;
        if (largest <= rate) {
            fn_8023C9FC(self);
        } else {
            float scale = rate / largest;
            self->light.current.x = dx * scale + self->light.current.x;
            self->light.current.y = dy * scale + self->light.current.y;
            self->light.current.z = dz * scale + self->light.current.z;
        }
    }
    if (self->light.intensityReached == 0) {
        float d = self->light.targetIntensity - self->light.intensity;
        float rate = self->light.intensityRate;
        if (d < -rate) {
            self->light.intensity = self->light.intensity - rate;
        } else if (d > rate) {
            self->light.intensity = self->light.intensity + rate;
        } else {
            fn_8023C9E8(self);
        }
    }
}

void fn_8023C9E8(CActor* self)
{
    self->light.intensityReached = 1;
    self->light.intensity = self->light.targetIntensity;
}

void fn_8023C9FC(CActor* self)
{
    self->light.current = self->light.target;
    self->light.targetReached = 1;
}
}

// Seconds.
static inline float RealFrameTime() { return (float)gTime.delta * 0.001f; }
static inline int IsSet(int v)
{
    int r = 1;
    if (v == 0) r = 0;
    return r;
}
static inline void Animate(AnimMixer* mixer, int ticks, int force, int seen) { fn_802B0D6C(mixer, ticks, IsSet(force) | IsSet(seen)); }

void CActor::Actor_v12() { CActor::Actor_v13(0, 0); }

// Runs the animation scripts and the animation for one frame, in 1/300 s, and updates the bounds. With fixedStep the frame has its
// real length, whatever the speed of the game.
// The first return leaves the profiler section open.
void CActor::Actor_v13(int force, int fixedStep)
{
    short ticks;
    if (fixedStep) ticks = (int)(RealFrameTime() * 300.0f + 0.5f);
    else ticks = (int)(gTime.dt * 300.0f + 0.5f);
    Profiler_Start(0x1C);       // CHAIN_PREP
    if (forceUpdate) {
        forceUpdate = 0;
        force = 1;
    }
    if (!active && !force) return;
    if (chains) BoneChainSet__SetTimeScale(chains, (float)ticks * (1.0f / 300.0f));
    if (chains || secondaryModels) {
        if (WindMgr__CollectActive(0, 0x10)) fn_80289F10(0, 0);
    }
    Profiler_Stop(0x1C);
    Profiler_Start(0x1D);       // ANIM_PROCESS
    for (int i = 0; i <= TS_THREAD_ANIM3; i++) {
        if (ts->threads[i] && ts->threads[i]->pc) AdvanceScript(ts, i, ticks);
    }
    if (ticks || force) {
        if (ts->mixer) Animate(ts->mixer, ticks, force, ts->info->drawnFrame == lbl_803D6A94[0]);
    }
    fn_8023CE74(this, (float)ticks * (1.0f / 300.0f));
    ts->UpdateBounds();
    Profiler_Stop(0x1D);
}

extern "C" {
// Moves the secondary models and takes over the bounds of the first one.
void fn_8023CE74(CActor* self, float dt)
{
    if (self->secondaryModels) {
        SecondaryModelSet__Update(self->secondaryModels, dt);
        *(Sphere*)&self->ts->center = *(Sphere*)&self->secondaryModels->instances->center;
        self->ts->box = self->secondaryModels->instances->box;
    }
}
}

void CActor::Actor_v18()
{
    if (chains) BoneChainSet__SetupAll((char*)chains);
}

extern "C" {
// The box around the bone chains and the secondary models. Returns 0 if the actor is not active, or if it was not drawn in this
// frame and its secondary models were not simulated.
int fn_8023CF50(CActor* self, Vec3f* lo, Vec3f* hi)
{
    if (!self->active) return 0;
    if (!(self->chains && self->ts->info->drawnFrame == lbl_803D6A94[0]) && !(self->secondaryModels && self->secondaryModels->simulated))
        return 0;
    if (self->chains) fn_80239E6C(self->chains, lo, hi, 0);
    if (self->secondaryModels) GetSecondaryModelBounds(self->secondaryModels, lo, hi, self->chains != 0);
    return 1;
}

void fn_8023D020(CActor* self, int mode)
{
    if (self->chains) SetChainUpdateMode(self->chains, mode);
    if (self->secondaryModels) SecondaryModelSet__SetUpdateMode(self->secondaryModels, mode);
}

// Resets the bone chains and the secondary models. Returns nothing.
int fn_8023D070(CActor* self)
{
    if (self->chains) BoneChainSet__ResetAll(self->chains);
    if (self->secondaryModels) fn_80280490((char*)self->secondaryModels);
}

int fn_8023D0B8(CActor* self) { return kActorRecordSize; }
}

int CActor::Actor_v22()
{
    int size = 0;
    ts_Actor* instance = ts;
    for (int i = 0; i < TS_THREAD_COUNT; i++) size += fn_802A5C14(instance, i);
    return fn_8023D0B8(this) + size;
}

// The script can handle the restoring itself: only if its label before it returns -2, scripts and animations are restored.
int CActor::Actor_v23(void* data, int save)
{
    ActorRecord* record = (ActorRecord*)data;
    ts_Actor* instance = ts;
    if (save) {
        record->pos = pos;
        record->vel = vel;
        record->angVel = angVel;
        record->rot.Assign(rot);
        record->deathDelay = deathDelay;
        record->deathEvents = deathEvents;
        record->holdCount = holdCount;
        record->deleteWhenUnlisted = deleteWhenUnlisted;
        record->dying = dying;
        record->active = active;
        record->instanceHead = OFF(S32, ts, 0);
        record->scriptSize = 0;
        record->ignoreActor = 0;
        CActor* ignored = ignoreActor;
        if (ignored && IsType(ignored, kClass_Actor)) record->ignoreActor = ignored->saveKey;
        for (int i = 0; i < 4; i++) {
            record->startedAnim[i] = instance->startedAnim[i];
            record->startedFrame[i] = instance->startedFrame[i];
            record->startedFlags[i] = instance->startedFlags[i];
            record->players[i].flags = instance->players[i].flags;
            record->players[i].rate = instance->players[i].rate;
            record->players[i].blend = instance->players[i].blend;
            record->players[i].blendLeft = instance->players[i].blendLeft;
            record->players[i].frame = instance->players[i].frame;
            record->playing[i] = (S32)instance->players[i].current;
        }
        record->scriptSize = fn_802A5FA4(ts, (char*)record + fn_8023D0B8(this));
    } else {
        pos = record->pos;
        vel = record->vel;
        angVel = record->angVel;
        rot.Assign(record->rot);
        deathDelay = record->deathDelay;
        deathEvents = record->deathEvents;
        holdCount = record->holdCount;
        deleteWhenUnlisted = record->deleteWhenUnlisted;
        dying = record->dying;
        active = record->active;
        OFF(S32, ts, 0) = record->instanceHead;
        ignoreActor = 0;
        if (record->ignoreActor) ignoreActor = (CActor*)fn_802A5D44(record->ignoreActor);
        Actor_v20();
        int answer = -2;
        int entry = AnimScript__GetPreRestoreEntryPoint(ts, TS_THREAD_AI);
        if (entry != -1) answer = AnimScript__CallActorLabelWithResult(ts, entry, restoreArg, 0);
        if (answer == -2) {
            AnimScript__RestoreState(ts, (char*)record + fn_8023D0B8(this), record->scriptSize);
            for (int i = 0; i < 4; i++) {
                instance->startedAnim[i] = record->startedAnim[i];
                instance->startedFrame[i] = record->startedFrame[i];
                instance->startedFlags[i] = record->startedFlags[i];
                if (record->playing[i])
                    fn_802A6700(instance, instance->startedAnim[i], instance->startedFrame[i], instance->startedFlags[i], -1);
                instance->players[i].flags = record->players[i].flags;
                instance->players[i].rate = record->players[i].rate;
                instance->players[i].blend = record->players[i].blend;
                instance->players[i].blendLeft = record->players[i].blendLeft;
                instance->players[i].frame = record->players[i].frame;
            }
        }
        entry = AnimScript__GetPostRestoreEntryPoint(ts, TS_THREAD_AI);
        if (entry != -1) AnimScript__CallActorLabelWithResult(ts, entry, restoreArg, 1);
    }
    return CActor::Actor_v22();
}

extern "C" {
// Makes the instance draw one of its three models.
void CActor__SelectModelSlot(CActor* self, ts_Actor* ts, int slot)
{
    if (ts->modelSlots[slot].lods) {
        ts->lods = ts->modelSlots[slot].lods;
        ts->flags |= kInstanceLods;
    } else {
        ts->model = ts->modelSlots[slot].model;
        ts->flags &= ~kInstanceLods;
    }
}

// Puts the model with this name into a slot and loads it if necessary.
void fn_8023D5E4(CActor* self, ts_Actor* ts, int slot, char* name)
{
    ModelRef* model = (ModelRef*)Model__FindLoaded(name);
    if (!model) {
        model = LoadModel(&gDataPath, name, 0, 0);
        if (!model) return;
        RegisterModel(model, name);
    }
    if (model->model && model->model == ts->modelSlots[slot].model) return;
    if (model->lods && model->lods == ts->modelSlots[slot].lods) return;
    ts->modelSlots[slot] = *model;
    ts->modelSlotState[slot] = 0;
}

// Empties the three slots. The instance is left without a model.
int fn_8023D6B0(CActor* self, ts_Actor* ts)
{
    for (int i = 0; i < 3; i++) {
        if (ts->modelSlots[i].model || ts->modelSlots[i].lods) {
            CActor__SelectModelSlot(self, ts, i);
            RenderInstance__ReleaseRuntimeData(ts);
        }
        ts->modelSlots[i].model = 0;
        ts->modelSlots[i].lods = 0;
        ts->modelSlotState[i] = 0;
    }
    CActor__SelectModelSlot(self, ts, 0);
}

// CActor::StageEntity_v01, not a member because its definition would emit the vtable: the volumes of the actor if it uses them,
// else its box; 0 for the actor that it does not collide with.
CollisionInterface* fn_8023D758(CActor* self, CStageEntity* other)
{
    ActorInterface* shapes = (ActorInterface*)(CollisionInterface*)self->collision;
    if (shapes) {
        ActorInterface* partner = shapes->ActorInterface_v18();
        if (partner) {
            if (other == partner->ActorInterface_v05()) return 0;
        }
    } else return 0;
    ActorInterface* box = (ActorInterface*)(CollisionInterface*)self->collision;
    CollisionInterface* volumes = box->ActorInterface_v16();
    CollisionInterface* result = box;
    if (volumes) result = volumes;
    return result;
}
}

void CActor::StageEntity_v03(Contact* contact)
{
    ActorInterface* shapes = (ActorInterface*)(CollisionInterface*)collision;
    if (shapes) {
        if (shapes->ActorInterface_v16()) CollisionVolumeSet__DebugDraw(shapes->ActorInterface_v16(), 1);
        else if (shapes->ActorInterface_v14()) fn_80229490(shapes->ActorInterface_v14(), 0);
    }
}

const char* CActor::GetTypeName() { return "Actor"; }

extern "C" {
// Switches the point lights on the actor on or off; on also switches on every other light.
void fn_8023D8C4(CActor* self, int on)
{
    if (on) {
        self->ts->lightMask |= 0xF;
        self->ts->lightScale = 1.0f;
    } else {
        self->ts->lightMask &= ~8;
    }
}
}

void CActor::Actor_v11(int hide)
{
    if (hide) {
        ts->flags |= kInstanceHidden;
    } else {
        ts->flags &= ~kInstanceHidden;
        forceUpdate = 1;
    }
}
