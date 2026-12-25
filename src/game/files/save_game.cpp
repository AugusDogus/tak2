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
void fn_80070FA0(SaveGame* self);
void fn_80071000(SaveGame* self);
int fn_80071088(SaveGame* self);
int fn_80071190(SaveGame* self, int levelKey);
void fn_800711AC(SaveGame* self, int level);
void fn_800711D0(SaveGame* self, float health);
void fn_800711F0(SaveGame* self, int count);
void SaveGame__CopySharedDataToRecords(SaveGame* self, DateTime* date);
void fn_80071290(SaveGame* self, int size);
void fn_80071314(SaveGame* self, int save);
void fn_800714AC(SaveGame* self);
int SaveGame__VerifySmallBlockHash(SaveGame* self, SaveFile* file, SaveRecord* records);
int fn_80071F68(SaveGame* self, SaveFile* file, char* data);
int fn_80071FB4(SaveGame* self);
int fn_8007220C(SaveGame* self);
void fn_8007233C(SaveGame* self);
int fn_80072790(SaveGame* self);
int fn_80072840(SaveGame* self);
void fn_800729BC(SaveGame* self, SavedPickup* pickups, SavedActor* actors);
void fn_80072F18(SaveGame* self, SavedPickup* pickups, SavedActor* actors);
void fn_8007323C(SaveGame* self);
void fn_800732C8(SaveGame* self, U32 stateMask);
void fn_80073B24(SaveGame* self, int levelKey);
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
extern "C" SaveGame* fn_80070E4C(SaveGame* self)
{
    fn_80181DD8(self, 0);
    for (int i = 0; i <= 2; i++) fn_80181DB4(self, i);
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
    fn_80070FA0(self);
    fn_802A5DD0((void*)fn_800742D0);
    return self;
}

// Forgets all records, for a new game.
extern "C" void fn_80070EFC(SaveGame* self)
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

extern "C" void fn_80070F8C(SaveGame* self) { self->saveLevel = 1; }

// Offset of the first packed record in SaveFile::data.
extern "C" int fn_80070F98(SaveGame* self) { return 0; }

// Allocates the save file.
extern "C" void fn_80070FA0(SaveGame* self)
{
    SaveFile* file = (SaveFile*)gGfx->Alloc(sizeof(SaveFile));
    self->records = file->records;
    self->file = file;
    self->data = file->data;
}

// Frees the unpacked record.
extern "C" void fn_80071000(SaveGame* self)
{
    if (self->unpacked) {
        gGfx->Free(self->unpacked);
        self->unpacked = 0;
    }
    if (self->record) self->record = 0;
    if (self->packed) self->packed = 0;
    self->unk_24 = 0;
}

// Computes the sizes and offsets of the five sections of the current record, returns the size of all.
extern "C" int fn_80071088(SaveGame* self)
{
    int start = 0;
    self->record->sectionSizes[0] = gWorld->GetSaveSize();
    self->record->worldOffset = start;
    self->record->sectionSizes[1] = fn_80072790(self);
    self->record->pickupsOffset = self->record->worldOffset + self->record->sectionSizes[0];
    self->record->sectionSizes[2] = fn_80072840(self);
    self->record->actorsOffset = self->record->pickupsOffset + self->record->sectionSizes[1];
    self->record->sectionSizes[3] = fn_80275BA0();
    self->record->section3Offset = self->record->sectionSizes[2] + self->record->actorsOffset;
    self->record->sectionSizes[4] = Align16(sizeof(SavedClock));
    self->record->clockOffset = self->record->sectionSizes[3] + self->record->section3Offset;
    return self->record->sectionSizes[0] + self->record->sectionSizes[1] + self->record->sectionSizes[2]
         + self->record->sectionSizes[3] + self->record->sectionSizes[4];
}

// Index of the record for a level id or a SaveRecordKey.
extern "C" int fn_80071190(SaveGame* self, int levelKey)
{
    if (levelKey == SAVE_KEY_CHECKPOINT) return 2;
    return levelKey == SAVE_KEY_PERSISTENT;
}

// The next four write a value into the heads of all three records.
extern "C" void fn_800711AC(SaveGame* self, int level)
{
    SaveRecord* records = self->records;
    for (int i = 2; i >= 0; i--) records[i].level = level;
    self->level = level;
}

extern "C" void fn_800711D0(SaveGame* self, float health)
{
    SaveRecord* records = self->records;
    for (int i = 2; i >= 0; i--) records[i].health = health;
}

