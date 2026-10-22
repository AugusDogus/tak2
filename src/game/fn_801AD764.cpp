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
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
S32 fn_801ADA44(char* o, S32 chan, S32 size);        // create the save file
int fn_801AE11C(char*, int);             // card error -> save state
S32 fn_8031A75C(S32 chan, const char* name, void* fileInfo);       // CARDOpen
S32 fn_8031A878(void* fileInfo);                                    // CARDClose
S32 fn_8031B414(void* fileInfo, void* buf, S32 len, S32 offset);    // CARDWrite
S32 CARDUnmount(S32 chan);
long long OSGetTime(void);
void* memcpy(void*, const void*, unsigned);
}
struct Saver { char pad[0xc]; VS5(a) virtual S32 Blocks(S32 bytes); };
// Write the save data (buf, preceded by its 0x20-byte header) to the memory card in slot `chan`: the file is
// opened (created first when missing); the header gets the version +8, the tag 0xabadfade and the current time;
// the data is written in chunks of up to 8 blocks of 0x2000 bytes from offset 0x2000 through the transfer buffer
// +0x68, the last chunk ending with a copy of the header. The slot's state (+0x6c) becomes 0xd on success
// (returns 0), else the state for the card error (returned).
extern "C" int fn_801AD764(char* s, S32 chan, char* buf, S32 size)
{
    S32 err = fn_8031A75C(chan, (char*)F(GP(char), s, 0x64), s + 0x74);
    if (err == -4) {
        S32 r = fn_801ADA44(s, chan, size);
        if (r != 0) {
            F(S32, s, 0x6c + chan * 4) = r;
            return r;
        }
    } else if (err != 0) {
        int r = fn_801AE11C(s, err);
        F(S32, s, 0x6c + chan * 4) = r;
        return r;
    }
    S32 blocks = ((Saver*)s)->Blocks(((size + 7) & ~7) + 0x40);
    char* hdr = buf - 0x20;
    F(U32, hdr, 0xc) = F(U32, s, 8);
    F(U32, hdr, 8) = 0xabadfade;
    long long t = OSGetTime();
    F(U32, hdr, 0) = (U32)((unsigned long long)t >> 32);
    F(U32, hdr, 4) = (U32)t;
    char* src = hdr;
    S32 off = 0x2000;
    bool failed = false;
    while (blocks != 0) {
        S32 n = 8;
        if (blocks < 8) n = blocks;
        S32 bytes = n << 13;
        memcpy(F(GP(char), s, 0x68), src, (unsigned)bytes);
        if (n == blocks) {
            char* d = F(GP(char), s, 0x68) + (bytes - 0x20);
            for (int k = 0; k < 8; k++) F(U32, d, k * 4) = F(U32, hdr, k * 4);
        }
        err = fn_8031B414(s + 0x74, F(GP(char), s, 0x68), bytes, off);
        if (err != 0) {
            failed = true;
            break;
        }
        off += bytes;
        src += bytes;
        blocks -= n;
    }
    fn_8031A878(s + 0x74);
    CARDUnmount(chan);
    if (!failed && err == 0) {
        F(S32, s, 0x6c + chan * 4) = 0xd;
        return 0;
    }
    int r = fn_801AE11C(s, err);
    F(S32, s, 0x6c + chan * 4) = r;
    return r;
}
