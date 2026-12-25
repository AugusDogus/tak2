#ifndef GAME_SAVE_H
#define GAME_SAVE_H
// The table of remembered values, the memory card, and the save game.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"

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

// DateTime::dateOrder, how the date is printed.
enum DateOrder {
    kYearMonthDay = 0,
    kMonthDayYear = 1,
    kDayMonthYear = 2
};

// Date and time of a save.
struct DateTime {
    S32 year;
    S32 month;            // 1 to 12
    S32 day;
    S32 hour;             // 0x0C, 0 to 23
    S32 minute;
    S32 second;
    S32 twelveHours;      // 0x18, print the time with AM or PM
    S32 dateOrder;        // 0x1C, DateOrder
};
SIZE_CHECK(DateTime, 0x20);

// Results of the memory card functions.
enum CardResult {
    CARD_OK = 0,
    CARD_NO_CARD = 1,         // also for unknown errors
    CARD_NO_FILE = 2,         // the save file does not exist
    CARD_BROKEN = 3,          // the card needs formatting
    CARD_NO_SPACE = 4,
    CARD_NO_ENTRY = 5,        // no free directory entry
    CARD_IO_ERROR = 6,
    CARD_DAMAGED_FILE = 7,
    CARD_WRONG_SECTOR_SIZE = 8,
    CARD_WRONG_ENCODING = 9,  // formatted for another region
    CARD_WRONG_DEVICE = 10,   // not a memory card
    CARD_BAD_ARGUMENT = 11,
    CARD_NOT_INITIALISED = 12,
    CARD_READY = 13           // state of a slot after a complete read or write
};

// Interface of a device for save games (name from the matched constructor).
class StorageDevice {
public:
    S32 initialised;
    S32 unk_04;
    U32 version;          // 0x08, must equal the one in the save file; 0xBADBAD until Initialize
    // vtable pointer at 0x0C

    StorageDevice();                                                                    // 0x801AC6E4
    virtual int Initialize(const char* banner, const char* fileName, int version) = 0;  // slot 0
    virtual int MountSlot(int slot) = 0;                                                // slot 1
    virtual int SelectSlot(unsigned int slot) = 0;                                      // slot 2
    virtual int CheckSpaceInSlot(int slot, int size, U32* blocks) = 0;                  // slot 3
    virtual int CheckSpace(int size, U32* blocks) = 0;                                  // slot 4
    virtual int BytesToBlocks(int size) = 0;                                            // slot 5
    virtual int IsSlotEmpty(int slot) = 0;                                              // slot 6
    virtual int IsEmpty() = 0;                                                          // slot 7
    virtual int FormatSlot(int slot) = 0;                                               // slot 8
    virtual int Format() = 0;                                                           // slot 9
    virtual int ReadFileInSlot(int slot, void* data, int size, int unused) = 0;         // slot 10
    virtual int ReadFile(void* data, int size, int unused) = 0;                         // slot 11
    virtual int WriteFileInSlot(int slot, void* data, int size) = 0;                    // slot 12
    virtual int WriteFile(void* data, int size) = 0;                                    // slot 13
    virtual int DeleteFileInSlot(int slot) = 0;                                         // slot 14
    virtual int DeleteFile() = 0;                                                       // slot 15
    virtual DateTime GetCurrentDateTime() = 0;                                          // slot 16
    virtual int SetFileName(const char* fileName) = 0;                                  // slot 17
    virtual char* Alloc(int size) = 0;                                                  // slot 18
    virtual int Free(void* data) = 0;                                                   // slot 19
    virtual int StorageDevice_v20() = 0;                                                // slot 20
    virtual int SetComment(const char* comment) { return 0; }                           // slot 21, 0x801AEC88
    virtual int SetCommentInSlot(int slot, const char* comment) { return 0; }           // slot 22, 0x801AEC90
    virtual int GetFreeSpace(S32* files, S32* blocks) { *files = 0; *blocks = 0; return 0; }                        // slot 23, 0x801AEC98
    virtual int GetFreeSpaceInSlot(int slot, S32* files, S32* blocks) { *files = 0; *blocks = 0; return 0; }        // slot 24, 0x801AECAC
    virtual int GetCapacity(S32* blocks) { *blocks = 0; return 0; }                     // slot 25, 0x801AECC0
    virtual int GetCapacityInSlot(int slot, S32* blocks) { *blocks = 0; return 0; }     // slot 26, 0x801AECD0
    virtual int GetBlockSize() = 0;                                                     // slot 27
    virtual int GetFileBlocks(int slot, int size) = 0;                                  // slot 28
    virtual void StorageDevice_v29() {}                                                 // slot 29, 0x801AECE0
};
SIZE_CHECK(StorageDevice, 0x10);

