// The save file on a GameCube memory card: mounting, space, reading, writing, the file with its banner, and the comment.
#define OWNS_801ACD7C
#include "game/functions.h"
#include "game/array.h"
#include "game/files.h"
#include "game/offset.h"
#include "game/save.h"

// Results of the CARD library.
enum CardError {
    kCardReady = 0,
    kCardBusy = -1,
    kCardWrongDevice = -2,
    kCardNoCard = -3,
    kCardNoFile = -4,
    kCardIoError = -5,
    kCardBroken = -6,
    kCardWrongEncoding = -13,
    kCardFatalError = -128
};

// The values of CardResult that the header does not list.
enum {
    kResultNoCard = 1,              // also for unknown errors
    kResultBroken = 3,              // needs formatting
    kResultIoError = 6,
    kResultWrongEncoding = 9,       // formatted for another region
    kResultWrongDevice = 10
};

enum {
    kBlockSize = 0x2000,
    kBlockShift = 13,
    kMaxBlocks = 8,                 // blocks that MemoryCard::work holds
    kMaxFileName = 31,
    kDataOverhead = 0x40            // a CardStamp before and after the data
};

// Buffers the CARD library works with while a card is mounted, 0xA000 bytes per slot.
struct CardWorkAreas {
    GP(char) areas[2];
};

struct CalendarTime {
    S32 sec;
    S32 min;
    S32 hour;
    S32 mday;
    S32 mon;                        // from 0
    S32 year;
    S32 wday;
    S32 yday;
    S32 msec;
    S32 usec;
};

// CARDStat: directory entry of a file.
struct CardStat {
    char fileName[0x20];
    U32 length;                     // 0x20
    U32 time;
    U8 gameName[4];
    U8 company[2];
    U8 bannerFormat;                // 0x2E
    U8 unk_2F;
    U32 iconAddr;                   // 0x30
    U16 iconFormat;                 // two bits per icon
    U16 iconSpeed;                  // two bits per icon, 0: no more icons
    U32 commentAddr;                // 0x38
    U32 offsets[12];
};

// Start of the banner file. The images start at 0x20.
struct BannerFile {
    enum { kHeadSize = 0x20, kMaxIcons = 8 };

    U8 format;
    U8 unk_1;
    U8 bounce;                      // bit 2 of CardStat::bannerFormat
    U8 iconSpeeds[kMaxIcons];
};

struct CardComment {
    char text[0x20];
};

// The two lines the memory card screen of the console shows, at the start of CardHeader::data.
struct CardText {
    CardComment title;
    CardComment comment;
};

extern "C" {
extern S32 gVirtualPool[];

long long OSGetTime();
int OSDisableInterrupts();
void OSRestoreInterrupts(int enabled);
void OSDisableScheduler();
void OSEnableScheduler();
int CARDUnmount(int chan);
int CARDDeleteFile(int chan, const char* fileName) asm("CARDDelete");

int MemoryCard__CreateFileInSlot(MemoryCard* card, int slot, int size);
int MemoryCard__TranslateCardResult(MemoryCard* card, int error);
}

DateTime MemoryCard::GetCurrentDateTime() {
    DateTime date;
    CalendarTime now;
    OSTicksToCalendarTime(OSGetTime(), &now);
    date.year = now.year;
    date.month = now.mon + 1;
    date.day = now.mday;
    date.unk_18 = 0;
    date.hour = now.hour;
    date.minute = now.min;
    date.second = now.sec;
    date.valid = 1;
    return date;
}

// MemoryCard::Initialize. As a member it would put the vtable into this file.
extern "C" int MemoryCard__Initialize(MemoryCard* card, const char* banner, const char* fileName, int version) {
    if (strlen(fileName) > kMaxFileName) return CARD_BAD_ARGUMENT;
    strcpy(card->banner, banner);
    strcpy(card->fileName, fileName);
    for (unsigned int i = 0; i < 2; i++) card->results[i] = CARD_READY;
    card->version = version;
    card->initialised = 1;
    return CARD_OK;
}

