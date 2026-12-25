// The script of a level, the creation of actors by type name, and random numbers for the scripts.
#define OWNS_8009932C
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/script.h"
#include "game/simple.h"

extern "C" {
extern S32 lbl_80405F88;                // random seed

int FindActorType(const char* name) asm("ActorTypeIdFromName");
Flags GetActorTypeCategory(const char* name) asm("ActorTypeCategoryFromName");

CSimple* Simple__CreateFromType(const char* type, const char* model, const char* modelPath, const char* script, const Vec3f& pos,
                     float yaw, int visibilitySet);
}

static inline float PopYawAndZY(ts_Actor* ts, int thread, Vec3f& pos)
{
    float yaw = ts_PopFloat(ts, thread);
    pos.z = ts_PopFloat(ts, thread);
    pos.y = ts_PopFloat(ts, thread);
    return yaw;
}

// Arguments: yaw, z, y, x, script, directory of the model, model, type name. Pushes the new actor, which gets the
// visibility set of the actor that runs the script.
extern "C" void Simple__Create(ts_Actor* ts, int thread)
{
    Vec3f pos;
    float yaw = PopYawAndZY(ts, thread, pos);
    SetX(pos, ts_PopFloat(ts, thread));
    int scriptOwned, pathOwned, modelOwned, typeOwned;
    char* script = ts_PopString(ts, thread, &scriptOwned);
    char* modelPath = ts_PopString(ts, thread, &pathOwned);
    char* model = ts_PopString(ts, thread, &modelOwned);
    char* type = ts_PopString(ts, thread, &typeOwned);
    int visibilitySet = -1;
    if (ts->actorInfo.actor) visibilitySet = ((CSimple*)ts->actorInfo.actor)->visibilitySet;
    CSimple* actor = Simple__CreateFromType(type, model, modelPath, script, pos, yaw, visibilitySet);
    if (typeOwned && type) delete[] type;
    if (modelOwned && model) delete[] model;
    if (pathOwned && modelPath) delete[] modelPath;
    if (scriptOwned && script) delete[] script;
    ts_PushInt(ts, thread, (int)actor);
}

// Loads the script LEVELPATH.adb and starts it. Without one the object does nothing.
LevelScript::LevelScript(const char* levelPath)
{
    memset(&script, 0, sizeof(script));
    strcpy(script.actorInfo.name, "Level script");
    char file[256];
    sprintf(file, "%s.adb", levelPath);
    if (AnimScript__LoadActorThread(&script, file, 0)) {
        AnimScript__RunActorThread((char*)&script);
        CEventDispatcher__Register((char*)&gEvents, (char*)this, EVENT_TO_LEVEL);
    }
}

// The script gets event 0x54 with all groups before its thread is freed.
LevelScript::~LevelScript()
{
    if (script.threads[TS_THREAD_AI]) {
        LevelScript::HandleEvent(0xFFFF0054, 0, 0);
        AnimScript__DestroyThread((char*)&script, TS_THREAD_AI);
    }
}

// Runs the script for the time of one frame.
extern "C" void LevelScript__Update(LevelScript* self)
{
    ts_Advance(&self->script, TS_THREAD_AI, (U16)(int)(gTime.dt * kScriptTicksPerSecond));
}

// Called once when the game starts, does nothing.
extern "C" void fn_80099628() {}

void LevelScript::HandleEvent(int id, void* data, CActor* sender)
{
    AnimScript__CallActorLabel((char*)&script, TS_THREAD_ANIM2, id, (int)data, (int)sender);
}

// Size of what SaveState writes in front of the state of the script: the size of that state, padded to 16 bytes.
extern "C" int LevelScript__GetSaveHeaderSize(LevelScript* self) { return 16; }

int LevelScript::GetSaveSize()
{
    int header = LevelScript__GetSaveHeaderSize(this);
    return header + AnimScript__GetThreadSaveSize(&script, TS_THREAD_AI);
}

// When it reads, the script can have an entry point that runs before. Its result -2 lets the state be restored.
void LevelScript::SaveState(char* data, int save)
{
    if (save) {
        ts_Actor* ts = &script;
        *(S32*)data = AnimScript__SaveState(ts, data + LevelScript__GetSaveHeaderSize(this));
    } else {
        ts_Actor* ts = &script;
        int result = -2;
        int entry = AnimScript__GetPreRestoreEntryPoint(ts, TS_THREAD_AI);
        if (entry != -1) result = AnimScript__CallActorLabelWithResult(ts, entry, 0, 0);
        if (result == -2) AnimScript__RestoreState(ts, data + LevelScript__GetSaveHeaderSize(this), *(S32*)data);
        entry = AnimScript__GetPostRestoreEntryPoint(ts, TS_THREAD_AI);
        if (entry != -1) AnimScript__CallActorLabelWithResult(ts, entry, 0, 1);
    }
    LevelScript::GetSaveSize();
}

// Creates an actor of a type at a place and sets it up, 0 if that fails. modelPath is the directory of the model, or 0; the
// script is loaded into the instance of the actor if the name is not empty. A banana tree gets its type name back as its name.
extern "C" CSimple* Simple__CreateFromType(const char* type, const char* model, const char* modelPath, const char* script, const Vec3f& pos,
                                float yaw, int visibilitySet)
{
    CSimple* actor = (CSimple*)CreateActorByTypeName(type);
    if (!actor) return 0;
    Mtx33 rot;
    rot.SetRotY(yaw);
    CActor__Place((char*)actor, (void*)&pos, &rot);
    CSimple__SetName((char*)actor, model);
    CSimple__SetModelName((char*)actor, model);
    if (modelPath) CSimple__SetModelPath(actor, modelPath);
    actor->visibilitySet = visibilitySet;
    if (!actor->Simple_v45()) {
        delete actor;
        actor = 0;
    } else {
        strcpy(actor->name, type);
        actor->actorType = FindActorType(type);
        actor->category |= GetActorTypeCategory(type);
        if (script && *script) AnimScript__LoadActorThread(actor->ts, script, 0);
    }
    if (strcasecmp(type, "banana tree") == 0) CSimple__SetName((char*)actor, type);
    return actor;
}

// A random number from lo to hi other than *last, which is set to it.
extern "C" int Game__GetNewRandomIntImpl(S32* last, int lo, int hi)
{
    int number;
    do number = Rand__RangeInt(&lbl_80405F88, lo, hi);
    while (number == *last);
    *last = number;
    return number;
}

// Puts a random number that is not in the list at its front and drops the last one. After 20 attempts it takes any number.
// The original has no return statement; the number is left in the result register.
extern "C" int Game__GetNewRandomIntListImpl(S32* list, int count, int lo, int hi)
{
    int tries = 0;
    int found;
    int number;
    int i;
    do {
        found = 0;
        number = Rand__RangeInt(&lbl_80405F88, lo, hi);
        for (i = 0; i < count; i++) {
            if (number == list[i]) {
                found = 1;
                break;
            }
        }
        tries++;
    } while (found && tries < 20);
    for (i = count - 1; i > 0; i--) list[i] = list[i - 1];
    list[0] = number;
}
