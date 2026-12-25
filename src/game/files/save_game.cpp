// The save game: its buffers, building the three save records, writing them to the memory card, and applying them to a level.
#define OWNS_80070A14
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/save.h"
#include "game/script.h"
#include "game/world.h"

extern "C" {
void fn_80070A14(CWorld* world);
int fn_80070F98(SaveGame* self);
void SaveGame__AllocFile(SaveGame* self);
void SaveGame__FreeUnpacked(SaveGame* self);
int SaveGame__LayoutRecord(SaveGame* self);
int SaveGame__GetRecordIndex(SaveGame* self, int levelKey);
void SaveGame__SetLevel(SaveGame* self, int level);
void SaveGame__SetHealth(SaveGame* self, float health);
void SaveGame__SetNumCollected(SaveGame* self, int count);
void SaveGame__CopySharedDataToRecords(SaveGame* self, DateTime* date);
void SaveGame__AllocUnpacked(SaveGame* self, int size);
void SaveGame__SerializePersistentData(SaveGame* self, int save);
void SaveGame__BuildRecord(SaveGame* self);
int SaveGame__VerifySmallBlockHash(SaveGame* self, SaveFile* file, SaveRecord* records);
int SaveGame__VerifyDataHash(SaveGame* self, SaveFile* file, char* data);
int SaveGame__ReadRecordsFromCard(SaveGame* self);
int SaveGame__ReadDataFromCard(SaveGame* self);
void SaveGame__ApplyRecord(SaveGame* self);
int SaveGame__GetPickupsSize(SaveGame* self);
int SaveGame__GetActorsSize(SaveGame* self);
void SaveGame__SaveActors(SaveGame* self, SavedPickup* pickups, SavedActor* actors);
void SaveGame__RestoreActors(SaveGame* self, SavedPickup* pickups, SavedActor* actors);
void SaveGame__DeleteUnsavedActors(SaveGame* self);
void SaveGame__CreateMissingActors(SaveGame* self, U32 stateMask);
void SaveGame__PackRecord(SaveGame* self, int levelKey);
}

// Values of SaveGame::unk_14, which the restore entry points of the actor scripts receive.
enum {
    kRestoreMissingActors = 1,
    kRestoreCheckpoint = 2,
    kRestoreCard = 4
};

static inline int Align16(int n) { return n + (((n ^ 0xF) + 1) & 0xF); }

// A pointer, not the member itself, so that the calls stay virtual.
static inline PersistentData* GetPersistentData(CGameMgr* game)
{
    PersistentData* data = &game->persistentData;
    return data;
}

// Constructor.
extern "C" SaveGame* SaveGame__ctor(SaveGame* self)
{
    SaveGame__SetAnyValid(self, 0);
    for (int i = 0; i <= 2; i++) SaveGame__MarkSlotInvalid(self, i);
    self->slot = 0;
    self->record = 0;
    self->unpacked = 0;
    self->unk_24 = 0;
    self->fileName = 0;
    self->numFileNames = 0;
    self->level = -1;
    self->unk_4C = 0;
    self->checkpoint = 0;
    self->unk_14 = 0;
    self->dataUsed = fn_80070F98(self);
    self->environment = 0;
    self->numValidSlots = -1;
    self->saveLevel = 1;
    SaveGame__AllocFile(self);
    AnimScript__SetSaveExclusionTest((void*)SaveGame__IsActorNotRestored);
    return self;
}

// Forgets all records, for a new game.
extern "C" void SaveGame__Reset(SaveGame* self)
{
    self->level = -1;
    self->saveLevel = 1;
    self->record = 0;
    self->unpacked = 0;
    self->unk_24 = 0;
    self->unk_4C = 0;
    self->checkpoint = 0;
    self->dataUsed = fn_80070F98(self);
    self->numValidSlots = -1;
    memset(self->file, 0, 0x10);
    memset(self->records, 0, sizeof(self->file->records));
    memset(self->data, 0, sizeof(self->file->data));
}

extern "C" void SaveGame__EnableSaveLevel(SaveGame* self) { self->saveLevel = 1; }

// Offset of the first packed record in SaveFile::data.
extern "C" int fn_80070F98(SaveGame* self) { return 0; }