int MemoryCard::SetFileName(const char* name) {
    if (strlen(name) > kMaxFileName) return CARD_BAD_ARGUMENT;
    strcpy(fileName, name);
    return CARD_OK;
}

// Returns a cleared buffer for size bytes of save data, with room for the stamps around them. It comes from the
// virtual memory if possible, else from the current heap.
char* MemoryCard::Alloc(int size) {
    int enabled = OSDisableInterrupts();
    OSDisableScheduler();
    OSRestoreInterrupts(enabled);
    int pool = MemPool__SetCurrent(gVirtualPool[0]);
    int bytes = BytesToBlocks(((size + 7) & ~7) + kDataOverhead) << kBlockShift;
    char* data = (char*)MemAlloc(bytes, 8);
    MemPool__SetCurrent(pool);
    if (!data) data = (char*)MemAlloc(bytes, 8);
    enabled = OSDisableInterrupts();
    OSEnableScheduler();
    OSRestoreInterrupts(enabled);
    memset(data, 0, bytes);
    return data + sizeof(CardStamp);
}

int MemoryCard::Free(void* data) {
    MemFree((char*)data - sizeof(CardStamp));
    return CARD_OK;
}

int MemoryCard::SelectSlot(unsigned int newSlot) {
    if (newSlot > 1) return CARD_BAD_ARGUMENT;
    slot = newSlot;
    return CARD_OK;
}

int MemoryCard::MountSlot(int slot) {
    if (!initialised) return CARD_NOT_INITIALISED;
    int size;
    int sectorSize;
    int error;
    do {
        error = CARDProbeEx(slot, &size, &sectorSize);
    } while (error == kCardBusy);
    int result = MemoryCard__TranslateCardResult(this, error);
    if (result) {
        results[slot] = result;
        return result;
    }
    if (sectorSize != kBlockSize) {
        results[slot] = CARD_WRONG_SECTOR_SIZE;
        return CARD_WRONG_SECTOR_SIZE;
    }
    error = CARDMount(slot, OFF(CardWorkAreas, this, 0x54).areas[slot], 0);
    if (error == kCardReady || error == kCardBroken) {
        error = CARDCheck(slot);
        result = MemoryCard__TranslateCardResult(this, error);
        results[slot] = result;
        return result;
    }
    result = MemoryCard__TranslateCardResult(this, error);
    results[slot] = result;
    return result;
}

// Sets *blocks to the blocks a save of size bytes needs. An existing save file always counts as enough space.
int MemoryCard::CheckSpaceInSlot(int slot, int size, U32* blocks) {
    *blocks = BytesToBlocks(size);
    int freeBytes;
    int freeFiles;
    int error = CARDFreeBlocks(slot, &freeBytes, &freeFiles);
    if (error) {
        int result = MemoryCard__TranslateCardResult(this, error);
        results[slot] = result;
        return result;
    }
    U32 freeBlocks = BytesToBlocks(freeBytes);
    error = CARDOpen(slot, fileName, &file);
    if (!error) {
        CARDClose(&file);
        results[slot] = error;
        return CARD_OK;
    }
    if (freeBlocks < *blocks) {
        results[slot] = CARD_NO_SPACE;
        return CARD_NO_SPACE;
    }
    if (!freeFiles) {
        results[slot] = CARD_NO_ENTRY;
        return CARD_NO_ENTRY;
    }
    results[slot] = CARD_OK;
    return CARD_OK;
}

int MemoryCard::CheckSpace(int size, U32* blocks) { return CheckSpaceInSlot(slot, size, blocks); }

int MemoryCard::IsSlotEmpty(int slot) { return CARDProbe(slot) == 0; }

int MemoryCard::IsEmpty() { return IsSlotEmpty(slot); }

// Does nothing in the state CARD_READY.
int MemoryCard::FormatSlot(int slot) {
    int result = CARD_READY;
    if (results[slot] != CARD_READY) {
        result = MemoryCard__TranslateCardResult(this, CARDFormat(slot));
        results[slot] = result;
    }
    return result;
}

int MemoryCard::Format() { return FormatSlot(slot); }

