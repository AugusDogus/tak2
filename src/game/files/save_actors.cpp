// The actors in a save record: which are saved and how, and how they are found, changed, removed and created on loading.
#define OWNS_80070A14
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/actor_types.h"
#include "game/missile.h"
#include "game/offset.h"
#include "game/pickups.h"
#include "game/save.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/variables.h"
#include "game/world.h"

// Results of SaveGame__GetActorSaveKind (names descriptive).
enum SavedActorKind {
    SAVED_PICKUP = 0,
    SAVED_AVATAR = 1,
    SAVED_MISSILE = 2,
    SAVED_SIMPLE = 3
};

// SavedActor::flags
enum {
    SAVED_RESTORED = 4,
    SAVED_NON_PROTAGONIST = 8
};

enum { SAVE_GAME_ANY = SAVE_GAME_RESPAWN | SAVE_GAME_STATE | SAVE_GAME_NO_STATE };

extern "C" {
int GetScriptSource(ts_Actor* ts, int thread) asm("AnimScript__GetThreadSource");
int HasScripts(ts_Actor* ts) asm("AnimScript__HasThreads");
int StartScript(ts_Actor* ts, int thread, int source, int type, int arg) asm("AnimScript__LoadThread");
Flags GetTypeLayers(const char* type) asm("ActorTypeCategoryFromName");

int SaveGame__SavesActorState(SaveGame* self, CActor* actor);
char* SaveGame__SerializeActor(SaveGame* self, char* data, CActor* actor, SavedActor* saved, int kind, int save);
int SaveGame__FindActor(SaveGame* self, int key);
int SaveGame__SavesPickup(SaveGame* self, CActor* actor);
SavedPickup* SaveGame__FindSavedPickup(SaveGame* self, U32 count, SavedPickup* pickups, CActor* actor);
SavedActor* SaveGame__FindSavedActor(SaveGame* self, U32 count, SavedActor* actors, CActor* actor);
}

static inline int Align16(int n) { return n + (((n ^ 0xF) + 1) & 0xF); }

// Next node of the list of all actors, the first one after 0.
static inline ActorListNode* NextActor(ActorListNode* node)
{
    CActorMgr* mgr = gActorMgr;
    if (node) return node->next;
    return mgr->all.head;
}

static inline void SetPos(SavedActor* saved, const Vec3f& pos) { saved->pos = pos; }
static inline void SetPos(CActor* actor, const Vec3f& pos) { actor->pos.Set(pos.x, pos.y, pos.z); }

// Whether the manager is about to delete the actor.
static inline int IsDead(CActor* actor)
{
    int dead = 0;
    if (actor->dying && actor->holdCount <= 0) dead = 1;
    return dead;
}

// Size of the text from the level file that an actor was created from, rounded up to 16.
static inline int LevelDataSize(SaveGame* self, CActor* actor)
{
    int index = Environment__FindActor((char*)(Environment*)self->environment, actor);
    int size = Environment__GetSettingsSize((char*)(Environment*)self->environment, index);
    size += ((Environment__GetSettingsSize((char*)(Environment*)self->environment, index) ^ 0xF) + 1) & 0xF;
    return size;
}

// Number of actors in the environment.
static inline S32& EnvironmentCount(SaveGame* self) { return OFF(S32, (Environment*)self->environment, 4); }

static inline void DeleteEnvActor(SaveGame* self, CActor* actor)
{
    CActor__MarkForDeath(actor, 0.0f);
    SaveGame__PrintActor(self, "- Deleting Env Actor -", (char*)actor);
}

// Size of the pickup section of a record.
extern "C" int SaveGame__GetPickupsSize(SaveGame* self)
{
    int count = 0;
    for (ActorListNode* node = NextActor(0); node; node = NextActor(node))
        if (SaveGame__SavesPickup(self, node->actor)) count++;
    return Align16(count * sizeof(SavedPickup));
}

// Whether the state of an actor goes into the record: in the checkpoint those that respawn, else those with SAVE_GAME_STATE.
extern "C" int SaveGame__SavesActorState(SaveGame* self, CActor* actor)
{
    if (self->checkpoint == 0) return (actor->saveKey >> 29) & 1;
    int saved = 1;
    if (!(actor->saveKey & SAVE_GAME_RESPAWN)) saved = 0;
    return saved;
}