extern "C" void fn_800711F0(SaveGame* self, int count)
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
extern "C" void fn_80071290(SaveGame* self, int size)
{
    fn_80071190(self, gRequestedLevel[0]);
    self->unpacked = gGfx->Alloc(size);
    self->packed = self->data;
    if (size) {
        self->record->size = size;
        memset(self->unpacked, 0, size);
    }
}

// Saves the persistent data in their record, or reads them back when save is 0.
extern "C" void fn_80071314(SaveGame* self, int save)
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
        self->unpacked = gGfx->Alloc(self->record->size);
        GetPersistentData(gGame)->SaveState(self->unpacked, save);
        fn_80073B24(self, request->level);
    } else {
        self->unpacked = gGfx->Alloc(self->record->size);
        self->unpacked = fn_801CF2D0(self->data + self->record->packedOffset, self->unpacked);
        GetPersistentData(gGame)->SaveState(self->unpacked, 0);
    }
    if (!save) fn_8006D858((char*)(CWorld*)gWorld, 0x300);
    gGfx->Free(self->unpacked);
    gRequestedLevel[0] = oldLevel;
    self->unpacked = oldUnpacked;
    self->record = oldRecord;
}

// Fills the current record with the state of the level and packs it.
extern "C" void fn_800714AC(SaveGame* self)
{
    LoadIdleCallback();
    gWorld->SaveState(self->unpacked + self->record->worldOffset, 1);
    LoadIdleCallback();
    self->record->magic = SaveRecord::kMagic;
    fn_800729BC(self, (SavedPickup*)(self->unpacked + self->record->pickupsOffset),
                (SavedActor*)(self->unpacked + self->record->actorsOffset));
    fn_80275C04(self->unpacked + self->record->section3Offset, 1);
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
    FollowCamera* camera = (FollowCamera*)CameraList_Find(&player->camera->stack, kFollowCam);
    self->record->cameraPos = camera->eye;
    int phase = CPersistentData_GetInt((char*)&gGame->persistentData, "phase");
    self->record->phase = phase;
    switch (phase) {
    case 0:
        fn_800711F0(self, PersistentData__TallyDataByNameImpl(&gGame->persistentData, "plant"));
        break;
    case 1:
        fn_800711F0(self, PersistentData__TallyDataByNameImpl(&gGame->persistentData, "yorbel"));
        break;
    case 2:
        fn_800711F0(self, PersistentData__TallyDataByNameImpl(&gGame->persistentData, "moonstone"));
        break;
    }
    DateTime date = gGfx->GetCurrentDateTime();
    SaveGame__CopySharedDataToRecords(self, &date);
    GameSetup* setup = &gGame->setup;
    self->record->stereo = setup->stereo;
    self->record->rumble = setup->rumble[0];
    self->record->musicVolume = setup->musicVolume;
    self->record->sfxVolume = setup->sfxVolume;
    LoadIdleCallback();
    fn_80073B24(self, gRequestedLevel[0]);
    LoadIdleCallback();
}

// Saves the checkpoint record.
extern "C" void fn_8007177C(SaveGame* self, Environment* environment)
{
    self->environment = environment;
    fn_80071000(self);
    LevelRequest* request = &lbl_803C64B4;
    int old4C = self->unk_4C;
    int oldCheckpoint = self->checkpoint;
    int oldLevel = request->level;
    request->level = SAVE_KEY_CHECKPOINT;
    self->unk_4C = 0;
    self->checkpoint = 1;
    self->record = &self->records[2];
    fn_80071290(self, fn_80071088(self));
    fn_800714AC(self);
    self->unk_4C = old4C;
    self->checkpoint = oldCheckpoint;
    request->level = oldLevel;
    fn_80071000(self);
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
    fn_8007233C(self);
    self->checkpoint = off;
    request->level = oldLevel;
}

// Creates the actors of the checkpoint record that are gone, and removes those that are never saved.
extern "C" void fn_80071874(SaveGame* self)
{
    int on = 1;
    int off = 0;
    fn_8023E3A4(&gActorMgr->all);
    LevelRequest* request = &lbl_803C64B4;
    int oldLevel = request->level;
    request->level = SAVE_KEY_CHECKPOINT;
    SaveRecord* record = self->records;
    fn_80071000(self);
    int index = fn_80071190(self, request->level);
    self->unk_4C = on;
    self->checkpoint = off;
    record += index;
    self->record = record;
    fn_80071290(self, record->size);
    Compress__GetUnpackedSize(self->packed + self->record->packedOffset);
    self->unpacked = fn_801CF2D0(self->packed + self->record->packedOffset, self->unpacked);
    self->unk_14 = kRestoreMissingActors;
    fn_800732C8(self, SAVE_GAME_RESPAWN);
    fn_8007323C(self);
    self->unk_4C = off;
    fn_80071000(self);
    fn_8023E3A4(&gActorMgr->all);
    request->level = oldLevel;
}

