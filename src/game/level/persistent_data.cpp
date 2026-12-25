// PersistentData: named values that survive a level change and go into the save game, and the warp destinations kept in it.
#define OWNS_80052EAC
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/actor_types.h"
#include "game/offset.h"
#include "game/save.h"
#include "game/simple.h"
#include "game/world.h"

// Values of an entry "warp". Its key is the name of an actor of the level.
enum {
    kWarpEntryPoint = 1,        // the avatar appears at the actor, otherwise in front of it and facing it
    kWarpShrine = 2
};

// What happens when a value reaches a goal.
struct PersistentGoal {
    GP(const char) name;
    S32 level;                  // 0x04, -1: the sum over all levels counts
    char unk_08;
    U8 kind;                    // 0x09, 1 and 2 also accept an entry without a level
    char unk_0A[0xE];
    S32 value;                  // 0x18
    char unk_1C[8];
    GP(const char) voiceOver;   // 0x24
};

extern "C" {
extern const F32 kPi asm("lbl_80406F68");     // const, or fn_80054B94 loads it too early
extern PersistentGoal lbl_8039AAD0[];   // ends with the name "-1", which is the only row in the game
extern S32 lbl_80404EFC;                // text buffer used last
extern char lbl_803BF1A4[2][0x32];

void fn_80054A40(PersistentData* self);
PersistentEntry* fn_80054E00(PersistentData* self, const char* name, const char* key, int level, int value);
int fn_80054E80(PersistentData* self, const char* name, const char* key, int level);
void PersistentData__SetValue(PersistentData* self, const char* name, const char* key, int level, int value);
int PersistentData__AddValue(PersistentData* self, const char* name, const char* key, int level, int n);
PersistentEntry* fn_80055060(PersistentData* self, const char* name, const char* key, int level, int value, int match);
PersistentEntry* fn_80055084(PersistentData* self, const char* name, const char* key, int level, int value, int match,
    PersistentEntry* after);
void fn_800551B0(PersistentData* self, PersistentEntry* entry);
int PersistentData__TallyDataByNameImpl(PersistentData* self, const char* name);
int fn_80055364(PersistentData* self);
}

enum { MATCH_ENTRY = MATCH_NAME | MATCH_KEY | MATCH_LEVEL };

// The destination of the last warp.
static inline GP(PersistentEntry)& Warp(PersistentData* self) { return OFF(GP(PersistentEntry), self, 0); }

PersistentData::PersistentData() { fn_80054A40(this); }

PersistentData::~PersistentData() {}