// Size of the actor section of a record.
extern "C" int SaveGame__GetActorsSize(SaveGame* self)
{
    int size = 0;
    for (ActorListNode* node = NextActor(0); node; node = NextActor(node)) {
        CActor* actor = node->actor;
        U32 kind = SaveGame__GetActorSaveKind(actor);
        switch (kind) {
        case SAVED_PICKUP:
            if (HasScripts(actor->ts)) {
                if (SaveGame__SavesActorState(self, actor)) {
                    size += actor->Actor_v22();
                    if (IsType(actor, kClass_Simple) && (actor->saveKey & SAVE_GAME_RESPAWN) && EnvironmentCount(self))
                        size += LevelDataSize(self, actor);
                }
                size += sizeof(SavedActor);
            }
            break;
        case SAVED_AVATAR:
        case SAVED_MISSILE:
        case SAVED_SIMPLE:
            if (SaveGame__SavesActorState(self, actor)) {
                if (self->checkpoint == 0) size += actor->Actor_v22();
                if (IsType(actor, kClass_Simple) && (actor->saveKey & SAVE_GAME_RESPAWN) && EnvironmentCount(self))
                    size += LevelDataSize(self, actor);
            }
            size += sizeof(SavedActor);
            break;
        }
    }
    return size;
}

// Writes the pickup and actor sections.
extern "C" void SaveGame__SaveActors(SaveGame* self, SavedPickup* pickups, SavedActor* actors)
{
    int numPickups = 0;
    int numActors = 0;
    char* end = 0;
    for (ActorListNode* node = NextActor(0); node; node = NextActor(node)) {
        LoadIdleCallback();
        CActor* actor = node->actor;
        if (IsDead(actor)) continue;
        U32 kind = SaveGame__GetActorSaveKind(actor);
        switch (kind) {
        case SAVED_PICKUP: {
            CPickup* pickup = (CPickup*)actor;
            if (HasScripts(actor->ts)) {
                end = SaveGame__SerializeActor(self, end, actor, actors, kind, 1);
                numActors++;
                actors->type = pickup->kind;
                actors = (SavedActor*)end;
            }
            if (SaveGame__SavesPickup(self, actor)) {
                numPickups++;
                pickups->key = actor->saveKey;
                pickups->pos = actor->pos;
                pickups->kind = pickup->kind;
                pickups->scale = pickup->scale;
                pickups->unk_20 = pickup->id;
                pickups->phases = SaveGame__GetActorPhases((char*)self, actor);
                pickups->unk_24 = pickup->visibilitySet;
                pickups->unk_29 = *(volatile S32*)&pickup->takes;     // volatile: the whole word is read
                pickups++;
                if (self->checkpoint == 0)
                    CmdCon__Print(gConsole, "Saving Pickup   -> %25s, %30s, id=%lx\n", pickup->name, actor->ts->actorInfo.name,
                                  actor->saveKey);
            }
            break;
        }
        case SAVED_SIMPLE: {
            int type = ((CSimple*)actor)->actorType;
            actors->type = type;
            if (type == ACTOR_NONE) break;
        }
        case SAVED_AVATAR:
        case SAVED_MISSILE:
            end = SaveGame__SerializeActor(self, end, actor, actors, kind, 1);
            numActors++;
            actors = (SavedActor*)end;
            break;
        }
    }
    self->record->numPickups = numPickups;
    self->record->numActors = numActors;
}