// Stamp in front of the saved data, repeated at the end of the last block.
struct CardStamp {
    enum { kMagic = 0xABADFADE };

    long long time;       // OSTime of the save
    U32 magic;            // 0x08
    U32 version;          // 0x0C
    S32 unk_10[4];
};
SIZE_CHECK(CardStamp, 0x20);

// First block of the file: banner, icon and comment.
struct CardHeader {
    enum { kMagic = 0xABBEABBE };

    S32 unk_00;
    S32 unk_04;
    U32 sum;              // 0x08, xor of the data words
    U32 magic;            // 0x0C
    U32 count;            // 0x10, number of data words
    S32 unk_14[3];
    U32 data[(0x2000 - 0x20) / 4];

    U32 Sum() {
        U32 x = 0;
        U32* p = data;
        for (U32 i = 0; i < count; i++) x ^= *p++;
        return x;
    }
};
SIZE_CHECK(CardHeader, 0x2000);

// Open file of the CARD library.
struct CardFile {
    S32 chan;
    S32 fileNo;
    S32 offset;
    S32 length;
    U16 block;
    U16 unk_12;
};
SIZE_CHECK(CardFile, 0x14);

// Save file on a GameCube memory card (name from the matched functions). Part of the engine at 0x700, gMemoryCard points to it.
class MemoryCard : public StorageDevice {
public:
    enum { kBlockSize = 0x2000 };

    char text[0x44];      // 0x10, buffer of fileName and banner
    GP(char) workAreas[2];    // 0x54, buffers of the CARD library while a card is mounted, 0xA000 bytes per slot
    S32 slot;             // 0x5C, slot of the functions without a slot argument
    GP(char) banner;      // 0x60, name of the file with banner and icon
    GP(char) fileName;    // 0x64
    GP(char) work;        // 0x68, 0x10000 bytes
    S32 results[2];       // 0x6C, CardResult per slot
    CardFile file;        // 0x74
    char unk_88[0x6C];
    char comment[0x20];   // 0xF4, padded with spaces
    S32 hasComment;       // 0x114