// Reads the save data into a buffer of Alloc. The header block must have the right checksum, and the stamps at both
// ends of the data must agree. A bad header block returns without closing the file.
int MemoryCard::ReadFileInSlot(int slot, void* data, int size, int unused) {
    int error = CARDOpen(slot, fileName, &file);
    if (error != 0) {
        int result = MemoryCard__TranslateCardResult(this, error);
        results[slot] = result;
        return result;
    }
    size += sizeof(CardStamp);
    int blocks = BytesToBlocks(size);
    error = CARDRead(&file, work, kBlockSize, 0);
    CardHeader* header = (CardHeader*)work;
    if (header->magic != CardHeader::kMagic) return CARD_DAMAGED_FILE;
    if (header->count > sizeof(header->data) / 4) return CARD_DAMAGED_FILE;
    if (header->sum != header->Sum()) return CARD_DAMAGED_FILE;

    CardStat stat;
    error = CARDGetStatus(slot, file.fileNo, &stat);
    if (error != 0) {
        CARDClose(&file);
        CARDUnmount(slot);
        int result = MemoryCard__TranslateCardResult(this, error);
        results[slot] = result;
        return result;
    }
    int fileBlocks = BytesToBlocks(stat.length);
    error = CARDRead(&file, work, kBlockSize, kBlockSize);
    if (error != 0) {
        CARDClose(&file);
        CARDUnmount(slot);
        int result = MemoryCard__TranslateCardResult(this, error);
        results[slot] = result;
        return result;
    }
    CardStamp first = *(CardStamp*)work;
    error = CARDRead(&file, work, kBlockSize, (fileBlocks - 1) << kBlockShift);
    if (error != 0) {
        CARDClose(&file);
        CARDUnmount(slot);
        int result = MemoryCard__TranslateCardResult(this, error);
        results[slot] = result;
        return result;
    }
    CardStamp last = *(CardStamp*)(work + kBlockSize - sizeof(CardStamp));
    if (first.version != version || last.version != first.version) {
        CARDClose(&file);
        CARDUnmount(slot);
        return CARD_DAMAGED_FILE;
    }
    if (first.magic != CardStamp::kMagic || last.magic != first.magic) {
        CARDClose(&file);
        CARDUnmount(slot);
        return CARD_DAMAGED_FILE;
    }
    if (first.time != last.time) {
        CARDClose(&file);
        CARDUnmount(slot);
        return CARD_DAMAGED_FILE;
    }

    char* out = (char*)data - sizeof(CardStamp);
    int offset = kBlockSize;
    while (blocks != 0) {
        int count = Min(blocks, kMaxBlocks);
        int bytes = count << kBlockShift;
        error = CARDRead(&file, work, bytes, offset);
        if (error != 0) {
            CARDClose(&file);
            CARDUnmount(slot);
            int result = MemoryCard__TranslateCardResult(this, error);
            results[slot] = result;
            return result;
        }
        int used = Min(bytes, size);
        memcpy(out, work, used);
        size -= used;
        out += used;
        offset += bytes;
        blocks -= count;
    }
    CARDClose(&file);
    CARDUnmount(slot);
    if (error != 0) {
        int result = MemoryCard__TranslateCardResult(this, error);
        results[slot] = result;
        return result;
    }
    results[slot] = CARD_READY;
    return CARD_OK;
}

int MemoryCard::ReadFile(void* data, int size, int unused) { return ReadFileInSlot(slot, data, size, unused); }