// Writes the record of an actor, or reads the state of the actor back when save is 0. data is the address after the head
// of the record; it is only used for reading. Returns the address of the next record.
extern "C" char* SaveGame__SerializeActor(SaveGame* self, char* data, CActor* actor, SavedActor* saved, int kind, int save)
{
    CSimple* simple = (CSimple*)actor;
    if (save) {
        memset(saved->name, 0, 0x20);
        saved->key = actor->saveKey;
        saved->link = -1;
        saved->unk_34 = 0;
        saved->unk_36 = 0;
        for (int i = 0; i <= 3; i++) saved->anims[i] = GetScriptSource(actor->ts, i);
        saved->kind = kind;
        saved->dataSize = 0;
        saved->flags = 0;
        SetPos(saved, actor->pos);
        saved->phases = SaveGame__GetActorPhases((char*)self, actor);
        if (((CProtagonist*)actor)->nonProtagonist == 0) saved->flags &= ~SAVED_NON_PROTAGONIST;
        else saved->flags |= SAVED_NON_PROTAGONIST;
        char* start = (char*)(saved + 1);
        data = start;
        if (SaveGame__SavesActorState(self, actor)) {
            char* name = simple->name;
            if (IsType(actor, kClass_Simple) && (actor->saveKey & SAVE_GAME_RESPAWN)) {
                DebugPrintf("Respawner found - %s, %s, id = %lx\n", name, actor->ts->info->name, actor->saveKey);
                if (EnvironmentCount(self)) {
                    int index = Environment__FindActor((char*)(Environment*)self->environment, actor);
                    int size = Environment__GetSettingsSize((char*)(Environment*)self->environment, index);
                    saved->unk_36 = size;
                    saved->unk_34 = Align16(size);
                    saved->dataSize += saved->unk_34;
                    Environment__CopySettings((Environment*)self->environment, index, data);
                    DebugPrintf("Found Env Source Data\n");
                } else
                    DebugPrintf("Did not find Env Source data for this respawner\n");
            }
            if (IsType(actor, kClass_Simple)) {
                if (strcmp(name, simple->modelName)) strcpy(saved->name, simple->modelName);
                saved->link = simple->visibilitySet;
            }
            if (self->checkpoint == 0) {
                saved->dataSize += actor->Actor_v23(start + saved->unk_34, 1);
                actor->Actor_v22();
            }
            CmdCon__Print(gConsole, "Saving Env Actor-> %25s, %30s, id=%lx\n", name, actor->ts->actorInfo.name, actor->saveKey);
        }
        data = start + saved->dataSize;
    } else {
        if (SaveGame__SavesActorState(self, actor)) {
            actor->restoreArg = self->unk_14;
            CmdCon__Print(gConsole, "Loading Env Actor-> %25s, %30s, id=%lx\n", simple->name, actor->ts->actorInfo.name,
                          actor->saveKey);
            actor->Actor_v23(data + saved->unk_34, 0);
            if ((saved->flags & SAVED_NON_PROTAGONIST) && Cast__IsProtagonist(actor)) CProtagonist__DisableCollision(actor);
        }
        data += saved->dataSize;
    }
    return data;
}

// Restores the actors that exist. Removes those that should be in the record of this phase but are not, simple actors that
// the phase does not have, and those that are never saved. Actors that respawn stay.
extern "C" void SaveGame__RestoreActors(SaveGame* self, SavedPickup* pickups, SavedActor* actors)
{
    U32 savedMask = SAVE_GAME_RESPAWN | SAVE_GAME_STATE;
    int phase = CPersistentData__GetInt((char*)&gGame->persistentData, "phase");
    for (ActorListNode* node = NextActor(0); node; node = NextActor(node)) {
        CActor* actor = node->actor;
        CSimple* simple = (CSimple*)actor;
        U32 kind = SaveGame__GetActorSaveKind(actor);
        if (actor->saveKey & savedMask) {
            switch (kind) {
            case SAVED_PICKUP:
                if (HasScripts(actor->ts)) {
                    SavedActor* saved = SaveGame__FindSavedActor(self, self->record->numActors, actors, actor);
                    if (saved) {
                        if (!(saved->flags & SAVED_RESTORED)) {
                            SaveGame__SerializeActor(self, (char*)(saved + 1), actor, saved, kind, 0);
                            saved->flags |= SAVED_RESTORED;
                        }
                    } else if (simple->phaseEnabled[self->record->phase]) {
                        if (!(actor->saveKey & SAVE_GAME_RESPAWN)) DeleteEnvActor(self, actor);
                    }
                } else if (!(actor->saveKey & SAVE_GAME_NO_STATE)) {
                    SavedPickup* saved = SaveGame__FindSavedPickup(self, self->record->numPickups, pickups, actor);
                    if (saved) {
                        actor->pos = saved->pos;
                        CPickup__SetTakes((char*)actor, saved->unk_29);
                        saved->key = -1;
                        Vec3f& scale = simple->scale;
                        if (scale.x == 1.0f && scale.y == 1.0f && scale.z == 1.0f) {
                            U16 flags = actor->ts->flags;
                            CSimple__SetScale(actor, &saved->scale);
                            actor->ts->flags = flags;
                        }
                    } else if (simple->phaseEnabled[self->record->phase]) {
                        if (!(actor->saveKey & SAVE_GAME_RESPAWN)) DeleteEnvActor(self, actor);
                    }
                }
                break;
            case SAVED_AVATAR:
                if (self->unk_4C) break;
            case SAVED_MISSILE:
            case SAVED_SIMPLE: {
                SavedActor* saved = SaveGame__FindSavedActor(self, self->record->numActors, actors, actor);
                if (saved) {
                    int restore = 0;
                    if (kind == SAVED_AVATAR) restore = 1;
                    else restore = SaveGame__SavesActorState(self, actor);
                    if (restore) {
                        if (!(saved->flags & SAVED_RESTORED)) {
                            SaveGame__SerializeActor(self, (char*)(saved + 1), actor, saved, kind, 0);
                            saved->flags |= SAVED_RESTORED;
                        }
                    }
                } else if (IsType(actor, kClass_Simple) && simple->phaseEnabled[self->record->phase]) {
                    if (!(actor->saveKey & SAVE_GAME_RESPAWN)) DeleteEnvActor(self, actor);
                } else if (IsType(actor, kClass_Simple) && !simple->phaseEnabled[phase]) {
                    if (!(actor->saveKey & SAVE_GAME_RESPAWN)) DeleteEnvActor(self, actor);
                }
                break;
            }
            }
        } else if (!(actor->saveKey & SAVE_GAME_NO_STATE)) {
            DeleteEnvActor(self, actor);
        }
    }
}

