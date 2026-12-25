// Script natives of actors: when they are updated, variables of their script threads, how a saved game keeps them, bones, alpha.
#define OWNS_801DAC70
#include "game/functions.h"
#include "game/actor.h"
#include "game/script.h"
#include "game/simple.h"

extern "C" {
void RunAiThread(ts_Actor* ts) asm("AnimScript__RunActorThread");
void SetVarString(ts_Actor* ts, int thread, const char* name, const char* value) asm("Script__SetStringVariable");
float GetVarFloat(ts_Actor* ts, int thread, const char* name) asm("ScriptGetVariableFloat");
int FindBone(CActor* actor, const char* name, U8* bone) asm("CActor__GetBoneMatrix");
Vec3f BoneWorldPosition(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
}

// The actor that the script runs on.
static inline CSimple* Self(ts_Actor* ts) { return (CSimple*)(CActor*)ts->actorInfo.actor; }
static inline CSimple* PopSimple(ts_Actor* ts, int thread) { return (CSimple*)ts_PopActor(ts, thread, 0); }
static inline void FreeString(char* text, int owned) { if (owned && text) delete[] text; }
// Changes how a saved game keeps the actor, the number in saveKey stays.
static inline void SetSaveMode(CActor* actor, U32 mode) { actor->saveKey = (actor->saveKey & SAVE_GAME_NUMBER_MASK) | mode; }

extern "C" {
// Ends the effect of Simple__SetAndLockEnvActive.
void Simple__UnlockEnvActive(ts_Actor* ts, int thread) {
    PopSimple(ts, thread)->envActiveLocked = 0;
}

void Simple__SetSkipScatterUpdate(ts_Actor* ts, int thread) {
    int skip = ts_PopInt(ts, thread) != 0;
    Self(ts)->skipScatterUpdate = skip;
}

void Simple__SetOBBInWorldLocked(ts_Actor* ts, int thread) {
    int locked = ts_PopInt(ts, thread) != 0;
    Self(ts)->obbInWorldLocked = locked;
}

void Simple__SetAlwaysOnStage(ts_Actor* ts, int thread) {
    int always = ts_PopInt(ts, thread) != 0;
    PopSimple(ts, thread)->alwaysOnStage = always;
}

// Runs the AI script of another actor from its start, then the second part of the actor's setup.
void Simple__AIScriptRun(ts_Actor* ts, int thread) {
    CSimple* actor = PopSimple(ts, thread);
    RunAiThread(actor->ts);
    actor->Simple_v46();
}

// The AI thread counts as started while one of its variables is set.
void Simple__AIScriptSetInt(ts_Actor* ts, int thread) {
    int owned;
    CSimple* actor = PopSimple(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    int value = ts_PopInt(ts, thread);
    U8 flags = actor->ts->threads[TS_THREAD_AI]->flags;
    actor->ts->threads[TS_THREAD_AI]->flags |= TS_STARTED;
    ts_SetVarInt(actor->ts, TS_THREAD_AI, name, value);
    actor->ts->threads[TS_THREAD_AI]->flags = flags;
    FreeString(name, owned);
}

void Simple__AIScriptSetFloat(ts_Actor* ts, int thread) {
    int owned;
    CSimple* actor = PopSimple(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    float value = ts_PopFloat(ts, thread);
    U8 flags = actor->ts->threads[TS_THREAD_AI]->flags;
    actor->ts->threads[TS_THREAD_AI]->flags |= TS_STARTED;
    ts_SetVarFloat(actor->ts, TS_THREAD_AI, name, value);
    actor->ts->threads[TS_THREAD_AI]->flags = flags;
    FreeString(name, owned);
}

// Unlike the two above it leaves the thread marked as not started, whatever it was before.
void Simple__AIScriptSetString(ts_Actor* ts, int thread) {
    int nameOwned;
    int valueOwned;
    CSimple* actor = PopSimple(ts, thread);
    char* name = ts_PopString(ts, thread, &nameOwned);
    char* value = ts_PopString(ts, thread, &valueOwned);
    actor->ts->threads[TS_THREAD_AI]->flags |= TS_STARTED;
    SetVarString(actor->ts, TS_THREAD_AI, name, value);
    actor->ts->threads[TS_THREAD_AI]->flags &= ~TS_STARTED;
    FreeString(name, nameOwned);
    FreeString(value, valueOwned);
}

void Simple__AIScriptGetInt(ts_Actor* ts, int thread) {
    int owned;
    CSimple* actor = PopSimple(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    int value = ts_GetVarInt(actor->ts, TS_THREAD_AI, name);
    FreeString(name, owned);
    ts_PushInt(ts, thread, value);
}

void Simple__AIScriptGetFloat(ts_Actor* ts, int thread) {
    int owned;
    CSimple* actor = PopSimple(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    float value = GetVarFloat(actor->ts, TS_THREAD_AI, name);
    FreeString(name, owned);
    ts_PushFloat(ts, thread, value);
}

// Pops the bits for CSimple::collisionParticipating, -1 for the default of the actor's class.
void Simple__SetCollisionParticipating(ts_Actor* ts, int thread) {
    int bits = ts_PopInt(ts, thread);
    CSimple* self = Self(ts);
    self->collisionParticipating = bits;
    CSimple__UpdateCollisionMask(self);
}

// Sets the save mode to SAVE_GAME_NONE.
void Simple__DestroyUponTaksDeath(ts_Actor* ts, int thread) {
    CActor__ClearSaveState(ts_PopActor(ts, thread, 0));
}

void Simple__SetSaveGameSaveState(ts_Actor* ts, int thread) {
    SetSaveMode(ts_PopActor(ts, thread, 0), SAVE_GAME_STATE);
}

void Simple__SetSaveGameRespawnState(ts_Actor* ts, int thread) {
    SetSaveMode(ts_PopActor(ts, thread, 0), SAVE_GAME_RESPAWN);
}

void Simple__SetSaveGameSaveAndRespawn(ts_Actor* ts, int thread) {
    SetSaveMode(ts_PopActor(ts, thread, 0), SAVE_GAME_STATE | SAVE_GAME_RESPAWN);
}

void Simple__SetSaveGameNoState(ts_Actor* ts, int thread) {
    SetSaveMode(ts_PopActor(ts, thread, 0), SAVE_GAME_NO_STATE);
}

void Simple__ForceSaveStateOther(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    actor->saveKey = (actor->saveKey & ~SAVE_GAME_RESPAWN) | SAVE_GAME_STATE;
}

void Simple__IsEnvActive(ts_Actor* ts, int thread) {
    if (PopSimple(ts, thread)->envActive) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

void Actor__Holographic(ts_Actor* ts, int thread) {
    int on = ts_PopInt(ts, thread) != 0;
    Instance__SetHolographic(ts, on);
}

// This and the next two pop the number of the script thread, the value, the name of the variable, and the actor (here it
// is the one that the script runs on, and not popped).
void Actor__SetAnimScriptVar(ts_Actor* ts, int thread) {
    int owned;
    int target = ts_PopInt(ts, thread);
    int value = ts_PopInt(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    ts_SetVarInt(Self(ts)->ts, target, name, value);
    FreeString(name, owned);
}

void Actor__ActorSetAnimScriptVar(ts_Actor* ts, int thread) {
    int owned;
    int target = ts_PopInt(ts, thread);
    int value = ts_PopInt(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_SetVarInt(actor->ts, target, name, value);
    FreeString(name, owned);
}

void Actor__ActorSetAnimScriptVarFloat(ts_Actor* ts, int thread) {
    int owned;
    int target = ts_PopInt(ts, thread);
    float value = ts_PopFloat(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_SetVarFloat(actor->ts, target, name, value);
    FreeString(name, owned);
}

void Actor__ActorGetAnimScriptVarFloat(ts_Actor* ts, int thread) {
    int owned;
    int target = ts_PopInt(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_PushFloat(ts, thread, GetVarFloat(actor->ts, target, name));
    FreeString(name, owned);
}

void Actor__ActorGetAnimScriptVarInt(ts_Actor* ts, int thread) {
    int owned;
    int target = ts_PopInt(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = ts_PopActor(ts, thread, 0);
    ts_PushInt(ts, thread, ts_GetVarInt(actor->ts, target, name));
    FreeString(name, owned);
}

// Pushes the place of a bone in the world: x, y, z. There is no check that the actor has a bone of that name.
void Actor__GetBonePosition(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CActor* actor = ts_PopActor(ts, thread, 0);
    U8 bone;
    FindBone(actor, name, &bone);
    Vec3f pos = BoneWorldPosition(actor, bone);
    ts_PushFloat(ts, thread, pos.x);
    ts_PushFloat(ts, thread, pos.y);
    ts_PushFloat(ts, thread, pos.z);
    FreeString(name, owned);
}

void Actor__SetAlpha(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    CSimple__SetAlpha(actor, ts_PopFloat(ts, thread));
}
}