// Bookmark: saves the running level in its record without writing the card. Later saves can use it when saveLevel is 0.
extern "C" void fn_80071960(SaveGame* self)
{
    fn_80071000(self);
    LevelRequest* request = &lbl_803C64B4;
    int index = fn_80071190(self, request->level);
    if (index != -1) {
        self->record = &self->records[index];
        fn_800711AC(self, request->level);
        CAvatar* player = gWorld->GetPlayer(0);
        fn_800711D0(self, player->health / player->maxHealth);
        self->unk_4C = 1;
        fn_80071290(self, fn_80071088(self));
        fn_800714AC(self);
    }
    fn_80071000(self);
}

// Drops the unpacked record, and the request to apply a record when the level has loaded.
extern "C" void fn_80071A1C(SaveGame* self)
{
    fn_80071000(self);
    lbl_803C64B4.restore = 0;
}

// Writes the save file to the card, with new records of the level and the persistent data if saveLevel is set.
// Returns a CardResult.
extern "C" int fn_80071A48(SaveGame* self)
{
    fn_80071000(self);
    LevelRequest* request = &lbl_803C64B4;
    int index = fn_80071190(self, request->level);
    self->record = &self->records[index];
    if (self->checkpoint == 0) fn_800711AC(self, request->level);
    CAvatar* player = gWorld->GetPlayer(0);
    if (self->saveLevel) {
        float deathDelay = player->deathDelay;
        player->deathDelay = 0.0f;
        fn_800711D0(self, player->health / player->maxHealth);
        fn_80071290(self, fn_80071088(self));
        fn_800714AC(self);
        fn_80071314(self, 1);
        player->deathDelay = deathDelay;
    } else
        self->packed = self->data;
    self->file->recordsHash = Hash__Buffer32(self->records, 2 * sizeof(SaveRecord), 0);
    self->file->dataHash = Hash__Buffer32(self->data, SaveFile::kCardDataSize, 0);
    int error = gGfx->SetFileName(self->fileName);
    if (error) return error;
    error = gGfx->MountSlot(0);
    gGfx->SelectSlot(0);
    if (error == 0) {
        char comment[0x40];
        sprintf(comment, "%d. %s", self->slot + 1, (const char*)gLevels[gRequestedLevel[0]].title);
        error = gGfx->SetComment(comment);
        if (error == 0) error = gGfx->WriteFile(self->file, SaveFile::kCardSize);
    }
    fn_80071000(self);
    return error;
}

// Reads the save file from the card, selects its level and reads the persistent data back. Returns a CardResult.
extern "C" int fn_80071C78(SaveGame* self)
{
    fn_80071000(self);
    int error = fn_80071FB4(self);
    if (!error) {
        gRequestedLevel[0] = self->record->levelKey;
        error = fn_8007220C(self);
        if (!error) fn_80071314(self, 0);
    }
    fn_80071000(self);
    return error;
}

// Checks the records of the file on the card. Returns a CardResult.
extern "C" int fn_80071CEC(SaveGame* self)
{
    SaveRecord checkpoint;
    int index = fn_80071190(self, SAVE_KEY_CHECKPOINT);
    int valid = 1;
    checkpoint = self->records[index];
    int error = gGfx->SetFileName(self->fileName);
    if (error) return error;
    error = gGfx->MountSlot(0);
    gGfx->SelectSlot(0);
    if (error) return error;
    SaveFile* head = (SaveFile*)gGfx->Alloc(SaveFile::kHeadSize);
    error = gGfx->ReadFile(head, SaveFile::kHeadSize, 0);
    self->records[index] = checkpoint;
    if (error == 0) valid = SaveGame__VerifySmallBlockHash(self, head, head->records);
    gGfx->Free(head);
    if (!valid) error = CARD_DAMAGED_FILE;
    return error;
}

