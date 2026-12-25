// Script natives that compare the actor of the script with others, find actors and instances by name, and set entry points of the script.
#define OWNS_801DF968
#include "game/functions.h"
#include "game/collision.h"
#include "game/events.h"
#include "game/files.h"
#include "game/script.h"
#include "game/simple.h"

extern "C" {
// Attaches a particle effect to a bone of another actor and returns the id of the Attacher, 0 if that fails.
void OtherActorCreateAttacher(ts_Actor* ts, int thread) {
    int ownsBoneName;
    int ownsEffectName;
    Bone* bone;
    CActor* other = ts_PopActor(ts, thread, 0);
    char* boneName = ts_PopString(ts, thread, &ownsBoneName);
    char* effectName = ts_PopString(ts, thread, &ownsEffectName);
    Skeleton__FindBoneByName(other->ts->skeleton, &bone, boneName);
    int attacher = Attacher__AttachEmitterToBone(effectName, (char*)other, bone, 0.0f, 0.0f);
    ts_PushInt(ts, thread, attacher);
    if (ownsEffectName && effectName) delete[] effectName;
    if (ownsBoneName && boneName) delete[] boneName;
}

// 1 if the other actor has this instance name.
void IsOtherActorThisInstanceName(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CActor* other = ts_PopActor(ts, thread, 0);
    int same = strcasecmp(name, other->ts->info->name) == 0;
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, same);
}

void GetOtherActorDistanceSquared(ts_Actor* ts, int thread) {
    CActor* other = ts_PopActor(ts, thread, 0);
    Vec3f d = other->pos - ts->actorInfo.actor->pos;
    ts_PushFloat(ts, thread, LenSq(d));
}

void GetOtherActorXZDistanceSquared(ts_Actor* ts, int thread) {
    CActor* other = ts_PopActor(ts, thread, 0);
    Vec3f d = other->pos - ts->actorInfo.actor->pos;
    ts_PushFloat(ts, thread, LenSqXZ(d));
}

// The CSimple with the name of an instance of the level, 0 if there is none.
void GetEnvActorFromInstance(ts_Actor* ts, int thread) {
    Instance* instance = (Instance*)ts_PopInt(ts, thread);
    char* actor = 0;
    if (instance) actor = CActorMgr__FindSimpleByName(instance->info->name);
    ts_PushInt(ts, thread, (int)actor);
}

// Does the same as GetEnvActorFromInstance.
void GetEnvActorFromInstanceIfExists(ts_Actor* ts, int thread) {
    Instance* instance = (Instance*)ts_PopInt(ts, thread);
    char* actor = 0;
    if (instance) actor = CActorMgr__FindSimpleByName(instance->info->name);
    ts_PushInt(ts, thread, (int)actor);
}

// The CSimple with this name, 0 if there is none. An empty name is not freed.
void GetEnvActorFromInstanceName(ts_Actor* ts, int thread) {
    int owned;
    char* actor;
    char* name = ts_PopString(ts, thread, &owned);
    if (name == 0 || strcasecmp(name, "") == 0) {
        actor = 0;
    } else {
        actor = CActorMgr__FindSimpleByName(name);
        if (owned) delete[] name;
    }
    ts_PushInt(ts, thread, (int)actor);
}

// 1 if there is a CSimple with this name.
void IsEnvActorFromInstanceNameAvailable(ts_Actor* ts, int thread) {
    int owned;
    int found = 0;
    char* name = ts_PopString(ts, thread, &owned);
    char* actor = 0;
    if (name) actor = CActorMgr__FindSimpleByName(name);
    if (actor) found = 1;
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, found);
}

// The instance with this name in the loaded level files, 0 if there is none.
void GetInstanceFromName(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    char* instance = LoadContext__FindInstanceByName((char*)&gDataPath, name, 0, 0);
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, (int)instance);
}

// The id of an event name. A new name gets the next id.
void Event__ResolveName(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    ts_PushInt(ts, thread, EventNameRegistry__ResolveId((char*)&lbl_803D5328, name));
    if (owned && name) delete[] name;
}

// Entry point of the AI script for events.
void RegisterEventEntryPoint(ts_Actor* ts, int thread) {
    ((CSimple*)ts->actorInfo.actor)->eventLabel = ts_PopInt(ts, thread);
}

// Entry point that is called before the state of the thread is restored from save data.
void RegisterPreScriptRestoreEntryPoint(ts_Actor* ts, int thread) {
    AnimScript__SetPreRestoreEntryPoint(ts, (void*)thread, ts_PopInt(ts, thread));
}

// Entry point that is called after it.
void RegisterPostScriptRestoreEntryPoint(ts_Actor* ts, int thread) {
    AnimScript__SetPostRestoreEntryPoint(ts, (void*)thread, ts_PopInt(ts, thread));
}

void StartEnvActorAnimation(ts_Actor* ts, int thread) {
    int animation = ts_PopInt(ts, thread);
    CActor* other = ts_PopActor(ts, thread, 1);
    if (other) CActor__StartAnimation(other, animation & 0xFFFF, 1, 0, 0);
}

// Goes on at another entry point of the script, the high byte of a script id. Without restart nothing happens if it is the current one.
void JumpToEntryPoint(ts_Actor* ts, int thread) {
    int restart = ts_PopInt(ts, thread) != 0;
    int entry = ts_PopInt(ts, thread);
    ts_StartScript(ts, thread, (entry & 0xFF) << 8, restart);
}
}
