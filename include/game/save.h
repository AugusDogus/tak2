#ifndef GAME_SAVE_H
#define GAME_SAVE_H
// The table of remembered values and the save game.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/memory_card.h"

class CActor;
struct Environment;

// One remembered value (name from the script functions PersistentData__*).
struct PersistentEntry {
    char name[0x18];
    char key[0x20];       // 0x18, "" for none
    S32 level;            // 0x38, level id or -1
    S32 value;            // 0x3C
};
SIZE_CHECK(PersistentEntry, 0x40);

// Which fields PersistentData__FindNext compares.
enum PersistentMatch {
    MATCH_NAME = 1,
    MATCH_KEY = 2,
    MATCH_LEVEL = 4,
    MATCH_VALUE = 8
};

// Named values that survive a level change and go into the save game (name from the script functions).
class PersistentData {
public:
    enum { kMaxEntries = 0x140 };

    GP(PersistentEntry) warp;             // the warp destination, 0 once the player is there
    GP(PersistentEntry) lastWarp;         // 0x0004, preselected in the warp dialog; nothing sets it
    S32 count;                            // 0x0008
    PersistentEntry entries[kMaxEntries]; // 0x000C
    // vtable pointer at 0x500C

    PersistentData();                                 // 0x800549D0
    ~PersistentData();                                // 0x80054A0C, not virtual
    virtual int GetSaveSize();                        // slot 0, 0x80055384
    virtual void SaveState(void* data, int save);     // slot 1, 0x800553A4, reads the data back when save is 0
};
SIZE_CHECK(PersistentData, 0x5010);
OFFSET_CHECK(PersistentData, entries, 0xC);

// What happens when a value reaches a goal.
struct PersistentGoal {
    GP(const char) name;
    S32 level;                  // 0x04, -1: the sum over all levels counts
    char unk_08;
    U8 kind;                    // 0x09, 1 and 2 also accept an entry without a level
    char unk_0A[2];
    GP(const char) unk_0C;
    GP(const char) unk_10;
    GP(const char) unk_14;
    S32 value;                  // 0x18
    S32 unk_1C;
    S32 unk_20;
    GP(const char) voiceOver;   // 0x24
};
SIZE_CHECK(PersistentGoal, 0x28);

extern "C" PersistentGoal kPersistentGoals[];   // ends with the name "-1"

// Pickup in a save record (descriptive name).
struct SavedPickup {
    Vec3f pos;
    S32 key;              // 0x0C, CActor::saveKey, -1 once restored
    S32 kind;             // 0x10
    Vec3f scale;          // 0x14
    S32 id;               // 0x20, CPickup::id
    S32 visibilitySet;    // 0x24, CSimple::visibilitySet
    U8 phases;            // 0x28, bit per phase in which it exists
    U8 takes;             // 0x29, CPickup::takes
    char unk_2A[2];
};
SIZE_CHECK(SavedPickup, 0x2C);

// The sections of a save record are padded to 16 bytes.
static inline int Align16(int n) { return n + (((n ^ 0xF) + 1) & 0xF); }

// How the save game treats an actor (SaveGame__GetActorSaveKind), also SavedActor::kind.
enum ActorSaveKind {
    kSavePickup = 0,
    kSaveAvatar = 1,
    kSaveMissile = 2,
    kSaveSimple = 3,
    kSaveGyreCatapult = 4,      // the catapults of Gyre Mountain, not saved
    kSaveNothing = 5
};

// SavedActor::flags
enum SavedActorFlag {
    SAVED_RESTORED = 4,
    SAVED_NON_PROTAGONIST = 8     // CProtagonist::nonProtagonist
};

// Other actor in a save record, followed by dataSize bytes of its own: its settings from the level file, then its state
// (descriptive name).
struct SavedActor {
    S32 key;              // CActor::saveKey
    U32 flags;            // 0x04, SavedActorFlag
    S32 dataSize;         // 0x08
    S32 type;             // 0x0C, actor type id, for a pickup its kind
    U32 kind;             // 0x10
    S32 scriptIds[4];     // 0x14, ts_Thread::source of each thread
    Vec3f pos;            // 0x24
    S32 visibilitySet;    // 0x30, CSimple::visibilitySet
    U16 settingsSize;     // 0x34, bytes of the settings, rounded up to 16
    U16 settingsUsed;     // 0x36, before rounding
    U8 phases;            // 0x38
    char name[0x27];      // 0x39
};
SIZE_CHECK(SavedActor, 0x60);
OFFSET_CHECK(SavedActor, name, 0x39);

// gTime in a save record.
struct SavedClock {
    S32 frame;
    U32 now;
    U32 last;
    U32 delta;
    U32 stepMs;
    U32 prevMs;
    U32 ms;
    F32 dt;               // 0x1C
    F32 prevTime;
    F32 time;
    F32 smoothDt;
    F32 prevSmoothTime;
    F32 smoothTime;
    F32 smoothNew;
    F32 smoothOld;
    S32 steps;            // 0x3C
    unsigned singleStep : 1; // 0x40
};
SIZE_CHECK(SavedClock, 0x44);

