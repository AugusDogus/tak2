// The save game: the names of its files, the packed records in the save file, and reading their heads from the memory card.
#define OWNS_80070A14
#include "game/functions.h"
#include "game/save.h"

extern "C" {
int SaveGame__GetRecordIndex(SaveGame* self, int levelKey);
int SaveGame__VerifySmallBlockHash(SaveGame* self, SaveFile* file, SaveRecord* records);
int SaveGame__FindStorageFileIndex(SaveGame* self, const char* name, U32* index);
void SaveGame__RemovePackedRecord(SaveGame* self, int levelKey);
}

static inline int Align16(int n) { return n + (((n ^ 0xF) + 1) & 0xF); }

// Makes a file the current one, and adds its name to the list if it is new.
extern "C" void SaveGame__SelectOrAddStorageFile(SaveGame* self, const char* name)
{
    U32 index;
    if (!SaveGame__FindStorageFileIndex(self, name, &index)) {
        strcpy(self->fileNames[index], name);
        self->numFileNames++;
    }
    self->fileName = self->fileNames[index];
}

// Returns whether the name is in the list, and its index or that of the first free entry.
extern "C" int SaveGame__FindStorageFileIndex(SaveGame* self, const char* name, U32* index)
{
    int found = 0;
    U32 i = 0;
    for (; i < self->numFileNames; i++)
        if (strcmp(name, self->fileNames[i]) == 0) {
            found = 1;
            break;
        }
    *index = i;
    return found;
}

// Removes a packed record from the save file and moves those after it down. The checkpoint has a fixed place.
extern "C" void SaveGame__RemovePackedRecord(SaveGame* self, int levelKey)
{
    SaveRecord* records = self->records;
    if (levelKey == SAVE_KEY_CHECKPOINT) return;
    int index = SaveGame__GetRecordIndex(self, levelKey);
    SaveRecord* removed = &records[index];
    if (!removed->used) return;
    int packedSize = removed->packedSize;
    U32 offset = removed->packedOffset;
    int size = Align16(packedSize);
    U32 end = offset + size;
    SaveRecord* record = records;
    for (int i = 0; i < 3; record++, i++) {
        if (i != index && record->levelKey != SAVE_KEY_CHECKPOINT && record->used && record->packedOffset >= end)
            record->packedOffset -= size;
    }
    U32 used = self->dataUsed -= size;
    if (used > offset) {
        char* to = self->data + offset;
        memcpy(to, to + size, used - offset);
    }
}

// Packs the current record into the save file.
extern "C" void SaveGame__PackRecord(SaveGame* self, int levelKey)
{
    if (levelKey != SAVE_KEY_CHECKPOINT) {
        if (self->record->used) SaveGame__RemovePackedRecord(self, levelKey);
        self->record->packedSize =
            Compress__PackBlock(self->unpacked, self->record->size, self->packed + self->dataUsed, self->record->size);
        self->record->packedOffset = self->dataUsed;
        SaveRecord* record = self->record;
        self->dataUsed += Align16(record->packedSize);
        record->used = 1;
    } else {
        self->record->packedSize =
            Compress__PackBlock(self->unpacked, self->record->size, self->packed + SaveFile::kCardDataSize, self->record->size);
        self->record->packedOffset = SaveFile::kCardDataSize;
        self->record->used = 1;
    }
}

// Reads the record of the level from the card, without changing the records in memory. Returns a CardResult.
extern "C" int SaveGame__ReadRecordHead(SaveGame* self, SaveRecord* out)
{
    int valid = 1;
    int index = SaveGame__GetRecordIndex(self, SAVE_KEY_CHECKPOINT);
    SaveRecord checkpoint = self->records[index];
    int error = gMemoryCard->SetFileName(self->fileName);
    if (error) return error;
    gMemoryCard->MountSlot(0);
    gMemoryCard->SelectSlot(0);
    SaveFile* head = (SaveFile*)gMemoryCard->Alloc(SaveFile::kHeadSize);
    error = gMemoryCard->ReadFile(head, SaveFile::kHeadSize, 0);
    self->records[index] = checkpoint;
    if (error == 0) valid = SaveGame__VerifySmallBlockHash(self, head, head->records);
    if (!valid) error = CARD_DAMAGED_FILE;
    *out = head->records[0];
    gMemoryCard->Free(head);
    return error;
}
