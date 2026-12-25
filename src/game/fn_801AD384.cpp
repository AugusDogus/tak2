// ppcdiff-run: PPC_RET=fn_8031A75C=-3 PPC_ARGS=a1=0x92500000,a2=0,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=1 PPC_ARGS=a1=0x92500000,a2=0,a3=0x92700000,a4=0x21000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=3 PPC_ARGS=a1=0x92500000,a2=1,a3=0x92700000,a4=0x21000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=8 PPC_ARGS=a1=0x92500000,a2=1,a3=0x92700000,a4=0x21000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=9 PPC_ARGS=a1=0x92500000,a2=0,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=17 PPC_ARGS=a1=0x92500000,a2=1,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=-5,fn_8031B098=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=1,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0 PPC_RETSEQ=fn_8031B098=0/-5 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0 PPC_RETSEQ=fn_8031B098=0/0/-5 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0 PPC_RETSEQ=fn_8031B098=0/0/0/-5 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0 PPC_RETSEQ=fn_8031B098=0/0/0/0/-5 PPC_VRET=20 PPC_ARGS=a1=0x92500000,a2=1,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe,0x9260000c=0x1
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe,0x92600010=0x7f9
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=1,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe,0x92600008=0x5
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe,a1+8=0x1
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0x1
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=1,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fec=0xabbeabbe,0x92601fe8=0x1
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=1,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe,0x92601fe0=0x1
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600010=1,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe,0x92601fe4=0x1
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B850=0,fn_8031B098=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=1,a3=0x92700000,a4=0x3000 PPC_POKE=a1+0x68=0x92600000,a1+8=0xabbeabbe,0x9260000c=0xabbeabbe,0x92600020=0xabadfade,0x92600008=0xabadfade,0x92600000=0x11,0x92600004=0x22,0x92601fe0=0x11,0x92601fe4=0x22,0x92601fe8=0xabadfade,0x92601fec=0xabbeabbe,0x92600010=0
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
int fn_801AE11C(MemoryCard*, int);                      // card error -> save state
int fn_8031A75C(int chan, const char* name, CardFile*);        // CARDOpen
void fn_8031A878(CardFile*);                                    // CARDClose
int fn_8031B098(CardFile*, void* buf, int len, int offset);    // CARDRead
int fn_8031B850(int chan, int fileNo, CardStat*);              // CARDGetStatus   out a3=27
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
    int err = fn_8031A75C(chan, s->name, &s->file);
    if (err != 0) {
        int r = fn_801AE11C(s, err);
        s->results[chan] = r;
        return r;
    }
    size += sizeof(Stamp);
    int blocks = s->Blocks(size);
    err = fn_8031B098(&s->file, s->work, 0x2000, 0);
    CardHeader* hdr = (CardHeader*)s->work;
    if (hdr->magic != 0xabbeabbe) return 7;
    if (hdr->count > sizeof(hdr->data) / 4) return 7;
    if (hdr->sum != hdr->Sum()) return 7;
    CardStat stat;
    err = fn_8031B850(chan, s->file.fileNo, &stat);
    if (err != 0) {
        fn_8031A878(&s->file);
        CARDUnmount(chan);
        int r = fn_801AE11C(s, err);
        s->results[chan] = r;
        return r;
    }
    int fileBlocks = s->Blocks(stat.length);
    err = fn_8031B098(&s->file, s->work, 0x2000, 0x2000);
    if (err != 0) {
        fn_8031A878(&s->file);
        CARDUnmount(chan);
        int r = fn_801AE11C(s, err);
        s->results[chan] = r;
        return r;
    }
    Stamp head = *(Stamp*)s->work;
    err = fn_8031B098(&s->file, s->work, 0x2000, (fileBlocks - 1) << 13);
    if (err != 0) {
        fn_8031A878(&s->file);
        CARDUnmount(chan);
        int r = fn_801AE11C(s, err);
        s->results[chan] = r;
        return r;
    }
    Stamp tail = *(Stamp*)(s->work + 0x2000 - sizeof(Stamp));
    if (head.version != s->version || tail.version != head.version) {
        fn_8031A878(&s->file);
        CARDUnmount(chan);
        return 7;
    }
    if (head.magic != 0xabadfade || tail.magic != head.magic) {
        fn_8031A878(&s->file);
        CARDUnmount(chan);
        return 7;
    }
    if (head.time != tail.time) {
        fn_8031A878(&s->file);
        CARDUnmount(chan);
        return 7;
    }
    char* out = dst - 0x20;
    int off = 0x2000;
    while (blocks != 0) {
        int n = Min(blocks, 8);
        int bytes = n << 13;
        err = fn_8031B098(&s->file, s->work, bytes, off);
        if (err != 0) {
            fn_8031A878(&s->file);
            CARDUnmount(chan);
            int r = fn_801AE11C(s, err);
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
    fn_8031A878(&s->file);
    CARDUnmount(chan);
    if (err != 0) {
        int r = fn_801AE11C(s, err);
        s->results[chan] = r;
        return r;
    }
    s->results[chan] = 0xd;
    return 0;
}
