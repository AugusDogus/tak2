// Script natives of all actors: distances, replacement models, attaching to a bone, moving textures.
#include "game/functions.h"
#include "game/actor.h"
#include "game/files.h"
#include "game/model.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/texture.h"
#include "game/inline/texture_anim.h"

// The texture movement of the actor's model, made at the first use.
static inline TextureAnim* GetTextureAnim(CActor* actor)
{
    if (!actor->ts->textureAnim) {
        Model* model = Instance__GetModel(actor->ts);
        Instance* instance = actor->ts;
        instance->textureAnim = (TextureAnim*)TextureAnim__CreateForSet(model->textures);
    }
    return actor->ts->textureAnim;
}
extern "C" {
// Pushes the position of the nearest of the points <name>1, <name>2 and so on, or -1, -1, -1 if there is none.
void Actor__GetNearestNamedPoint(ts_Actor* ts, int thread)
{
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    float nearestDistSq = 2e32f;
    Vec3f nearest(-1.0f, -1.0f, -1.0f);
    const Vec3f& pos = ts->actorInfo.actor->pos;
    int i = 0;
    char pointName[0x100];
    NamedPoint* point;
    for (; sprintf(pointName, "%s%d", name, i + 1), (point = NamedPoint__FindByName(&gDataPath, pointName, 0)) != 0; i++) {
        float distSq = LenSq(point->pos - pos);
        if (distSq < nearestDistSq) {
            nearestDistSq = distSq;
            nearest = point->pos;
        }
    }
    ts_PushFloat(ts, thread, nearest.x);
    ts_PushFloat(ts, thread, Y(nearest));
    ts_PushFloat(ts, thread, Z(nearest));
    if (owned && name) delete[] name;
}

void Actor__GetDistanceToOtherActor(ts_Actor* ts, int thread)
{
    CActor* other = ts_PopActor(ts, thread, 0);
    Vec3f d = ts->actorInfo.actor->pos - other->pos;
    ts_PushFloat(ts, thread, d.Length());
}

void Actor__GetXZDistanceToOtherActor(ts_Actor* ts, int thread)
{
    CActor* other = ts_PopActor(ts, thread, 0);
    Vec3f d = ts->actorInfo.actor->pos - other->pos;
    ts_PushFloat(ts, thread, LenXZ(d));
}

// Says whether the state of this script thread is saved and restored.
void Actor__RestoreScriptOnLoadGame(ts_Actor* ts, int thread) { AnimScript__SetThreadSaved(ts, thread, ts_PopInt(ts, thread)); }

// Puts a model into one of the three model slots, see Actor__SwitchModelGeometry.
void Actor__LoadModelGeometry(ts_Actor* ts, int thread)
{
    int owned;
    CActor* actor = ts->actorInfo.actor;
    int slot = ts_PopInt(ts, thread);
    char* model = ts_PopString(ts, thread, &owned);
    CActor__LoadModelSlot(actor, actor->ts, slot, model);
    if (owned && model) delete[] model;
}

void Actor__SwitchModelGeometry(ts_Actor* ts, int thread)
{
    CActor* actor = ts->actorInfo.actor;
    int slot = ts_PopInt(ts, thread);
    CActor__SelectModelSlot(actor, actor->ts, slot);
}

// The linker dropped the function here, only its constants are left. The body is a guess: the distance to an actor, or a very large one without one.
void Actor__Dropped3(ts_Actor* ts, int thread)
{
    CActor* other = ts_PopActor(ts, thread, 1);
    float distance = 3.39e38f;
    if (other) distance = LenSq(ts->actorInfo.actor->pos - other->pos);
    ts_PushFloat(ts, thread, distance);
}

// Attaches another actor to the end of a bone of this one, at an offset. An unknown name gives bone 0xFF, none.
void Actor__DirectionalAttachActor(ts_Actor* ts, int thread)
{
    int owned;
    U8 bone;
    CActor* carrier = ts->actorInfo.actor;
    CSimple* other = (CSimple*)ts_PopActor(ts, thread, 0);
    char* boneName = ts_PopString(ts, thread, &owned);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    Vec3f delta;
    delta.x = x;
    SetZ(delta, z);
    SetY(delta, y);
    CActor__FindBoneId(carrier, boneName, &bone);
    other->carrierDelta = delta;
    CSimple__SetCarrier(other, carrier, bone, 1.0f);
    if (owned && boneName) delete[] boneName;
}

// The linker dropped the function here, only its constants are left. The body is a guess: attaches another actor to the end of a bone.
void Actor__Dropped4(ts_Actor* ts, int thread)
{
    U8 bone = ts_PopInt(ts, thread);
    CSimple__SetCarrier((CSimple*)ts_PopActor(ts, thread, 0), ts->actorInfo.actor, bone, 1.0f);
}

void Actor__DetatchActor(ts_Actor* ts, int thread)
{
    CActor* other = ts_PopActor(ts, thread, 1);
    if (other) CSimple__SetCarrier((CSimple*)other, 0, 0xFF, 1.0f);
}

// Moves the texture of the actor, in texture widths and heights per second.
void Actor__UVTextureScroll(ts_Actor* ts, int thread)
{
    float vSpeed = ts_PopFloat(ts, thread);
    float uSpeed = ts_PopFloat(ts, thread);
    CActor* actor = ts->actorInfo.actor;
    SetUSpeed(GetTextureAnim(actor), uSpeed);
    SetVSpeed(actor->ts->textureAnim, vSpeed);
}

// The same for another actor.
void Actor__UVTextureScrollActor(ts_Actor* ts, int thread)
{
    CActor* actor = ts_PopActor(ts, thread, 0);
    float vSpeed = ts_PopFloat(ts, thread);
    float uSpeed = ts_PopFloat(ts, thread);
    SetUSpeed(GetTextureAnim(actor), uSpeed);
    SetVSpeed(actor->ts->textureAnim, vSpeed);
}

void Actor__RotateVelTextureScrollActor(ts_Actor* ts, int thread)
{
    CActor* actor = ts_PopActor(ts, thread, 0);
    float spin = ts_PopFloat(ts, thread);
    SetSpin(GetTextureAnim(actor), spin);
}

// Sorts the model of an actor and its secondary models into the visibility regions of all scenes again, by where they are now.
void Actor__MoveToWorldVisRegion(ts_Actor* ts, int thread)
{
    CActor* actor = ts_PopActor(ts, thread, 0);
    SceneMgr__ReattachInstance(actor->ts, 0);
    SecondaryModelSet* models = actor->secondaryModels;
    if (models) {
        // Written as a for loop, the code comes out different.
        int i = 0;
        if (i < models->count) {
            do {
                SceneMgr__ReattachInstance(&actor->secondaryModels->instances[i], 0);
                i++;
            } while (i < actor->secondaryModels->count);
        }
    }
}
}
