#ifndef GAME_MEMORY_CARD_H
#define GAME_MEMORY_CARD_H
// The memory card and the file on it.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"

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
    virtual int ReturnsZero() = 0;                                                      // slot 20
    virtual int SetComment(const char* comment) { return 0; }                           // slot 21, 0x801AEC88
    virtual int SetCommentInSlot(int slot, const char* comment) { return 0; }           // slot 22, 0x801AEC90
    virtual int GetFreeSpace(S32* files, S32* blocks) { *files = 0; *blocks = 0; return 0; }                        // slot 23, 0x801AEC98
    virtual int GetFreeSpaceInSlot(int slot, S32* files, S32* blocks) { *files = 0; *blocks = 0; return 0; }        // slot 24, 0x801AECAC
    virtual int GetCapacity(S32* blocks) { *blocks = 0; return 0; }                     // slot 25, 0x801AECC0
    virtual int GetCapacityInSlot(int slot, S32* blocks) { *blocks = 0; return 0; }     // slot 26, 0x801AECD0
    virtual int GetBlockSize() = 0;                                                     // slot 27
    virtual int GetFileBlocks(int slot, int size) = 0;                                  // slot 28
    virtual void UnusedHandler() {}                                                     // slot 29, 0x801AECE0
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
    virtual int ReturnsZero() { return 0; }                                             // slot 20, 0x801AECF0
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

#endif
