// Script natives of colliding actors: boxes on bones, attachers, how they are pushed; then hiding and placing an actor.
#include "game/functions.h"
#include "game/actor.h"
#include "game/files.h"
#include "game/model.h"
#include "game/script.h"
#include "game/simple.h"

extern "C" {

// A child OBB is a box that follows a bone; together they replace the single box around the actor. The list is made with
// its capacity, then filled, then finished and enabled.
void Protagonist__StartOBBChildList(ts_Actor* ts, int thread)
{
    int capacity = ts_PopInt(ts, thread);
    CProtagonist__CreateVolumes((CProtagonist*)ts->actorInfo.actor, capacity);
}

void Protagonist__AddChildOBB(ts_Actor* ts, int thread)
{
    int owned;
    char* bone = ts_PopString(ts, thread, &owned);
    CProtagonist__AddBoneVolumeByName((CProtagonist*)ts->actorInfo.actor, bone);
    if (owned && bone) delete[] bone;
}

void Protagonist__FinishOBBChildList(ts_Actor* ts) { CProtagonist__EndVolumes((CProtagonist*)ts->actorInfo.actor); }

void Protagonist__EnableOBBChildList(ts_Actor* ts, int thread)
{
    int enable = ts_PopInt(ts, thread) != 0;
    ((CProtagonist*)ts->actorInfo.actor)->SetUseVolumes(enable);
}

void Protagonist__ScaleChildOBB(ts_Actor* ts, int thread)
{
    int owned;
    Vec3f scale;
    SetZ(scale, ts_PopFloat(ts, thread));
    SetY(scale, ts_PopFloat(ts, thread));
    scale.x = ts_PopFloat(ts, thread);
    char* bone = ts_PopString(ts, thread, &owned);
    CProtagonist__ScaleBoneVolume((CProtagonist*)ts->actorInfo.actor, bone, scale);
    if (owned && bone) delete[] bone;
}

void Protagonist__MoveChildOBB(ts_Actor* ts, int thread)
{
    int owned;
    Vec3f offset;
    SetZ(offset, ts_PopFloat(ts, thread));
    SetY(offset, ts_PopFloat(ts, thread));
    offset.x = ts_PopFloat(ts, thread);
    char* bone = ts_PopString(ts, thread, &owned);
    CProtagonist__MoveBoneVolume((CProtagonist*)ts->actorInfo.actor, bone, offset);
    if (owned && bone) delete[] bone;
}

// Keeps a particle emitter on a bone, `along` from its start (0) to its end (1). Pushes the id of the attacher, 0 if it failed.
void Protagonist__CreateAttacher(ts_Actor* ts, int thread)
{
    int emitterOwned;
    int boneOwned;
    Bone* bone;
    float along = ts_PopFloat(ts, thread);
    char* emitter = ts_PopString(ts, thread, &emitterOwned);
    char* boneName = ts_PopString(ts, thread, &boneOwned);
    CActor* actor = ts->actorInfo.actor;
    Skeleton__FindBoneByName(actor->ts->skeleton, &bone, boneName);
    int id = Attacher__AttachEmitterToBone(emitter, actor, bone, 0.0f, along);
    ts_PushInt(ts, thread, id);
    if (emitterOwned && emitter) delete[] emitter;
    if (boneOwned && boneName) delete[] boneName;
}

// The linker dropped the function here, only its constants are left. The body is a guess: stops a fall.
void Protagonist__Dropped1(ts_Actor* ts) { ts->actorInfo.actor->vel.y = 0.0f; }

// The same with a model. Whether both strings are freed depends on the second one alone.
void Protagonist__CreateModelAttacher(ts_Actor* ts, int thread)
{
    int owned;
    Bone* bone;
    float along = ts_PopFloat(ts, thread);
    char* boneName = ts_PopString(ts, thread, &owned);
    Vec3f angles;
    char* modelName = ts_PopString(ts, thread, &owned);
    CActor* actor = ts->actorInfo.actor;
    ZeroVec(angles);
    Skeleton__FindBoneByName(actor->ts->skeleton, &bone, boneName);
    ModelRef* model = (ModelRef*)LoadModelDBL(&gDataPath, modelName, 0, 0);
    int id = Attacher__AttachModelToBone(model->model, actor, bone, along, &angles, 0.0f);
    ts_PushInt(ts, thread, id);
    if (owned) {
        if (modelName) delete[] modelName;
        if (boneName) delete[] boneName;
    }
}

void Protagonist__DestroyAttacher(ts_Actor* ts, int thread)
{
    int id = ts_PopInt(ts, thread);
    if (id) Attacher__FreeById(id);
}

// Switches all attachers of an actor on or off.
void Protagonist__EnableAttachers(ts_Actor* ts, int thread)
{
    CActor* actor = ts_PopActor(ts, thread, 1);
    int enable = ts_PopInt(ts, thread) != 0;
    Attacher__SetEnabledForOwner(actor, enable);
}

void Protagonist__SetInteractionHintImpotent(ts_Actor* ts)
{
    CProtagonist* actor = (CProtagonist*)ts->actorInfo.actor;
    actor->pushHint = (actor->pushHint & ~kHintJuggernaut) | kHintImpotent;
}

void Protagonist__SetInteractionHintJuggernaut(ts_Actor* ts)
{
    CProtagonist* actor = (CProtagonist*)ts->actorInfo.actor;
    actor->pushHint = (actor->pushHint & ~kHintImpotent) | kHintJuggernaut;
}

void Protagonist__SetInteractionHintNormal(ts_Actor* ts)
{
    CProtagonist* actor = (CProtagonist*)ts->actorInfo.actor;
    int hint = ~kHintImpotent & actor->pushHint;
    hint &= ~kHintJuggernaut;
    actor->pushHint = hint;
}

void Protagonist__GetOBBCenterXYZ(ts_Actor* ts, int thread)
{
    ObbShape* box = ((CProtagonist*)ts_PopActor(ts, thread, 0))->Shape();
    ts_PushFloat(ts, thread, box->pos->x);
    ts_PushFloat(ts, thread, box->pos->y);
    ts_PushFloat(ts, thread, box->pos->z);
}

// Hides or shows the actor with its shadow. While it is hidden it moves without collision.
void Simple__Hide(ts_Actor* ts, int thread)
{
    int hide = 1;
    if (ts_PopInt(ts, thread) == 0) hide = 0;
    CSimple* actor = (CSimple*)ts->actorInfo.actor;
    actor->Hide(hide);
    CSimple__HideShadow(actor, hide);
    if (hide) CProtagonist__DisableCollision(actor);
    else CProtagonist__EnableCollision(actor);
}

void Simple__SetPos(ts_Actor* ts, int thread)
{
    CActor* actor = ts->actorInfo.actor;
    SetZ(actor->pos, ts_PopFloat(ts, thread));
    SetY(actor->pos, ts_PopFloat(ts, thread));
    actor->pos.x = ts_PopFloat(ts, thread);
    actor->UpdateInstanceMatrix();
    actor->OnMoved();
}

void Simple__SetVelocity(ts_Actor* ts, int thread)
{
    CActor* actor = ts->actorInfo.actor;
    SetZ(actor->vel, ts_PopFloat(ts, thread));
    SetY(actor->vel, ts_PopFloat(ts, thread));
    actor->vel.x = ts_PopFloat(ts, thread);
}

// Places another actor. Unlike Simple__SetPos it takes x from the top of the stack.
void Actor__SetPos(ts_Actor* ts, int thread)
{
    CActor* actor = ts_PopActor(ts, thread, 0);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    actor->pos.x = x;
    SetY(actor->pos, y);
    SetZ(actor->pos, z);
    actor->UpdateInstanceMatrix();
    actor->OnMoved();
}
}
