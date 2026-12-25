#include "port/types.h"
#include "game/vtab.h"
// 0x20-byte stamp in front of the save data, copied to the end of the last block
struct Stamp {
    long long time;
    U32 magic, version;                  // 0xabadfade, game version
    S32 pad[4];
};
// first 0x2000 block of the file: banner, icon and comment with a checksum
struct CardHeader {
    S32 m0, m4;
    U32 sum;                             // +8
    U32 magic;                           // +0xc 0xabbeabbe
    U32 count;                           // +0x10 words of data
    S32 pad[3];
    U32 data[(0x2000 - 0x20) / 4];       // +0x20
    U32 Sum() {
        U32 x = 0;
        U32* p = data;
        for (U32 i = 0; i < count; i++) x ^= *p++;
        return x;
    }
};
struct CardStat {                        // CARDStat
    char fileName[0x20];
    U32 length, time;                    // +0x20
    U8 gameName[4], company[2], bannerFormat, pad2f;
    U32 iconAddr;                        // +0x30
    U16 iconFormat, iconSpeed;
    U32 commentAddr;                     // +0x38
    U32 offsets[12];
};
struct CardFile { S32 chan, fileNo; char pad8[0xc]; };   // CARDFileInfo
struct CardBase {
    S32 m0, m4;
    U32 version;                         // +8
    VS5(a) virtual int Blocks(int bytes);      // vptr at +0xc: 0x2000-byte blocks needed for a size
};
struct MemoryCard : CardBase {
    char pad10[0x5c - 0x10];
    S32 m5c;
    GP(char) banner;                     // +0x60 name of the banner file
    GP(char) name;                       // +0x64
    GP(char) work;                       // +0x68 transfer buffer
    S32 results[2];                      // +0x6c state per slot
    CardFile file;                       // +0x74
};
extern "C" {
int MemoryCard__TranslateCardResult(MemoryCard*, int);                      // card error -> save state
int CARDOpen(int chan, const char* name, CardFile*);        // CARDOpen
void CARDClose(CardFile*);                                    // CARDClose
int CARDRead(CardFile*, void* buf, int len, int offset);    // CARDRead
int CARDGetStatus(int chan, int fileNo, CardStat*);              // CARDGetStatus   out a3=27
int CARDUnmount(int chan);
void* memcpy(void*, const void*, unsigned);
}
static inline int Min(int a, int b) { if (a < b) return a; return b; }
// Load a save file from memory card `chan` into dst (len bytes). The file starts with a 0x20-byte header inside the
// first 0x2000 block of the work buffer (o+0x68): magic 0xabbeabbe at +0xc, word count at +0x10 and their xor at +8.
// The data area starts in the second block and must begin and end with the same 0x20-byte stamp (game code o+8,
// magic 0xabadfade, two more words). Data is then read up to 8 blocks at a time. The slot's state goes to
// o+0x6c[chan] (13 = loaded); returns 0, 7 for a damaged file, or the mapped card error.
extern "C" int fn_801AD384(MemoryCard* s, int chan, char* dst, int size)
{
    int err = CARDOpen(chan, s->name, &s->file);
    if (err != 0) {
        int r = MemoryCard__TranslateCardResult(s, err);
        s->results[chan] = r;
        return r;
    }
    size += sizeof(Stamp);
    int blocks = s->Blocks(size);
    err = CARDRead(&s->file, s->work, 0x2000, 0);
    CardHeader* hdr = (CardHeader*)s->work;
    if (hdr->magic != 0xabbeabbe) return 7;
    if (hdr->count > sizeof(hdr->data) / 4) return 7;
    if (hdr->sum != hdr->Sum()) return 7;
    CardStat stat;
    err = CARDGetStatus(chan, s->file.fileNo, &stat);
    if (err != 0) {
        CARDClose(&s->file);
        CARDUnmount(chan);
        int r = MemoryCard__TranslateCardResult(s, err);
        s->results[chan] = r;
        return r;
    }
    int fileBlocks = s->Blocks(stat.length);
    err = CARDRead(&s->file, s->work, 0x2000, 0x2000);
    if (err != 0) {
        CARDClose(&s->file);
        CARDUnmount(chan);
        int r = MemoryCard__TranslateCardResult(s, err);
        s->results[chan] = r;
        return r;
    }
    Stamp head = *(Stamp*)s->work;
    err = CARDRead(&s->file, s->work, 0x2000, (fileBlocks - 1) << 13);
    if (err != 0) {
        CARDClose(&s->file);
        CARDUnmount(chan);
        int r = MemoryCard__TranslateCardResult(s, err);
        s->results[chan] = r;
        return r;
    }
    Stamp tail = *(Stamp*)(s->work + 0x2000 - sizeof(Stamp));
    if (head.version != s->version || tail.version != head.version) {
        CARDClose(&s->file);
        CARDUnmount(chan);
        return 7;
    }
    if (head.magic != 0xabadfade || tail.magic != head.magic) {
        CARDClose(&s->file);
        CARDUnmount(chan);
        return 7;
    }
    if (head.time != tail.time) {
        CARDClose(&s->file);
        CARDUnmount(chan);
        return 7;
    }
    char* out = dst - 0x20;
    int off = 0x2000;
    while (blocks != 0) {
        int n = Min(blocks, 8);
        int bytes = n << 13;
        err = CARDRead(&s->file, s->work, bytes, off);
        if (err != 0) {
            CARDClose(&s->file);
            CARDUnmount(chan);
            int r = MemoryCard__TranslateCardResult(s, err);
            s->results[chan] = r;
            return r;
        }
        int take = Min(bytes, size);
        memcpy(out, s->work, take);
        size -= take;
        out += take;
        off += bytes;
        blocks -= n;
    }
    CARDClose(&s->file);
    CARDUnmount(chan);
    if (err != 0) {
        int r = MemoryCard__TranslateCardResult(s, err);
        s->results[chan] = r;
        return r;
    }
    s->results[chan] = 0xd;
    return 0;
}
