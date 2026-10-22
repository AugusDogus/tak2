// ppcdiff-plain: off the checksum loop length comes from the stubbed stream size; the runs set it
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_801BF94C=0x46,fn_8031B414=0,fn_80190E70=5 PPC_ARGS=a2=1
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_801BF94C=0x40,fn_8031B414=-5,fn_80190E70=40,fn_801BF5C4=0 PPC_ARGS=a2=0
// ppcdiff-run: PPC_RET=fn_8031A75C=-4,fn_80190E70=0 PPC_ARGS=a2=1
// ppcdiff-run: PPC_RET=fn_8031A75C=-3,fn_80190E70=31 PPC_ARGS=a2=0
// ppcdiff-run: PPC_RET=fn_8031A75C=0,fn_801BF94C=0x20,fn_8031B414=0,fn_80190E70=32 PPC_ARGS=a2=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
int fn_80190E70(const char*);            // strlen
int fn_801AE11C(char*, int);             // card error -> save state
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_801BAC74(void*);                 // free
void fn_801BF510(void*, int);            // stream dtor
void* fn_801BF5C4(char*, int, int);      // open a file stream
void fn_801BF868(void* f);               // stream close
int fn_801BF94C(void*);                  // stream size
void fn_801BFBC8(void*, void*, int);     // stream read
S32 fn_8031A75C(S32 chan, const char* name, void* fileInfo);       // CARDOpen
S32 fn_8031A878(void* fileInfo);                                    // CARDClose
S32 fn_8031B414(void* fileInfo, void* buf, S32 len, S32 offset);    // CARDWrite
S32 CARDUnmount(S32 chan);
void* memcpy(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
}
// Write a fresh save block to the memory card in slot `chan`: the 32-character title (+0xf4) is the name padded
// with spaces; the card file +0x64 is opened (a missing file leaves state 0); the banner file +0x60 is loaded and
// its data after the first 0x20 bytes copied into the zeroed 0x2000-byte block +0x68, followed by the title; the
// header gets the tag 0xabbeabbe, the word count and the XOR checksum of those words; the block is written. The
// slot's state (+0x6c) is set from the card result and returned.
extern "C" int fn_801ADDC8(char* s, S32 chan, const char* name)
{
    F(S32, s, 0x114) = 1;
    for (S32 i = 0; i <= 0x1f; i++) {
        if ((U32)i < (U32)fn_80190E70(name)) F(U8, s, 0xf4 + i) = (U8)name[i];
        else F(U8, s, 0xf4 + i) = 0x20;
    }
    S32 err = fn_8031A75C(chan, (char*)F(GP(char), s, 0x64), s + 0x74);
    if (err != 0) {
        if (err == -4) {
            F(S32, s, 0x6c + chan * 4) = 0;
            return 0;
        }
        int r = fn_801AE11C(s, err);
        F(S32, s, 0x6c + chan * 4) = r;
        return r;
    }
    void* f = fn_801BF5C4(F(GP(char), s, 0x60), 0, 0);
    S32 size = fn_801BF94C(f);
    char* data = fn_801BA0CC(size, 0x20);
    fn_801BFBC8(f, data, size);
    fn_801BF868(f);
    if (f != 0) fn_801BF510(f, 3);
    memset(F(GP(char), s, 0x68), 0, 0x2000);
    char* blk = F(GP(char), s, 0x68);
    F(U32, blk, 0x10) = ((U32)size + 3) >> 2;
    F(U32, blk, 0xc) = 0xabbeabbe;
    memcpy(blk + 0x20, data + 0x20, (unsigned)(size - 0x20));
    for (int k = 0; k < 0x20; k++) F(U8, blk, 0x40 + k) = F(U8, s, 0xf4 + k);
    U32 x = 0;
    U32 n = F(U32, blk, 0x10);
    for (U32 j = 0; j < n; j++) x ^= F(U32, blk, 0x20 + j * 4);
    F(U32, blk, 8) = x;
    err = fn_8031B414(s + 0x74, F(GP(char), s, 0x68), 0x2000, 0);
    if (err != 0) {
        fn_8031A878(s + 0x74);
        CARDUnmount(chan);
    }
    fn_801BAC74(data);
    int r = fn_801AE11C(s, err);
    F(S32, s, 0x6c + chan * 4) = r;
    return r;
}