// Whether the hash of the first two records is right.
extern "C" int SaveGame__VerifySmallBlockHash(SaveGame* self, SaveFile* file, SaveRecord* records)
{
    return file->recordsHash == Hash__Buffer32(records, 2 * sizeof(SaveRecord), 0);
}

// Whether the hash of the packed records is right.
extern "C" int fn_80071F68(SaveGame* self, SaveFile* file, char* data)
{
    return file->dataHash == Hash__Buffer32(data, SaveFile::kCardDataSize, 0);
}

// Reads the records from the card, all but that of the checkpoint, and selects the one of the saved level.
// Returns a CardResult.
extern "C" int fn_80071FB4(SaveGame* self)
{
    SaveRecord* records = self->records;
    SaveFile* file = self->file;
    int index = fn_80071190(self, SAVE_KEY_CHECKPOINT);
    SaveRecord checkpoint = records[index];
    int error = gGfx->SetFileName(self->fileName);
    if (error) return error;
    gGfx->MountSlot(0);
    gGfx->SelectSlot(0);
    error = gGfx->ReadFile(file, SaveFile::kHeadSize, 0);
    if (error) return error;
    records[index] = checkpoint;
    if (!SaveGame__VerifySmallBlockHash(self, file, records)) return CARD_DAMAGED_FILE;
    index = fn_80071190(self, records->level);
    self->dataUsed = fn_80070F98(self);
    SaveRecord* record = records;
    for (int i = 0; i < 3; i++, record++) {
        if (record->used && record->levelKey != SAVE_KEY_CHECKPOINT) self->dataUsed += Align16(record->packedSize);
    }
    self->record = &records[index];
    return error;
}

// Reads the whole save file and unpacks the current record. Returns a CardResult.
extern "C" int fn_8007220C(SaveGame* self)
{
    fn_80071290(self, self->record->size);
    int error = gGfx->SetFileName(self->fileName);
    if (error) return error;
    gGfx->MountSlot(0);
    gGfx->SelectSlot(0);
    error = gGfx->ReadFile(self->file, SaveFile::kCardSize, 1);
    if (error) return error;
    if (SaveGame__VerifySmallBlockHash(self, self->file, self->records) && fn_80071F68(self, self->file, self->data)) {
        self->unpacked = fn_801CF2D0(self->packed + self->record->packedOffset, self->unpacked);
        self->unk_14 = kRestoreCard;
        return CARD_OK;
    }
    return CARD_DAMAGED_FILE;
}

// Applies the record of the requested level: actors, level script, clock, camera, settings and volumes.
extern "C" void fn_8007233C(SaveGame* self)
{
    SaveRecord* record = self->records;
    fn_80071000(self);
    int index = fn_80071190(self, gRequestedLevel[0]);
    record += index;
    self->record = record;
    fn_80071290(self, record->size);
    self->unpacked = fn_801CF2D0(self->packed + self->record->packedOffset, self->unpacked);
    if (self->checkpoint) fn_800732C8(self, SAVE_GAME_RESPAWN);
    else fn_800732C8(self, SAVE_GAME_STATE);
    fn_80072F18(self, (SavedPickup*)(self->unpacked + self->record->pickupsOffset),
                (SavedActor*)(self->unpacked + self->record->actorsOffset));
    gWorld->SaveState(self->unpacked + self->record->worldOffset, 0);
    fn_80275C04(self->unpacked + self->record->section3Offset, 0);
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
    fn_80215158(cameras, 0.001f);
    ((FollowCamera*)CameraList_Find(stack, kFollowCam))->eye = self->record->cameraPos;
    if (stack->SetCurrent(kFollowCam)) cameras->BlendFromHere();
    fn_800FC350(CameraList_Find(stack, kFollowCam));
    fn_80214814(cameras);
    fn_80215158(cameras, 0.5f);
    if (self->unk_4C == 0) fn_80070A14(gWorld);
    fn_802A52C8((char*)&gScriptSystem, self->record->nextScriptId);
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
        Audio__SetMasterDialogVolume(sound, fn_8025BB94(sound));
    }
    self->unk_4C = 0;
    fn_80071000(self);
    fn_8023E3A4(&gActorMgr->all);
    int i = 0;      // a for loop would read gWorld less often
    if (i < (int)gWorld->setup->numPlayers) do {
        CAvatar* player = gWorld->GetPlayer(i);
        int playerIndex = player->playerIndex;
        fn_801CA8D4(&gEvents, 0xC0039, &playerIndex, player);
    } while (++i < (int)gWorld->setup->numPlayers);
}