// Writes the save data from a buffer of Alloc, and creates the file if it does not exist.
int MemoryCard::WriteFileInSlot(int slot, void* data, int size) {
    int error = CARDOpen(slot, fileName, &file);
    if (error == kCardNoFile) {
        int result = MemoryCard__CreateFileInSlot(this, slot, size);
        if (result != CARD_OK) {
            results[slot] = result;
            return result;
        }
    } else if (error != 0) {
        int result = MemoryCard__TranslateCardResult(this, error);
        results[slot] = result;
        return result;
    }
    int blocks = BytesToBlocks(((size + 7) & ~7) + kDataOverhead);
    char* src = (char*)data - sizeof(CardStamp);
    CardStamp* stamp = (CardStamp*)src;
    stamp->version = version;
    stamp->magic = CardStamp::kMagic;
    stamp->time = OSGetTime();
    int offset = kBlockSize;
    while (blocks != 0) {
        int count = Min(blocks, kMaxBlocks);
        int bytes = count << kBlockShift;
        memcpy(work, src, bytes);
        if (count == blocks) {
            int end = bytes - sizeof(CardStamp);
            *(CardStamp*)(work + end) = *stamp;
        }
        error = CARDWrite(&file, work, bytes, offset);
        if (error != 0) {
            CARDClose(&file);
            CARDUnmount(slot);
            int result = MemoryCard__TranslateCardResult(this, error);
            results[slot] = result;
            return result;
        }
        src += bytes;
        offset += bytes;
        blocks -= count;
    }
    CARDClose(&file);
    CARDUnmount(slot);
    if (error != 0) {
        int result = MemoryCard__TranslateCardResult(this, error);
        results[slot] = result;
        return result;
    }
    results[slot] = CARD_READY;
    return CARD_OK;
}

int MemoryCard::WriteFile(void* data, int size) { return WriteFileInSlot(slot, data, size); }

int MemoryCard::DeleteFileInSlot(int slot) {
    int result = MemoryCard__TranslateCardResult(this, CARDDeleteFile(slot, fileName));
    results[slot] = result;
    return result;
}

int MemoryCard::DeleteFile() { return DeleteFileInSlot(slot); }

extern "C" {

// Creates the save file for size bytes of data: the header block with banner, icons and comment, then a first data
// block without a valid stamp.
int MemoryCard__CreateFileInSlot(MemoryCard* card, int slot, int size) {
    int blocks = card->BytesToBlocks(((size + 7) & ~7) + kDataOverhead);
    int error = CARDCreate(slot, card->fileName, (blocks + 1) << kBlockShift, &card->file);
    if (error != 0) {
        CARDUnmount(slot);
        int result = MemoryCard__TranslateCardResult(card, error);
        card->results[slot] = result;
        return result;
    }
    CardStat stat;
    error = CARDGetStatus(slot, card->file.fileNo, &stat);
    if (error != 0) {
        int result = MemoryCard__TranslateCardResult(card, error);
        card->results[slot] = result;
        return result;
    }

    File* bannerFile = (File*)File__Open_801BF5C4(card->banner, File::kRead, 0);
    int length = File__GetSize(bannerFile);
    char* image = (char*)MemAlloc(length, 0x20);
    File__Read(bannerFile, image, length);
    File__Release(bannerFile);
    if (bannerFile) File__Close(bannerFile, 3);

    memset(card->work, 0, kBlockSize);
    CardHeader* header = (CardHeader*)card->work;
    header->magic = CardHeader::kMagic;
    header->count = (U32)(length + 3) >> 2;
    CardText* text = (CardText*)header->data;
    memcpy(text, image + BannerFile::kHeadSize, length - BannerFile::kHeadSize);
    if (card->hasComment) text->comment = *(CardComment*)card->comment;
    header->sum = header->Sum();
    header = (CardHeader*)(card->work + kBlockSize);
    header->sum = 0xFFFFFFFF;                   // the places of magic and version in a CardStamp
    header->magic = 0x00BADBAD;
    error = CARDWrite(&card->file, card->work, 2 * kBlockSize, 0);
    if (error != 0) {
        MemFree(image);
        int result = MemoryCard__TranslateCardResult(card, error);
        card->results[slot] = result;
        return result;
    }

    BannerFile* head = (BannerFile*)image;
    stat.commentAddr = 0x20;                    // offsets in the header block
    stat.iconAddr = 0x60;
    stat.bannerFormat = (stat.bannerFormat & ~3) | head->format;
    stat.bannerFormat = (stat.bannerFormat & ~4) | head->bounce;
    const U8* speeds = head->iconSpeeds;
    int numIcons = 0;                           // every icon has format 1, 8 bits per pixel with a palette
    int i;
    for (i = 0; i < BannerFile::kMaxIcons && speeds[i] != 0; i++) numIcons++;
    for (i = 0; i < BannerFile::kMaxIcons; i++) {
        if (i < numIcons) stat.iconFormat = (stat.iconFormat & ~(3 << (2 * i))) | (1 << (2 * i));
        else stat.iconFormat = stat.iconFormat & ~(3 << (2 * i));
        stat.iconSpeed = (stat.iconSpeed & ~(3 << (2 * i))) | (head->iconSpeeds[i] << (2 * i));
    }
    error = CARDSetStatus(slot, card->file.fileNo, &stat);
    MemFree(image);
    int result = MemoryCard__TranslateCardResult(card, error);
    card->results[slot] = result;
    return result;
}

}

