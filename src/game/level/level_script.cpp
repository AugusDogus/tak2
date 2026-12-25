// The script of a level, the creation of actors by type name, and random numbers for the scripts.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/level_script.h"
#include "game/script.h"
#include "game/simple.h"

extern "C" {
extern S32 gRandomSeed;                // seed of the random numbers

Flags GetActorTypeCategory(const char* name) asm("ActorTypeCategoryFromName");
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
        AnimScript__RunActorThread(&script);
        CEventDispatcher__Register(&gEvents, this, EVENT_TO_LEVEL);
    }
}

// The script gets event 0x54 with all groups before its thread is freed.
LevelScript::~LevelScript()
{
    if (script.threads[TS_THREAD_AI]) {
        LevelScript::HandleEvent(0xFFFF0054, 0, 0);
        AnimScript__DestroyThread(&script, TS_THREAD_AI);
    }
}

// Runs the script for the time of one frame.
extern "C" void LevelScript__Update(LevelScript* self)
{
    ts_Advance(&self->script, TS_THREAD_AI, (U16)(int)(gTime.dt * kScriptTicksPerSecond));
}

// Called once when the game starts, does nothing.
extern "C" void LevelScript__InitSystem() {}

void LevelScript::HandleEvent(int id, void* data, CActor* sender)
{
    AnimScript__CallActorLabel(&script, TS_THREAD_ANIM2, id, (int)data, (int)sender);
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
        *(S32*)data = AnimScript__SaveState(ts, (SavedThread*)(data + LevelScript__GetSaveHeaderSize(this)));
    } else {
        ts_Actor* ts = &script;
        int result = -2;
        int entry = AnimScript__GetPreRestoreEntryPoint(ts, TS_THREAD_AI);
        if (entry != -1) result = AnimScript__CallActorLabelWithResult(ts, entry, 0, 0);
        if (result == -2) AnimScript__RestoreState(ts, (SavedThread*)(data + LevelScript__GetSaveHeaderSize(this)), *(S32*)data);
        entry = AnimScript__GetPostRestoreEntryPoint(ts, TS_THREAD_AI);
        if (entry != -1) AnimScript__CallActorLabelWithResult(ts, entry, 0, 1);
    }
    LevelScript::GetSaveSize();
}

#ifdef WHOLE_UNIT
// Retail has only the strings and constants of this function: nothing calls it, so the linker dropped it. It showed that a
// checkpoint was reached; how it used the numbers is a guess.
void LevelScript__Dropped(const Vec3f& pos, unsigned time, F32* text)
{
    ParticleEffect__Spawn("cu_checkpoint", &pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    Sfx__Play3DAtPos("tiki_pickup", &pos, 0);
    text[0] = 0.4f;
    text[1] = 0.35f;
    text[2] = 0.5f;
    text[3] = 0.3f;
    float t = (float)time;
    t -= 54.0f;
    t *= 1.0f / 108.0f;
    text[4] = t;
    text[5] = -0.15f;
    text[6] = 0.11f;
    text[7] = 27.0f;
    text[8] = 118.0f;
    text[9] = 1.25f;
    text[10] = -0.2f;
    text[11] = 10.0f;
    text[12] = 195.0f;
}
#endif

// Creates an actor of a type at a place and sets it up, 0 if that fails. modelPath is the directory of the model, or 0; the
// script is loaded into the instance of the actor if the name is not empty. A banana tree gets its type name back as its name.
extern "C" CSimple* Simple__CreateFromType(const char* type, const char* model, const char* modelPath, const char* script, const Vec3f& pos,
                                float yaw, int visibilitySet)
{
    CSimple* actor = CreateActorByTypeName(type);
    if (!actor) return 0;
    Mtx33 rot;
    rot.SetRotY(yaw);
    CActor__Place(actor, &pos, &rot);
    CSimple__SetName(actor, model);
    CSimple__SetModelName(actor, model);
    if (modelPath) CSimple__SetModelPath(actor, modelPath);
    actor->visibilitySet = visibilitySet;
    if (!actor->Setup()) {
        delete actor;
        actor = 0;
    } else {
        strcpy(actor->name, type);
        actor->actorType = ActorTypeIdFromName(type);
        actor->category |= GetActorTypeCategory(type);
        if (script && *script) AnimScript__LoadActorThread(actor->ts, script, 0);
    }
    if (strcasecmp(type, "banana tree") == 0) CSimple__SetName(actor, type);
    return actor;
}

// A random number from lo to hi other than *last, which is set to it.
extern "C" int Game__GetNewRandomIntImpl(S32* last, int lo, int hi)
{
    int number;
    do number = Rand__RangeInt(&gRandomSeed, lo, hi);
    while (number == *last);
    *last = number;
    return number;
}

// Puts a random number that is not in the list at its front and drops the last one. After 20 attempts it takes any number.
// There is no return statement: the caller gets the number that is left in the result register.
extern "C" int Game__GetNewRandomIntListImpl(S32* list, int count, int lo, int hi)
{
    int tries = 0;
    int found;
    int number;
    int i;
    do {
        found = 0;
        number = Rand__RangeInt(&gRandomSeed, lo, hi);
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