// Allocates the save file.
extern "C" void SaveGame__AllocFile(SaveGame* self)
{
    SaveFile* file = (SaveFile*)gMemoryCard->Alloc(sizeof(SaveFile));
    self->records = file->records;
    self->file = file;
    self->data = file->data;
}

// Frees the unpacked record.
extern "C" void SaveGame__FreeUnpacked(SaveGame* self)
{
    if (self->unpacked) {
        gMemoryCard->Free(self->unpacked);
        self->unpacked = 0;
    }
    if (self->record) self->record = 0;
    if (self->packed) self->packed = 0;
    self->unk_24 = 0;
}

// Computes the sizes and offsets of the five sections of the current record, returns the size of all.
extern "C" int SaveGame__LayoutRecord(SaveGame* self)
{
    int start = 0;
    self->record->sectionSizes[0] = gWorld->GetSaveSize();
    self->record->worldOffset = start;
    self->record->sectionSizes[1] = SaveGame__GetPickupsSize(self);
    self->record->pickupsOffset = self->record->worldOffset + self->record->sectionSizes[0];
    self->record->sectionSizes[2] = SaveGame__GetActorsSize(self);
    self->record->actorsOffset = self->record->pickupsOffset + self->record->sectionSizes[1];
    self->record->sectionSizes[3] = Database__GetInstanceStateSize();
    self->record->section3Offset = self->record->sectionSizes[2] + self->record->actorsOffset;
    self->record->sectionSizes[4] = Align16(sizeof(SavedClock));
    self->record->clockOffset = self->record->sectionSizes[3] + self->record->section3Offset;
    return self->record->sectionSizes[0] + self->record->sectionSizes[1] + self->record->sectionSizes[2]
         + self->record->sectionSizes[3] + self->record->sectionSizes[4];
}

// Index of the record for a level id or a SaveRecordKey.
extern "C" int SaveGame__GetRecordIndex(SaveGame* self, int levelKey)
{
    if (levelKey == SAVE_KEY_CHECKPOINT) return 2;
    return levelKey == SAVE_KEY_PERSISTENT;
}

// The next four write a value into the heads of all three records.
extern "C" void SaveGame__SetLevel(SaveGame* self, int level)
{
    SaveRecord* records = self->records;
    for (int i = 2; i >= 0; i--) records[i].level = level;
    self->level = level;
}

extern "C" void SaveGame__SetHealth(SaveGame* self, float health)
{
    SaveRecord* records = self->records;
    for (int i = 2; i >= 0; i--) records[i].health = health;
}

extern "C" void SaveGame__SetNumCollected(SaveGame* self, int count)
{
    SaveRecord* records = self->records;
    for (int i = 2; i >= 0; i--) records[i].numCollected = count;
}

extern "C" void SaveGame__CopySharedDataToRecords(SaveGame* self, DateTime* date)
{
    SaveRecord* records = self->records;
    for (int i = 0; i <= 2; i++) records[i].date = *date;
}

// Allocates the unpacked record.
extern "C" void SaveGame__AllocUnpacked(SaveGame* self, int size)
{
    SaveGame__GetRecordIndex(self, gRequestedLevel[0]);
    self->unpacked = gMemoryCard->Alloc(size);
    self->packed = self->data;
    if (size) {
        self->record->size = size;
        memset(self->unpacked, 0, size);
    }
}

// Saves the persistent data in their record, or reads them back when save is 0.
extern "C" void SaveGame__SerializePersistentData(SaveGame* self, int save)
{
    LevelRequest* request = &lbl_803C64B4;
    SaveRecord* oldRecord = self->record;
    int oldLevel = request->level;
    char* oldUnpacked = self->unpacked;
    request->level = SAVE_KEY_PERSISTENT;
    self->record = &self->records[1];
    self->record->levelKey = request->level;
    if (save) {
        self->record->size = GetPersistentData(gGame)->GetSaveSize();
        self->unpacked = gMemoryCard->Alloc(self->record->size);
        GetPersistentData(gGame)->SaveState(self->unpacked, save);
        SaveGame__PackRecord(self, request->level);
    } else {
        self->unpacked = gMemoryCard->Alloc(self->record->size);
        self->unpacked = Compress__UnpackBlock(self->data + self->record->packedOffset, self->unpacked);
        GetPersistentData(gGame)->SaveState(self->unpacked, 0);
    }
    if (!save) CWorld__ResetVoiceOverCounts((char*)(CWorld*)gWorld, 0x300);
    gMemoryCard->Free(self->unpacked);
    gRequestedLevel[0] = oldLevel;
    self->unpacked = oldUnpacked;
    self->record = oldRecord;
}