int MemoryCard::SetComment(const char* text) { return SetCommentInSlot(slot, text); }

// Keeps the comment for new files and writes it into the header block of an existing one. A card without the save file
// is no error. After a successful write the file stays open.
int MemoryCard::SetCommentInSlot(int slot, const char* newComment) {
    CardStat stat;                              // not used, but it takes stack space
    hasComment = 1;
    for (int i = 0; i < (int)sizeof(comment); i++) {
        if (i < strlen(newComment)) comment[i] = newComment[i];
        else comment[i] = ' ';
    }
    int error = CARDOpen(slot, fileName, &file);
    if (error != 0) {
        if (error == kCardNoFile) {
            results[slot] = CARD_OK;
            return CARD_OK;
        }
        int result = MemoryCard__TranslateCardResult(this, error);
        results[slot] = result;
        return result;
    }

    File* bannerFile = (File*)File__Open_801BF5C4(banner, File::kRead, 0);
    int length = File__GetSize(bannerFile);
    char* image = (char*)MemAlloc(length, 0x20);
    File__Read(bannerFile, image, length);
    File__Release(bannerFile);
    if (bannerFile) File__Close(bannerFile, 3);

    memset(work, 0, kBlockSize);
    CardHeader* header = (CardHeader*)work;
    header->magic = CardHeader::kMagic;
    header->count = (U32)(length + 3) >> 2;
    CardText* text = (CardText*)header->data;
    memcpy(text, image + BannerFile::kHeadSize, length - BannerFile::kHeadSize);
    text->comment = *(CardComment*)comment;
    header->sum = header->Sum();
    error = CARDWrite(&file, work, kBlockSize, 0);
    if (error != 0) {
        CARDClose(&file);
        CARDUnmount(slot);
    }
    MemFree(image);
    int result = MemoryCard__TranslateCardResult(this, error);
    results[slot] = result;
    return result;
}

int MemoryCard::GetFreeSpaceInSlot(int slot, S32* files, S32* blocks) {
    S32 freeFiles;
    S32 freeBytes;
    int error = CARDFreeBlocks(slot, &freeBytes, &freeFiles);
    *files = freeFiles;
    *blocks = BytesToBlocks(freeBytes);
    int result = MemoryCard__TranslateCardResult(this, error);
    results[slot] = result;
    return result;
}

int MemoryCard::GetCapacityInSlot(int slot, S32* blocks) {
    U16 megabits;
    int error = CARDGetMemSize(slot, &megabits);
    *blocks = BytesToBlocks(megabits << 17);
    int result = MemoryCard__TranslateCardResult(this, error);
    results[slot] = result;
    return result;
}

// Maps a CardError to a CardResult.
extern "C" int MemoryCard__TranslateCardResult(MemoryCard* card, int error) {
    switch (error) {
    case kCardReady: return CARD_OK;
    case kCardNoCard: return kResultNoCard;
    case kCardWrongDevice: return kResultWrongDevice;
    case kCardIoError:
    case kCardFatalError: return kResultIoError;
    case kCardBroken: return kResultBroken;
    case kCardWrongEncoding: return kResultWrongEncoding;
    case kCardNoFile: return CARD_NO_FILE;
    default: return kResultNoCard;
    }
}
