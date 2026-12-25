// Script natives of the values that are remembered between levels and saved, and tests of flag bits.
#define OWNS_800971C4
#include "game/functions.h"
#include "game/level.h"
#include "game/save.h"
#include "game/script.h"
#include "game/world.h"

// A value belongs to a name, a key and a level. The global values have only a name.
extern "C" {
// Arguments: name, key, value. For the current level, like the next two.
void PersistentData__Set(ts_Actor* ts, int thread) {
    int nameOwned, keyOwned;
    char* name = ts_PopString(ts, thread, &nameOwned);
    char* key = ts_PopString(ts, thread, &keyOwned);
    int value = ts_PopInt(ts, thread);
    PersistentData__SetValue(&gGame->persistentData, name, key, gWorld->setup->level, value);
    if (nameOwned && name) delete[] name;
    if (keyOwned && key) delete[] key;
}

// Arguments: name, key.
void PersistentData__Get(ts_Actor* ts, int thread) {
    int nameOwned, keyOwned;
    char* name = ts_PopString(ts, thread, &nameOwned);
    char* key = ts_PopString(ts, thread, &keyOwned);
    ts_PushInt(ts, thread, PersistentData__GetValue(&gGame->persistentData, name, key, gWorld->setup->level));
    if (nameOwned && name) delete[] name;
    if (keyOwned && key) delete[] key;
}

// Arguments: name, key, amount. Pushes the new value.
void PersistentData__Add(ts_Actor* ts, int thread) {
    int nameOwned, keyOwned;
    char* name = ts_PopString(ts, thread, &nameOwned);
    char* key = ts_PopString(ts, thread, &keyOwned);
    int amount = ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, PersistentData__AddValue(&gGame->persistentData, name, key, gWorld->setup->level, amount));
    if (nameOwned && name) delete[] name;
    if (keyOwned && key) delete[] key;
}

// Arguments: name, key, name of the level.
void PersistentData__GetLevel(ts_Actor* ts, int thread) {
    int nameOwned, keyOwned, levelOwned;
    char* name = ts_PopString(ts, thread, &nameOwned);
    char* key = ts_PopString(ts, thread, &keyOwned);
    char* level = ts_PopString(ts, thread, &levelOwned);
    CGameMgr* game = gGame;
    ts_PushInt(ts, thread, PersistentData__GetValue(&game->persistentData, name, key, CGameMgr__FindLevel(game, level)));
    if (nameOwned && name) delete[] name;
    if (keyOwned && key) delete[] key;
    if (levelOwned && level) delete[] level;
}

// Arguments: name, key, name of the level, value. Pushes the value.
void PersistentData__SetLevel(ts_Actor* ts, int thread) {
    int nameOwned, keyOwned, levelOwned;
    char* name = ts_PopString(ts, thread, &nameOwned);
    char* key = ts_PopString(ts, thread, &keyOwned);
    char* level = ts_PopString(ts, thread, &levelOwned);
    int value = ts_PopInt(ts, thread);
    CGameMgr* game = gGame;
    PersistentData__SetValue(&game->persistentData, name, key, CGameMgr__FindLevel(game, level), value);
    ts_PushInt(ts, thread, value);
    if (nameOwned && name) delete[] name;
    if (keyOwned && key) delete[] key;
    if (levelOwned && level) delete[] level;
}

// Arguments: name, value.
void PersistentData__SetGlobal(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int value = ts_PopInt(ts, thread);
    CPersistentData__SetInt(&gGame->persistentData, name, value);
    if (owned && name) delete[] name;
}

void PersistentData__GetGlobal(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    ts_PushInt(ts, thread, CPersistentData__GetInt((char*)&gGame->persistentData, name));
    if (owned && name) delete[] name;
}

// Arguments: name, amount. Pushes the new value.
void PersistentData__AddGlobal(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int amount = ts_PopInt(ts, thread);
    ts_PushInt(ts, thread, CPersistentData__AddInt((char*)&gGame->persistentData, name, amount));
    if (owned && name) delete[] name;
}

// Pushes the sum of all values with a name, of every key and level.
void PersistentData__TallyDataByName(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    ts_PushInt(ts, thread, PersistentData__TallyDataByNameImpl(&gGame->persistentData, name));
    if (owned && name) delete[] name;
}

// Whether all bits of a mask are set. Arguments: mask, flags.
void CheckFlag(ts_Actor* ts, int thread) {
    int mask = ts_PopInt(ts, thread);
    int flags = ts_PopInt(ts, thread);
    if ((flags & mask) == mask) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

// Whether any bit of a mask is set. Arguments: mask, flags.
void CheckFlagAny(ts_Actor* ts, int thread) {
    int mask = ts_PopInt(ts, thread);
    int flags = ts_PopInt(ts, thread);
    if (flags & mask) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}
}