// Fills the current record with the state of the level and packs it.
extern "C" void SaveGame__BuildRecord(SaveGame* self)
{
    LoadIdleCallback();
    gWorld->SaveState(self->unpacked + self->record->worldOffset, 1);
    LoadIdleCallback();
    self->record->magic = SaveRecord::kMagic;
    SaveGame__SaveActors(self, (SavedPickup*)(self->unpacked + self->record->pickupsOffset),
                (SavedActor*)(self->unpacked + self->record->actorsOffset));
    Database__CopyInstanceStates(self->unpacked + self->record->section3Offset, 1);
    self->record->levelKey = gRequestedLevel[0];
    self->record->nextScriptId = gScriptSystem.next;
    LoadIdleCallback();
    SavedClock* clock = (SavedClock*)(self->unpacked + self->record->clockOffset);
    Clock* time = &gTime;
    clock->frame = time->frame;
    clock->now = time->now;
    clock->last = time->last;
    clock->delta = time->delta;
    clock->stepMs = time->stepMs;
    clock->prevMs = time->prevMs;
    clock->ms = time->ms;
    clock->dt = time->dt;
    clock->prevTime = time->prevTime;
    clock->time = time->time;
    clock->smoothDt = time->smoothDt;
    clock->prevSmoothTime = time->prevSmoothTime;
    clock->smoothTime = time->smoothTime;
    clock->smoothNew = time->smoothNew;
    clock->smoothOld = time->smoothOld;
    clock->steps = time->steps;
    clock->singleStep = time->singleStep;
    LoadIdleCallback();
    CAvatar* player = gWorld->GetPlayer(0);
    FollowCamera* camera = (FollowCamera*)CameraList__Find(&player->camera->stack, kFollowCam);
    self->record->cameraPos = camera->eye;
    int phase = CPersistentData__GetInt((char*)&gGame->persistentData, "phase");
    self->record->phase = phase;
    switch (phase) {
    case 0:
        SaveGame__SetNumCollected(self, PersistentData__TallyDataByNameImpl(&gGame->persistentData, "plant"));
        break;
    case 1:
        SaveGame__SetNumCollected(self, PersistentData__TallyDataByNameImpl(&gGame->persistentData, "yorbel"));
        break;
    case 2:
        SaveGame__SetNumCollected(self, PersistentData__TallyDataByNameImpl(&gGame->persistentData, "moonstone"));
        break;
    }
    DateTime date = gMemoryCard->GetCurrentDateTime();
    SaveGame__CopySharedDataToRecords(self, &date);
    GameSetup* setup = &gGame->setup;
    self->record->stereo = setup->stereo;
    self->record->rumble = setup->rumble[0];
    self->record->musicVolume = setup->musicVolume;
    self->record->sfxVolume = setup->sfxVolume;
    LoadIdleCallback();
    SaveGame__PackRecord(self, gRequestedLevel[0]);
    LoadIdleCallback();
}

// Saves the checkpoint record.
extern "C" void SaveGame__SaveCheckpoint(SaveGame* self, Environment* environment)
{
    self->environment = environment;
    SaveGame__FreeUnpacked(self);
    LevelRequest* request = &lbl_803C64B4;
    int old4C = self->unk_4C;
    int oldCheckpoint = self->checkpoint;
    int oldLevel = request->level;
    request->level = SAVE_KEY_CHECKPOINT;
    self->unk_4C = 0;
    self->checkpoint = 1;
    self->record = &self->records[2];
    SaveGame__AllocUnpacked(self, SaveGame__LayoutRecord(self));
    SaveGame__BuildRecord(self);
    self->unk_4C = old4C;
    self->checkpoint = oldCheckpoint;
    request->level = oldLevel;
    SaveGame__FreeUnpacked(self);
}