// Removes the actors that are never saved.
extern "C" void SaveGame__DeleteUnsavedActors(SaveGame* self)
{
    for (ActorListNode* node = NextActor(0); node; node = NextActor(node)) {
        CActor* actor = node->actor;
        if (!(actor->saveKey & SAVE_GAME_ANY)) DeleteEnvActor(self, actor);
    }
}

// Creates the actors of the current record that do not exist, if they belong to the current phase. stateMask selects them
// by the top byte of their key.
extern "C" void SaveGame__CreateMissingActors(SaveGame* self, U32 stateMask)
{
    SaveRecord* record = self->record;
    char* data = self->unpacked;
    SavedPickup* savedPickup = (SavedPickup*)(data + record->pickupsOffset);
    SavedActor* saved = (SavedActor*)(data + record->actorsOffset);
    U8 phaseBit = 1 << CPersistentData__GetInt((char*)&gGame->persistentData, "phase");
    U32 i;
    for (i = 0; i < self->record->numPickups; i++, savedPickup++) {
        if (SaveGame__FindActor(self, savedPickup->key) || !(savedPickup->phases & phaseBit) || !(savedPickup->key & stateMask)) continue;
        CPickup* pickup = new CPickup(savedPickup->kind, savedPickup->pos, savedPickup->unk_24);
        pickup->id = savedPickup->unk_20;
        pickup->saveKey = savedPickup->key;
        CPickup__SetTakes((char*)pickup, savedPickup->unk_29);
        Vec3f& scale = pickup->scale;
        if (scale.x == 1.0f && scale.y == 1.0f && scale.z == 1.0f) {
            U16 flags = pickup->ts->flags;
            CSimple__SetScale(pickup, &savedPickup->scale);
            pickup->ts->flags = flags;
        }
        SaveGame__PrintActor(self, "- Creating Pickup -", (char*)pickup);
    }
    for (i = 0; i < self->record->numActors; i++) {
        CActor* created = 0;
        if (!SaveGame__FindActor(self, saved->key) && (saved->key & stateMask) && (saved->phases & phaseBit)) {
            switch (saved->kind) {
            case SAVED_PICKUP: {
                Vec3f origin(0.0f, 0.0f, 0.0f);
                CPickup* pickup = new CPickup(saved->type, origin, saved->link);
                created = pickup;
                // A bug of the original: this is the record after the last pickup, not that of this one.
                pickup->id = savedPickup->unk_20;
                pickup->saveKey = saved->key;
                CPickup__SetTakes((char*)pickup, savedPickup->unk_29);
                SaveGame__PrintActor(self, "- Creating Pickup -", (char*)pickup);
                break;
            }
            case SAVED_SIMPLE: {
                CSimple* simple;
                if (saved->unk_34) {
                    simple = (CSimple*)Environment__CreateActorFromSettings((char*)(Environment*)self->environment, (char*)(saved + 1), saved->unk_36);
                    simple->saveKey = saved->key;
                } else {
                    char name[0x20];
                    name[0] = 0;
                    simple = (CSimple*)CreateActorByTypeName((const char*)ActorTypeNameFromId(saved->type));
                    SetPos(simple, saved->pos);
                    Mtx33 rot;
                    rot.SetRotY(0.0f);
                    CActor__Place((char*)simple, &saved->pos, &rot);
                    if (saved->name[0]) {
                        strcpy(name, simple->name);
                        CSimple__SetName((char*)simple, saved->name);
                        CSimple__SetModelName((char*)simple, saved->name);
                    }
                    int visibilitySet = saved->link;
                    if (visibilitySet < 0) visibilitySet = -1;
                    simple->visibilitySet = visibilitySet;
                    if (!simple->Simple_v45()) {
                        delete simple;
                        break;
                    }
                    if (name[0]) strcpy(simple->name, name);
                    simple->saveKey = saved->key;
                    simple->category |= GetTypeLayers((const char*)ActorTypeNameFromId(saved->type));
                    created = simple;
                }
                SaveGame__PrintActor(self, "- Creating Env Actor -", (char*)simple);
                break;
            }
            case SAVED_MISSILE: {
                CMissile* missile = new CMissile();
                Cast__AddProtagonist(gActorMgr, missile);
                missile->deleteWhenUnlisted = 1;
                missile->saveKey = saved->key;
                break;
            }
            case SAVED_AVATAR:
                break;
            }
            if (created) {
                for (int thread = TS_THREAD_AI; thread >= 0; thread--) {
                    int source = saved->anims[thread];
                    if (!source || created->ts->threads[thread]) continue;
                    int file = Database__GetFileNameForObject(source, 0);
                    int type = thread == TS_THREAD_AI ? 0x25 : 0x26;
                    if (StartScript(created->ts, thread, file, type, 1) && thread == TS_THREAD_AI) {
                        created->ts->threads[TS_THREAD_AI]->flags |= TS_STARTED;
                        AnimScript__SetLabelAddress(created->ts, TS_THREAD_AI, 0);
                        ts_Advance(created->ts, TS_THREAD_AI, 1);
                    }
                }
            }
        }
        saved = (SavedActor*)((char*)saved + (saved->dataSize + sizeof(SavedActor)));
    }
}