extern "C" {
void fn_80054A40(PersistentData* self)
{
    self->unk_0000 = 0;
    self->unk_0004 = 0;
    self->count = 0;
    memset(self->entries, 0, sizeof(self->entries));
}

// Remembers a warp destination if it is new, and takes the players there.
void fn_80054A80(PersistentData* self, int level, const char* key, int value)
{
    if ((Warp(self) = fn_80055060(self, "warp", key, level, 0, MATCH_ENTRY)) == 0) {
        PersistentData__SetValue(&gGame->persistentData, "warp", key, level, value);
        Warp(self) = fn_80055060(self, "warp", key, level, 0, MATCH_ENTRY);
    }
    if (Warp(self)->level == gWorld->GetLevel()) {
        fn_8006CBE0(gWorld, 0);
    } else {
        fn_80071A1C(gGame->saveGame, Warp(self)->level);
        fn_80067674(gWorld, 1, 0.5f);
        fn_800680E4(gWorld, Warp(self)->level, 0);
    }
}

void fn_80054B70(PersistentData* self, int level, const char* key) { fn_80054A80(self, level, key, kWarpEntryPoint); }

// Place and heading for the avatar at the actor of the warp destination: 3 units in front of a shrine, turned to it.
// Leaves both alone if the level has no such actor.
void fn_80054B94(PersistentData* self, Vec3f* pos, F32* yaw)
{
    ActorListNode* node = gActorMgr->all.head;
    if (!node) return;
    do {
        CSimple* actor = (CSimple*)(CActor*)node->actor;
        node = gActorMgr->all.Next(node);
        if (IsType(actor, kClass_Simple) && actor->actorType == ACTOR_WARP_SHRINE &&
            !strcasecmp(Warp(self)->key, actor->ts->info->name)) {
            *pos = actor->pos;
            *yaw = actor->angles.y;
            if (Warp(self)->value & kWarpEntryPoint) return;
            float x = pos->x;
            pos->x = sinf(*yaw) * 3.0f + x;
            float z = pos->z;
            pos->z = cosf(*yaw) * 3.0f + z;
            *yaw = WrapPiN(*yaw + kPi);
            return;
        }
    } while (node);
}

// Text for a warp destination: the title of its level, or what to show if there is none. Two buffers take turns.
char* fn_80054D50(PersistentData*, PersistentEntry* warp, int isHere)
{
    int i = lbl_80404EFC ^= 1;
    if (!warp) strcpy(lbl_803BF1A4[i], isHere ? "???" : "None available");
    else sprintf(lbl_803BF1A4[i], "%s", (const char*)gLevels[warp->level].title);
    return lbl_803BF1A4[lbl_80404EFC];
}

// Appends an entry, null if the table is full.
PersistentEntry* fn_80054E00(PersistentData* self, const char* name, const char* key, int level, int value)
{
    if (self->count >= PersistentData::kMaxEntries) return 0;
    PersistentEntry* entry = &self->entries[self->count++];
    strncpy(entry->name, name, sizeof(entry->name));
    strncpy(entry->key, key, sizeof(entry->key));
    entry->level = level;
    entry->value = value;
    return entry;
}

// Value of an entry, 0 if there is none.
int fn_80054E80(PersistentData* self, const char* name, const char* key, int level)
{
    PersistentEntry* entry = fn_80055060(self, name, key, level, 0, MATCH_ENTRY);
    if (!entry) return 0;
    return entry->value;
}

void PersistentData__SetValue(PersistentData* self, const char* name, const char* key, int level, int value)
{
    PersistentEntry* entry = fn_80055060(self, name, key, level, 0, MATCH_ENTRY);
    if (!entry) {
        entry = fn_80054E00(self, name, key, level, value);
        if (entry) fn_800551B0(self, entry);
    } else if (entry->value != value) {
        entry->value = value;
        fn_800551B0(self, entry);
    }
}

// Returns the new value. Crashes if the entry is new and the table is full.
int PersistentData__AddValue(PersistentData* self, const char* name, const char* key, int level, int n)
{
    PersistentEntry* entry = fn_80055060(self, name, key, level, 0, MATCH_ENTRY);
    if (!entry) entry = fn_80054E00(self, name, key, level, n);
    else entry->value += n;
    fn_800551B0(self, entry);
    return entry->value;
}

// The next three are for values that have only a name.
int CPersistentData_GetInt(PersistentData* self, const char* name) { return fn_80054E80(self, name, "", -1); }

void fn_80055000(PersistentData* self, const char* name, int value) { PersistentData__SetValue(self, name, "", -1, value); }

int fn_80055030(PersistentData* self, const char* name, int n) { return PersistentData__AddValue(self, name, "", -1, n); }

// First entry that has the given fields; match (PersistentMatch) tells which of them count.
PersistentEntry* fn_80055060(PersistentData* self, const char* name, const char* key, int level, int value, int match)
{
    return fn_80055084(self, name, key, level, value, match, 0);
}

// The same, but starts behind the entry `after`.
PersistentEntry* fn_80055084(PersistentData* self, const char* name, const char* key, int level, int value, int match,
    PersistentEntry* after)
{
    int start;
    if (!after) start = 0;
    else start = after - self->entries + 1;
    for (int i = start; i < self->count; i++) {
        PersistentEntry* entry = &self->entries[i];
        if ((match & MATCH_LEVEL) && entry->level != level) continue;
        if ((match & MATCH_VALUE) && entry->value != value) continue;
        if ((match & MATCH_KEY) && strncasecmp(entry->key, key, sizeof(entry->key))) continue;
        if ((match & MATCH_NAME) && strncasecmp(entry->name, name, sizeof(entry->name))) continue;
        return entry;
    }
    return 0;
}

// Called for every changed entry: announces the goal it has reached.
void fn_800551B0(PersistentData* self, PersistentEntry* entry)
{
    int i = 0;
    if (!entry) return;
    for (; strcmp(lbl_8039AAD0[i].name, "-1"); i++) {
        if (strcasecmp(lbl_8039AAD0[i].name, entry->name)) continue;
        if (lbl_8039AAD0[i].level == -1) {
            if (PersistentData__TallyDataByNameImpl(self, entry->name) != lbl_8039AAD0[i].value) continue;
            fn_8006D5D8(gWorld, lbl_8039AAD0[i].voiceOver, 2);
            return;
        }
        if (lbl_8039AAD0[i].level != entry->level) {
            if (entry->level != -1) continue;
            if (lbl_8039AAD0[i].kind != 1 && lbl_8039AAD0[i].kind != 2) continue;
        }
        if (entry->value != lbl_8039AAD0[i].value) return;
        gWorld->hud->ShowObjectiveCompleted();
        if (lbl_8039AAD0[i].voiceOver) fn_8006D5D8(gWorld, lbl_8039AAD0[i].voiceOver, 2);
        return;
    }
}

// Sum of all entries with this name.
int PersistentData__TallyDataByNameImpl(PersistentData* self, const char* name)
{
    int sum = 0;
    for (PersistentEntry* entry = fn_80055060(self, name, "", 0, 0, MATCH_NAME); entry;
         entry = fn_80055084(self, name, "", 0, 0, MATCH_NAME, entry))
        sum += entry->value;
    return sum;
}

// Size of the saved data in bytes, rounded up to 16.
int fn_80055364(PersistentData* self)
{
    int size = self->count * sizeof(PersistentEntry) + sizeof(S32);
    return size + (((size ^ 0xF) + 1) & 0xF);
}
}

int PersistentData::GetSaveSize() { return fn_80055364(this); }

// The saved data is the number of entries and the entries.
void PersistentData::SaveState(void* data, int save)
{
    S32* p = (S32*)data;
    if (save) {
        p[0] = count;
        memcpy(p + 1, entries, count * sizeof(PersistentEntry));
    } else {
        int n = p[0];
        count = n;
        memcpy(entries, p + 1, n * sizeof(PersistentEntry));
    }
    PersistentData::GetSaveSize();
}