// Applies the checkpoint record.
extern "C" void SaveGame__RestoreForReset(SaveGame* self)
{
    LevelRequest* request = &lbl_803C64B4;
    int oldLevel = request->level;
    int off = 0;
    request->level = SAVE_KEY_CHECKPOINT;
    self->unk_4C = off;
    self->checkpoint = 1;
    self->unk_14 = kRestoreCheckpoint;
    SaveGame__ApplyRecord(self);
    self->checkpoint = off;
    request->level = oldLevel;
}

// Creates the actors of the checkpoint record that are gone, and removes those that are never saved.
extern "C" void SaveGame__RespawnActors(SaveGame* self)
{
    int on = 1;
    int off = 0;
    ActorList__DeleteDying(&gActorMgr->all);
    LevelRequest* request = &lbl_803C64B4;
    int oldLevel = request->level;
    request->level = SAVE_KEY_CHECKPOINT;
    SaveRecord* record = self->records;
    SaveGame__FreeUnpacked(self);
    int index = SaveGame__GetRecordIndex(self, request->level);
    self->unk_4C = on;
    self->checkpoint = off;
    record += index;
    self->record = record;
    SaveGame__AllocUnpacked(self, record->size);
    Compress__GetUnpackedSize(self->packed + self->record->packedOffset);
    self->unpacked = Compress__UnpackBlock(self->packed + self->record->packedOffset, self->unpacked);
    self->unk_14 = kRestoreMissingActors;
    SaveGame__CreateMissingActors(self, SAVE_GAME_RESPAWN);
    SaveGame__DeleteUnsavedActors(self);
    self->unk_4C = off;
    SaveGame__FreeUnpacked(self);
    ActorList__DeleteDying(&gActorMgr->all);
    request->level = oldLevel;
}

// Bookmark: saves the running level in its record without writing the card. Later saves can use it when saveLevel is 0.
extern "C" void SaveGame__SaveBookmark(SaveGame* self)
{
    SaveGame__FreeUnpacked(self);
    LevelRequest* request = &lbl_803C64B4;
    int index = SaveGame__GetRecordIndex(self, request->level);
    if (index != -1) {
        self->record = &self->records[index];
        SaveGame__SetLevel(self, request->level);
        CAvatar* player = gWorld->GetPlayer(0);
        SaveGame__SetHealth(self, player->health / player->maxHealth);
        self->unk_4C = 1;
        SaveGame__AllocUnpacked(self, SaveGame__LayoutRecord(self));
        SaveGame__BuildRecord(self);
    }
    SaveGame__FreeUnpacked(self);
}

// Drops the unpacked record, and the request to apply a record when the level has loaded.
extern "C" void SaveGame__CancelRestore(SaveGame* self)
{
    SaveGame__FreeUnpacked(self);
    lbl_803C64B4.restore = 0;
}

// Writes the save file to the card, with new records of the level and the persistent data if saveLevel is set.
// Returns a CardResult.
extern "C" int SaveGame__WriteToCard(SaveGame* self)
{
    SaveGame__FreeUnpacked(self);
    LevelRequest* request = &lbl_803C64B4;
    int index = SaveGame__GetRecordIndex(self, request->level);
    self->record = &self->records[index];
    if (self->checkpoint == 0) SaveGame__SetLevel(self, request->level);
    CAvatar* player = gWorld->GetPlayer(0);
    if (self->saveLevel) {
        float deathDelay = player->deathDelay;
        player->deathDelay = 0.0f;
        SaveGame__SetHealth(self, player->health / player->maxHealth);
        SaveGame__AllocUnpacked(self, SaveGame__LayoutRecord(self));
        SaveGame__BuildRecord(self);
        SaveGame__SerializePersistentData(self, 1);
        player->deathDelay = deathDelay;
    } else
        self->packed = self->data;
    self->file->recordsHash = Hash__Buffer32(self->records, 2 * sizeof(SaveRecord), 0);
    self->file->dataHash = Hash__Buffer32(self->data, SaveFile::kCardDataSize, 0);
    int error = gMemoryCard->SetFileName(self->fileName);
    if (error) return error;
    error = gMemoryCard->MountSlot(0);
    gMemoryCard->SelectSlot(0);
    if (error == 0) {
        char comment[0x40];
        sprintf(comment, "%d. %s", self->slot + 1, (const char*)gLevels[gRequestedLevel[0]].title);
        error = gMemoryCard->SetComment(comment);
        if (error == 0) error = gMemoryCard->WriteFile(self->file, SaveFile::kCardSize);
    }
    SaveGame__FreeUnpacked(self);
    return error;
}