// Looks for a living actor by its key and leaves it in foundActor. Returns 1 if there is one.
extern "C" int SaveGame__FindActor(SaveGame* self, int key)
{
    self->foundActor = 0;
    for (ActorListNode* node = NextActor(0); node; node = NextActor(node)) {
        CActor* actor = node->actor;
        self->foundActor = actor;
        if (actor && actor->saveKey == key) {
            if (!IsDead(actor)) return 1;
        }
    }
    return 0;
}

// Whether an actor goes into the pickup section.
extern "C" int SaveGame__SavesPickup(SaveGame* self, CActor* actor)
{
    if (IsType(actor, kClass_Pickup)) {
        if (!IsDead(actor) && SaveGame__SavesActorState(self, actor)) return 1;
    }
    return 0;
}

// The next two find the saved record of an actor.
extern "C" SavedPickup* SaveGame__FindSavedPickup(SaveGame* self, U32 count, SavedPickup* pickups, CActor* actor)
{
    for (U32 i = 0; i < count; i++, pickups++)
        if (actor->saveKey == pickups->key) return pickups;
    return 0;
}

extern "C" SavedActor* SaveGame__FindSavedActor(SaveGame* self, U32 count, SavedActor* actors, CActor* actor)
{
    for (U32 i = 0; i < count; i++) {
        if (actor->saveKey == actors->key) return actors;
        actors = (SavedActor*)((char*)actors + (actors->dataSize + sizeof(SavedActor)));
    }
    return 0;
}
