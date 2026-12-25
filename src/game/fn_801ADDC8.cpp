#include "port/types.h"
// 0x20-byte stamp in front of the save data, copied to the end of the last block
struct Stamp {
    long long time;
    U32 magic, version;                  // 0xabadfade, game version
    S32 pad[4];
};
struct Comment { char text[0x20]; };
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
    GP(void) vt;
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
unsigned strlen(const char*);       // strlen
int MemoryCard__TranslateCardResult(MemoryCard*, int);                      // card error -> save state
int CARDOpen(int chan, const char* name, CardFile*);        // CARDOpen
void CARDClose(CardFile*);                                    // CARDClose
int CARDWrite(CardFile*, void* buf, int len, int offset);    // CARDWrite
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
// Write a fresh save block to the memory card in slot `chan`: the 32-character title (+0xf4) is the name padded
// with spaces; the card file +0x64 is opened (a missing file leaves state 0); the banner file +0x60 is loaded and
// its data after the first 0x20 bytes copied into the zeroed 0x2000-byte block +0x68, followed by the title; the
// header gets the tag 0xabbeabbe, the word count and the XOR checksum of those words; the block is written. The
// slot's state (+0x6c) is set from the card result and returned.
extern "C" int fn_801ADDC8(MemoryCard* s, int chan, const char* title)
{
    CardStat stat;                       // unused, as in the sibling fn_801ADA44
    s->hasComment = 1;
    for (int i = 0; i < 0x20; i++) {
        if (i < strlen(title)) s->comment.text[i] = title[i];
        else s->comment.text[i] = ' ';
    }
    int err = CARDOpen(chan, s->name, &s->file);
    if (err != 0) {
        if (err == -4) {
            s->results[chan] = 0;
            return 0;
        }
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
    text->comment = s->comment;
    hdr->sum = hdr->Sum();
    err = CARDWrite(&s->file, s->work, 0x2000, 0);
    if (err != 0) {
        CARDClose(&s->file);
        CARDUnmount(chan);
    }
    MemFree(img);
    int r = MemoryCard__TranslateCardResult(s, err);
    s->results[chan] = r;
    return r;
}