// Reads the save file from the card, selects its level and reads the persistent data back. Returns a CardResult.
extern "C" int SaveGame__LoadFromCard(SaveGame* self)
{
    SaveGame__FreeUnpacked(self);
    int error = SaveGame__ReadRecordsFromCard(self);
    if (!error) {
        gRequestedLevel[0] = self->record->levelKey;
        error = SaveGame__ReadDataFromCard(self);
        if (!error) SaveGame__SerializePersistentData(self, 0);
    }
    SaveGame__FreeUnpacked(self);
    return error;
}

// Checks the records of the file on the card. Returns a CardResult.
extern "C" int SaveGame__CheckCardFile(SaveGame* self)
{
    SaveRecord checkpoint;
    int index = SaveGame__GetRecordIndex(self, SAVE_KEY_CHECKPOINT);
    int valid = 1;
    checkpoint = self->records[index];
    int error = gMemoryCard->SetFileName(self->fileName);
    if (error) return error;
    error = gMemoryCard->MountSlot(0);
    gMemoryCard->SelectSlot(0);
    if (error) return error;
    SaveFile* head = (SaveFile*)gMemoryCard->Alloc(SaveFile::kHeadSize);
    error = gMemoryCard->ReadFile(head, SaveFile::kHeadSize, 0);
    self->records[index] = checkpoint;
    if (error == 0) valid = SaveGame__VerifySmallBlockHash(self, head, head->records);
    gMemoryCard->Free(head);
    if (!valid) error = CARD_DAMAGED_FILE;
    return error;
}

// Whether the hash of the first two records is right.
extern "C" int SaveGame__VerifySmallBlockHash(SaveGame* self, SaveFile* file, SaveRecord* records)
{
    return file->recordsHash == Hash__Buffer32(records, 2 * sizeof(SaveRecord), 0);
}

// Whether the hash of the packed records is right.
extern "C" int SaveGame__VerifyDataHash(SaveGame* self, SaveFile* file, char* data)
{
    return file->dataHash == Hash__Buffer32(data, SaveFile::kCardDataSize, 0);
}

// Reads the records from the card, all but that of the checkpoint, and selects the one of the saved level.
// Returns a CardResult.
extern "C" int SaveGame__ReadRecordsFromCard(SaveGame* self)
{
    SaveRecord* records = self->records;
    SaveFile* file = self->file;
    int index = SaveGame__GetRecordIndex(self, SAVE_KEY_CHECKPOINT);
    SaveRecord checkpoint = records[index];
    int error = gMemoryCard->SetFileName(self->fileName);
    if (error) return error;
    gMemoryCard->MountSlot(0);
    gMemoryCard->SelectSlot(0);
    error = gMemoryCard->ReadFile(file, SaveFile::kHeadSize, 0);
    if (error) return error;
    records[index] = checkpoint;
    if (!SaveGame__VerifySmallBlockHash(self, file, records)) return CARD_DAMAGED_FILE;
    index = SaveGame__GetRecordIndex(self, records->level);
    self->dataUsed = fn_80070F98(self);
    SaveRecord* record = records;
    for (int i = 0; i < 3; i++, record++) {
        if (record->used && record->levelKey != SAVE_KEY_CHECKPOINT) self->dataUsed += Align16(record->packedSize);
    }
    self->record = &records[index];
    return error;
}

// Reads the whole save file and unpacks the current record. Returns a CardResult.
extern "C" int SaveGame__ReadDataFromCard(SaveGame* self)
{
    SaveGame__AllocUnpacked(self, self->record->size);
    int error = gMemoryCard->SetFileName(self->fileName);
    if (error) return error;
    gMemoryCard->MountSlot(0);
    gMemoryCard->SelectSlot(0);
    error = gMemoryCard->ReadFile(self->file, SaveFile::kCardSize, 1);
    if (error) return error;
    if (SaveGame__VerifySmallBlockHash(self, self->file, self->records) && SaveGame__VerifyDataHash(self, self->file, self->data)) {
        self->unpacked = Compress__UnpackBlock(self->packed + self->record->packedOffset, self->unpacked);
        self->unk_14 = kRestoreCard;
        return CARD_OK;
    }
    return CARD_DAMAGED_FILE;
}