// Head of a save record: where its sections are, and what the menus show (descriptive name).
struct SaveRecord {
    enum { kMagic = 0x68 };

    S32 magic;
    S32 level;                // 0x04
    S32 size;                 // 0x08, unpacked
    S32 packedSize;           // 0x0C
    S32 sectionSizes[5];      // 0x10
    S32 worldOffset;          // 0x24, state of the level script
    S32 pickupsOffset;        // 0x28
    S32 actorsOffset;         // 0x2C
    S32 numPickups;           // 0x30
    S32 numActors;            // 0x34
    S32 instancesOffset;      // 0x38, states of the instances in the databases
    S32 clockOffset;          // 0x3C
    S32 levelKey;             // 0x40, level id, 98 or 99 for the two special records
    S32 nextScriptId;         // 0x44
    Vec3f cameraPos;          // 0x48
    S32 used;                 // 0x54
    S32 unk_58;
    U32 packedOffset;         // 0x5C, in SaveFile::data
    S32 phase;                // 0x60
    S32 numCollected;         // 0x64, plants, yorbels or moonstones, by the phase
    F32 musicVolume;          // 0x68
    F32 sfxVolume;            // 0x6C
    F32 health;               // 0x70, fraction
    DateTime date;            // 0x74
    S32 unk_94;
    S32 stereo;               // 0x98
    S32 rumble;               // 0x9C
};
SIZE_CHECK(SaveRecord, 0xA0);
OFFSET_CHECK(SaveRecord, date, 0x74);

// The save file (descriptive name). Only the first 0x11810 bytes go to the card.
struct SaveFile {
    enum { kHeadSize = 0x1F0, kCardSize = 0x11810, kCardDataSize = 0x11800 };

    S32 recordsHash;          // of the first 0x140 bytes of records
    S32 dataHash;             // of the first 0x11800 bytes of data
    S32 unk_08[2];
    SaveRecord records[3];    // 0x10: the level, 98 the persistent data, 99 the checkpoint
    char data[0x1A400];       // 0x1F0, packed records; 99 is at 0x11800
};
SIZE_CHECK(SaveFile, 0x1A5F0);
OFFSET_CHECK(SaveFile, data, 0x1F0);

// Level keys of the special save records.
enum SaveRecordKey {
    SAVE_KEY_PERSISTENT = 98,
    SAVE_KEY_CHECKPOINT = 99
};

// SaveGame::restoreArg, which the restore entry points of the actor scripts receive.
enum RestoreArg {
    kRestoreMissingActors = 1,
    kRestoreCheckpoint = 2,
    kRestoreCard = 4
};

// The save game: builds, reads and writes save records (name from the script functions SaveGame__*).
class SaveGame {
public:
    S32 unk_00;
    S32 level;                    // 0x04
    U32 dataUsed;                 // 0x08, bytes of file->data
    S32 unk_0C;
    U32 numFileNames;             // 0x10
    S32 restoreArg;               // 0x14, RestoreArg
    GP(char) unpacked;            // 0x18, the record being built or read
    GP(char) packed;              // 0x1C
    GP(SaveRecord) record;        // 0x20
    S32 unk_24;
    GP(char) fileName;            // 0x28, one of fileNames
    S32 unk_2C;
    GP(SaveRecord) records;       // 0x30, file->records
    GP(char) data;                // 0x34, file->data
    GP(Environment) environment;  // 0x38
    GP(CActor) foundActor;        // 0x3C, result of SaveGame__FindActor
    GP(SaveFile) file;            // 0x40
    S32 numValidSlots;            // 0x44
    S32 slot;                     // 0x48, chosen save slot; SaveGame__ScanStorageSlots leaves the first valid or a later empty one
    S32 keepPlayer;               // 0x4C, do not restore the avatar, the settings and the volumes
    S32 checkpoint;               // 0x50, working on the checkpoint record: only actors with SAVE_GAME_RESPAWN
    S32 saveLevel;                // 0x54, a save records the current level, otherwise the bookmark is used
    S32 unk_58;
    S32 anyValid;                 // 0x5C
    S32 slotErrors[3];            // 0x60, zero for a valid slot
    char unk_6C[0x40];
    char fileNames[3][0x40];      // 0xAC

    void MarkSlotInvalid(int slot);             // 0x80181DB4
    void SetAnyValid(int valid);                // 0x80181DD8
    void SetSlotError(int slot, int error);     // 0x80181DE0, 0: the slot is valid
};
SIZE_CHECK(SaveGame, 0x16C);
OFFSET_CHECK(SaveGame, records, 0x30);
OFFSET_CHECK(SaveGame, slotErrors, 0x60);
OFFSET_CHECK(SaveGame, fileNames, 0xAC);

enum { kNumSaveSlots = 3 };

extern "C" {
extern GP(MemoryCard) gMemoryCard;
extern const char* kSaveFileNames[kNumSaveSlots];
}

#endif
