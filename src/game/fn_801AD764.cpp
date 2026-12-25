// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B414=0 PPC_VRET=3 PPC_ARGS=a2=1
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B414=0 PPC_VRET=8 PPC_ARGS=a2=0
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B414=0 PPC_VRET=11 PPC_ARGS=a2=1
// ppcdiff-run: PPC_RET=fn_8031A75C=0 PPC_RETSEQ=fn_8031B414=0/-5 PPC_VRET=11 PPC_ARGS=a2=1
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_8031B414=0 PPC_VRET=0 PPC_ARGS=a2=1
// ppcdiff-run: PPC_RET=fn_8031A75C=-4,fn_801ADA44=0,fn_8031B414=0 PPC_VRET=2 PPC_ARGS=a2=1
// ppcdiff-run: PPC_RET=fn_8031A75C=-4,fn_801ADA44=0,fn_8031B414=0 PPC_VRET=0 PPC_ARGS=a2=0
// ppcdiff-run: PPC_RET=fn_8031A75C=-4,fn_801ADA44=7 PPC_ARGS=a2=1
// ppcdiff-run: PPC_RET=fn_8031A75C=-3 PPC_ARGS=a2=1
// ppcdiff-plain: off the block count comes from a virtual call (random); the runs set it
#include "port/types.h"
#include "game/vtab.h"
// 0x20-byte stamp in front of the save data, copied to the end of the last block
struct Stamp {
    long long time;
    U32 magic, version;
    S32 pad[4];
};
struct CardFile { S32 chan, fileNo; char pad8[0xc]; };
struct CardBase {
    S32 m0, m4;
    U32 version;                         // +8
    VS5(a) virtual int Blocks(int bytes);      // vptr at +0xc: 0x2000-byte blocks needed for a size
};
struct MemoryCard : CardBase {
    char pad10[0x5c - 0x10];
    S32 m5c, m60;
    GP(char) name;                       // +0x64
    GP(char) work;                       // +0x68 transfer buffer
    S32 results[2];                      // +0x6c state per slot
    CardFile file;                       // +0x74
};
extern "C" {
int fn_801ADA44(MemoryCard* o, int chan, int size);     // create the save file
int fn_801AE11C(MemoryCard*, int);                      // card error -> save state
int fn_8031A75C(int chan, const char* name, CardFile*);        // CARDOpen
void fn_8031A878(CardFile*);                                    // CARDClose
int fn_8031B414(CardFile*, void* buf, int len, int offset);    // CARDWrite
int CARDUnmount(int chan);
long long OSGetTime(void);
void* memcpy(void*, const void*, unsigned);
}
static inline int Min(int a, int b) { if (a < b) return a; return b; }
// Write the save data (buf, preceded by its 0x20-byte header) to the memory card in slot `chan`: the file is
// opened (created first when missing); the header gets the version +8, the tag 0xabadfade and the current time;
// the data is written in chunks of up to 8 blocks of 0x2000 bytes from offset 0x2000 through the transfer buffer
// +0x68, the last chunk ending with a copy of the header. The slot's state (+0x6c) becomes 0xd on success
// (returns 0), else the state for the card error (returned).
extern "C" int fn_801AD764(MemoryCard* s, int chan, char* buf, int size)
{
    int err = fn_8031A75C(chan, s->name, &s->file);
    if (err == -4) {
        int r = fn_801ADA44(s, chan, size);
        if (r != 0) {
            s->results[chan] = r;
            return r;
        }
    } else if (err != 0) {
        int r = fn_801AE11C(s, err);
        s->results[chan] = r;
        return r;
    }
    int blocks = s->Blocks(((size + 7) & ~7) + 0x40);
    char* src = buf - 0x20;
    Stamp* stamp = (Stamp*)src;
    stamp->version = s->version;
    stamp->magic = 0xabadfade;
    stamp->time = OSGetTime();
    int off = 0x2000;
    while (blocks != 0) {
        int n = Min(blocks, 8);
        int bytes = n << 13;
        memcpy(s->work, src, bytes);
        if (n == blocks) {
            int last = bytes - sizeof(Stamp);
            *(Stamp*)(s->work + last) = *stamp;
        }
        err = fn_8031B414(&s->file, s->work, bytes, off);
        if (err != 0) {
            fn_8031A878(&s->file);
            CARDUnmount(chan);
            int r = fn_801AE11C(s, err);
            s->results[chan] = r;
            return r;
        }
        src += bytes;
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
