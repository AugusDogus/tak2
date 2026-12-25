#include "port/types.h"
#include "game/vtab.h"
// 0x20-byte stamp in front of the save data, copied to the end of the last block
struct Stamp {
    long long time;
    U32 magic, version;                  // 0xabadfade, game version
    S32 pad[4];
};
struct Comment { S32 text[8]; };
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
    char pad88[0xf4 - 0x88];
    Comment comment;                     // +0xf4
    S32 hasComment;                      // +0x114
};
struct CardText { S32 pad[8]; Comment comment; };   // start of the data in the header block
struct Banner {                          // banner / icon file
    U8 format, pad1, wrap;
    U8 frames[8];                        // +3 speed of each icon
};
struct Stream;
extern "C" {
int MemoryCard__TranslateCardResult(MemoryCard*, int);                      // card error -> save state
int CARDCreate(int chan, const char* name, U32 size, CardFile*);   // CARDCreate
int CARDWrite(CardFile*, void* buf, int len, int offset);    // CARDWrite
int CARDGetStatus(int chan, int fileNo, CardStat*);              // CARDGetStatus   out a3=27
int CARDSetStatus(int chan, int fileNo, CardStat*);              // CARDSetStatus   in a3=27
int CARDUnmount(int chan);
void* MemAlloc(int, int);             // aligned heap allocation
int MemFree(void*);                 // heap free
Stream* File_Open(char*, int, int);    // open a file stream
int fn_801BF94C(Stream*);                // stream size
int File_Read(Stream*, void*, int);    // stream read
int File__Release(Stream*);                // stream close
void File_Close(Stream*, int);          // stream dtor
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, unsigned);
}
// Create the save file on memory card `chan` for `size` bytes of data. The file gets the header block (magic
// 0xabbeabbe at +0xc, word count at +0x10, xor at +8; body = the banner / icon file o+0x60 from its +0x20 on, with the
// 0x20-byte comment from o+0xf4 at +0x40 when o+0x114) and an empty-data marker block (0x00badbad, -1). The card
// status then points at the comment (+0x20) and icons (+0x60), with banner format and icon formats / speeds taken
// from the first bytes of the banner file. The slot state goes to o+0x6c[chan].
extern "C" int fn_801ADA44(MemoryCard* s, int chan, int size)
{
    int blocks = s->Blocks(((size + 7) & ~7) + 0x40);
    int err = CARDCreate(chan, s->name, (blocks + 1) << 13, &s->file);
    if (err != 0) {
        CARDUnmount(chan);
        int r = MemoryCard__TranslateCardResult(s, err);
        s->results[chan] = r;
        return r;
    }
    CardStat stat;
    err = CARDGetStatus(chan, s->file.fileNo, &stat);
    if (err != 0) {
        int r = MemoryCard__TranslateCardResult(s, err);
        s->results[chan] = r;
        return r;
    }
    Stream* f = File_Open(s->banner, 0, 0);
    int len = fn_801BF94C(f);
    char* img = (char*)MemAlloc(len, 0x20);
    File_Read(f, img, len);
    File__Release(f);
    if (f) File_Close(f, 3);
    memset(s->work, 0, 0x2000);
    CardHeader* hdr = (CardHeader*)s->work;
    hdr->magic = 0xabbeabbe;
    hdr->count = (U32)(len + 3) >> 2;
    CardText* text = (CardText*)hdr->data;
    memcpy(text, img + 0x20, len - 0x20);
    if (s->hasComment) text->comment = s->comment;
    hdr->sum = hdr->Sum();
    hdr = (CardHeader*)(s->work + 0x2000);
    hdr->sum = 0xffffffff;
    hdr->magic = 0x00badbad;
    err = CARDWrite(&s->file, s->work, 0x4000, 0);
    if (err != 0) {
        MemFree(img);
        int r = MemoryCard__TranslateCardResult(s, err);
        s->results[chan] = r;
        return r;
    }
    Banner* b = (Banner*)img;
    stat.commentAddr = 0x20;
    stat.iconAddr = 0x60;
    stat.bannerFormat = (stat.bannerFormat & ~3) | b->format;
    stat.bannerFormat = (stat.bannerFormat & ~4) | b->wrap;
    const U8* p = b->frames;
    int used = 0;
    int i;
    for (i = 0; i < 8 && p[i] != 0; i++) used++;
    for (i = 0; i < 8; i++) {
        if (i < used) stat.iconFormat = (stat.iconFormat & ~(3 << (2 * i))) | (1 << (2 * i));
        else stat.iconFormat = stat.iconFormat & ~(3 << (2 * i));
        stat.iconSpeed = (stat.iconSpeed & ~(3 << (2 * i))) | (b->frames[i] << (2 * i));
    }
    err = CARDSetStatus(chan, s->file.fileNo, &stat);
    MemFree(img);
    int r = MemoryCard__TranslateCardResult(s, err);
    s->results[chan] = r;
    return r;
}