// Applies the record of the requested level: actors, level script, clock, camera, settings and volumes.
extern "C" void SaveGame__ApplyRecord(SaveGame* self)
{
    SaveRecord* record = self->records;
    SaveGame__FreeUnpacked(self);
    int index = SaveGame__GetRecordIndex(self, gRequestedLevel[0]);
    record += index;
    self->record = record;
    SaveGame__AllocUnpacked(self, record->size);
    self->unpacked = Compress__UnpackBlock(self->packed + self->record->packedOffset, self->unpacked);
    if (self->checkpoint) SaveGame__CreateMissingActors(self, SAVE_GAME_RESPAWN);
    else SaveGame__CreateMissingActors(self, SAVE_GAME_STATE);
    SaveGame__RestoreActors(self, (SavedPickup*)(self->unpacked + self->record->pickupsOffset),
                (SavedActor*)(self->unpacked + self->record->actorsOffset));
    gWorld->SaveState(self->unpacked + self->record->worldOffset, 0);
    Database__CopyInstanceStates(self->unpacked + self->record->section3Offset, 0);
    SavedClock* clock = (SavedClock*)(self->unpacked + self->record->clockOffset);
    Clock* time = &gTime;
    time->frame = clock->frame;
    time->now = clock->now;
    time->last = clock->last;
    time->delta = clock->delta;
    time->stepMs = clock->stepMs;
    time->prevMs = clock->prevMs;
    time->ms = clock->ms;
    time->dt = clock->dt;
    time->prevTime = clock->prevTime;
    time->time = clock->time;
    time->smoothDt = clock->smoothDt;
    time->prevSmoothTime = clock->prevSmoothTime;
    time->smoothTime = clock->smoothTime;
    time->smoothNew = clock->smoothNew;
    time->smoothOld = clock->smoothOld;
    time->steps = clock->steps;
    time->singleStep = clock->singleStep;
    CCameraMgr* cameras = gWorld->GetPlayer(0)->camera;
    CameraStack* stack = &cameras->stack;
    CCameraMgr__SetBlendTime(cameras, 0.001f);
    ((FollowCamera*)CameraList__Find(stack, kFollowCam))->eye = self->record->cameraPos;
    if (stack->SetCurrent(kFollowCam)) cameras->BlendFromHere();
    FollowCamera__Reset((FollowCamera*)CameraList__Find(stack, kFollowCam));
    CCameraMgr__Update(cameras);
    CCameraMgr__SetBlendTime(cameras, 0.5f);
    if (self->unk_4C == 0) fn_80070A14(gWorld);
    IdGenerator__SetNext((char*)&gScriptSystem, self->record->nextScriptId);
    if (self->unk_4C == 0 && self->checkpoint == 0) {
        GameSetup* setup = &gGame->setup;
        CInputMgr* input = gInput;
        setup->stereo = self->record->stereo;
        setup->rumble[0] = self->record->rumble;
        setup->sfxVolume = self->record->sfxVolume;
        setup->musicVolume = self->record->musicVolume;
        if (input->HasDevice(0)) gInput->GetPlayerDevice(0)->rumbleOn = self->record->rumble;
        Audio__SetMasterSfxVolume(gSound, self->record->sfxVolume);
        Audio__SetMasterMusicVolume(gSound, self->record->musicVolume);
        CSoundMgr* sound = gSound;
        Audio__SetMasterDialogVolume(sound, Audio__GetMasterSfxVolume(sound));
    }
    self->unk_4C = 0;
    SaveGame__FreeUnpacked(self);
    ActorList__DeleteDying(&gActorMgr->all);
    int i = 0;      // a for loop would read gWorld less often
    if (i < (int)gWorld->setup->numPlayers) do {
        CAvatar* player = gWorld->GetPlayer(i);
        int playerIndex = player->playerIndex;
        CEventDispatcher__SendToAll(&gEvents, 0xC0039, &playerIndex, player);
    } while (++i < (int)gWorld->setup->numPlayers);
}