    MemoryCard();                                                                       // 0x801ACCDC
    virtual int Initialize(const char* banner, const char* fileName, int version);      // slot 0, 0x801ACE54
    virtual int MountSlot(int slot);                                                    // slot 1, 0x801AD048
    virtual int SelectSlot(unsigned int slot);                                          // slot 2, 0x801AD02C
    virtual int CheckSpaceInSlot(int slot, int size, U32* blocks);                      // slot 3, 0x801AD11C
    virtual int CheckSpace(int size, U32* blocks);                                      // slot 4, 0x801AD24C
    virtual int BytesToBlocks(int size) { return (U32)(size + kBlockSize - 1) / kBlockSize; }   // slot 5, 0x801AECE4
    virtual int IsSlotEmpty(int slot);                                                  // slot 6, 0x801AD290
    virtual int IsEmpty();                                                              // slot 7, 0x801AD2BC
    virtual int FormatSlot(int slot);                                                   // slot 8, 0x801AD2F4
    virtual int Format();                                                               // slot 9, 0x801AD34C
    virtual int ReadFileInSlot(int slot, void* data, int size, int unused);             // slot 10, 0x801AD384
    virtual int ReadFile(void* data, int size, int unused);                             // slot 11, 0x801AD718
    virtual int WriteFileInSlot(int slot, void* data, int size);                        // slot 12, 0x801AD764
    virtual int WriteFile(void* data, int size);                                        // slot 13, 0x801AD974
    virtual int DeleteFileInSlot(int slot);                                             // slot 14, 0x801AD9B8
    virtual int DeleteFile();                                                           // slot 15, 0x801ADA0C
    virtual DateTime GetCurrentDateTime();                                              // slot 16, 0x801ACD7C
    virtual int SetFileName(const char* fileName);                                      // slot 17, 0x801ACEE0
    virtual char* Alloc(int size);                                                      // slot 18, 0x801ACF34
    virtual int Free(void* data);                                                       // slot 19, 0x801AD004
    virtual int StorageDevice_v20() { return 0; }                                       // slot 20, 0x801AECF0
    virtual int SetComment(const char* comment);                                        // slot 21, 0x801ADD8C
    virtual int SetCommentInSlot(int slot, const char* comment);                        // slot 22, 0x801ADDC8
    virtual int GetFreeSpace(S32* files, S32* blocks) { return GetFreeSpaceInSlot(slot, files, blocks); }   // slot 23, 0x801AECF8
    virtual int GetFreeSpaceInSlot(int slot, S32* files, S32* blocks);                  // slot 24, 0x801AE010
    virtual int GetCapacity(S32* blocks) { return GetCapacityInSlot(slot, blocks); }    // slot 25, 0x801AED3C
    virtual int GetCapacityInSlot(int slot, S32* blocks);                               // slot 26, 0x801AE09C
    virtual int GetBlockSize() { return kBlockSize; }                                   // slot 27, 0x801AED78
    // Blocks of a save file with size bytes of data: one more for the CardHeader.
    virtual int GetFileBlocks(int slot, int size) { return GetBlocksForPayload(size) + 1; }     // slot 28, 0x801AED80
    // Blocks of the data, rounded up to 8 bytes, with a CardStamp before and after it.
    int GetBlocksForPayload(int size) { return BytesToBlocks(((size + 7) & ~7) + 2 * sizeof(CardStamp)); }  // 0x801AEDA8
};
SIZE_CHECK(MemoryCard, 0x118);
OFFSET_CHECK(MemoryCard, workAreas, 0x54);
OFFSET_CHECK(MemoryCard, slot, 0x5C);
OFFSET_CHECK(MemoryCard, file, 0x74);
OFFSET_CHECK(MemoryCard, comment, 0xF4);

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
    S32 type;             // 0x0C, actor type id
    U32 kind;             // 0x10
    S32 anims[4];         // 0x14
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
    S32 section3Offset;       // 0x38
    S32 clockOffset;          // 0x3C
    S32 levelKey;             // 0x40, level id, 98 or 99 for the two special records
    S32 nextScriptId;         // 0x44
    Vec3f cameraPos;          // 0x48
    S32 used;                 // 0x54
    S32 unk_58;
    U32 packedOffset;         // 0x5C, in SaveFile::data
    S32 phase;                // 0x60
    S32 numCollected;         // 0x64, of the plants, animals or minerals of the phase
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
    S32 slot;                     // 0x48, last valid or chosen save slot
    S32 keepPlayer;               // 0x4C, do not restore the avatar, the settings and the volumes
    S32 checkpoint;               // 0x50, working on the checkpoint record: only actors with the reset flag
    S32 saveLevel;                // 0x54, a save records the current level, otherwise the bookmark is used
    S32 unk_58;
    S32 anyValid;                 // 0x5C
    S32 slotErrors[3];            // 0x60, zero for a valid slot
    char unk_6C[0x40];
    char fileNames[3][0x40];      // 0xAC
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
