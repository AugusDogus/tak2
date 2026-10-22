#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
S32 fn_8031AC24(S32 chan, const char* name, U32 size, void* fileInfo);   // CARDCreate
S32 fn_8031B414(void* fileInfo, void* buf, S32 len, S32 offset);         // CARDWrite
S32 fn_8031B850(S32 chan, S32 fileNo, void* stat);                       // CARDGetStatus   out a3=27
S32 fn_8031BAD8(S32 chan, S32 fileNo, void* stat);                       // CARDSetStatus   in a3=27
S32 CARDUnmount(S32 chan);
int fn_801AE11C(char*, int);             // card error -> save state
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_801BAC74(void*);                 // heap free
void* fn_801BF5C4(char*, int, int);      // open a file stream
int fn_801BF94C(void*);                  // stream size
void fn_801BFBC8(void*, char*, int);     // stream read
void fn_801BF868(void*);                 // stream close
void fn_801BF510(void*, int);            // stream dtor
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, unsigned);
}
struct Saver { char pad[0xc]; VS5(a) virtual S32 Blocks(S32 bytes); };   // 0x2000-byte blocks needed for a size
// Create the save file on memory card `chan` for `size` bytes of data. The file gets the header block (magic
// 0xabbeabbe at +0xc, word count at +0x10, xor at +8; body = the banner / icon file o+0x60 from its +0x20 on, with the
// 0x20-byte comment from o+0xf4 at +0x40 when o+0x114) and an empty-data marker block (0x00badbad, -1). The card
// status then points at the comment (+0x20) and icons (+0x60), with banner format and icon formats / speeds taken
// from the first bytes of the banner file. The slot state goes to o+0x6c[chan].
extern "C" S32 fn_801ADA44(char* o, S32 chan, S32 size)
{
    char* fi = o + 0x74;
    S32 blocks = ((Saver*)o)->Blocks(((size + 7) & ~7) + 0x40);
    S32 r = fn_8031AC24(chan, F(GP(char), o, 0x64), (U32)(blocks + 1) << 13, fi);
    PORT_TEMP0(U8, stat[0x6c]);
    if (r != 0) {
        CARDUnmount(chan);
    } else {
        r = fn_8031B850(chan, F(S32, o, 0x78), stat);
    }
    if (r != 0) {
        S32 v = fn_801AE11C(o, r);
        F(S32, o, 0x6c + chan * 4) = v;
        return v;
    }
    void* strm = fn_801BF5C4(F(GP(char), o, 0x60), 0, 0);
    S32 len = fn_801BF94C(strm);
    char* img = fn_801BA0CC(len, 0x20);
    fn_801BFBC8(strm, img, len);
    fn_801BF868(strm);
    if (strm != 0)
        fn_801BF510(strm, 3);
    memset(F(GP(void), o, 0x68), 0, 0x2000);
    char* hdr = F(GP(char), o, 0x68);
    F(U32, hdr, 0xc) = 0xabbeabbe;
    F(U32, hdr, 0x10) = (U32)(len + 3) >> 2;
    memcpy(hdr + 0x20, img + 0x20, len - 0x20);
    if (F(S32, o, 0x114) != 0) {
        for (int i = 0; i < 8; i++)
            F(U32, hdr, 0x40 + i * 4) = F(U32, o, 0xf4 + i * 4);
    }
    {
        U32 n = F(U32, hdr, 0x10), x = 0;
        for (U32 i = 0; i < n; i++)
            x ^= F(U32, hdr, 0x20 + i * 4);
        F(U32, hdr, 8) = x;
    }
    char* blank = F(GP(char), o, 0x68) + 0x2000;
    F(U32, blank, 0xc) = 0x00badbad;
    F(S32, blank, 8) = -1;
    r = fn_8031B414(fi, F(GP(void), o, 0x68), 0x4000, 0);
    if (r == 0) {
        F(U32, stat, 0x38) = 0x20;       // comment address
        F(U32, stat, 0x30) = 0x60;       // icon address
        U8 b = (U8)((F(U8, stat, 0x2e) & 0xfc) | F(U8, img, 0));
        F(U8, stat, 0x2e) = b;
        F(U8, stat, 0x2e) = (U8)((b & 0xfb) | F(U8, img, 2));
        const U8* frames = (const U8*)img + 3;
        S32 used = 0;
        if (frames[0] != 0) {
            S32 i = 0;
            do {
                i++;
                used++;
                if (i > 7)
                    break;
            } while (frames[i] != 0);
        }
        for (S32 i = 0; i < 8; i++) {
            U16 fmt = F(U16, stat, 0x34);
            fmt = (U16)(fmt & ~(3u << (2 * i)));
            if (i < used)
                fmt = (U16)(fmt | (1u << (2 * i)));
            F(U16, stat, 0x34) = fmt;
            U16 spd = F(U16, stat, 0x36);
            F(U16, stat, 0x36) = (U16)((spd & ~(3u << (2 * i))) | ((U32)frames[i] << (2 * i)));
        }
        r = fn_8031BAD8(chan, F(S32, o, 0x78), stat);
    }
    fn_801BAC74(img);
    S32 v = fn_801AE11C(o, r);
    F(S32, o, 0x6c + chan * 4) = v;
    return v;
}
// ppcdiff-run: PPC_RET=fn_8031AC24=-9 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x1234 PPC_POKE=a1+0x68=0x92600000,a1+0x60=0x92610000,a1+0x64=0x92620000,a1+0x78=3
// ppcdiff-run: PPC_RET=fn_8031AC24=0,fn_8031B850=-3 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=1,a3=0x1234 PPC_POKE=a1+0x68=0x92600000,a1+0x60=0x92610000,a1+0x64=0x92620000,a1+0x78=3
// ppcdiff-run: PPC_RET=fn_8031AC24=0,fn_8031B850=0,fn_801BF5C4=0x92800000,fn_801BF94C=0x48,fn_801BA0CC=0x92700000,fn_8031B414=0,fn_8031BAD8=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=1,a3=0x1234 PPC_POKE=a1+0x68=0x92600000,a1+0x60=0x92610000,a1+0x64=0x92620000,a1+0x78=3,0x92700000=0x01020300,0x92700004=0x02010000,a1+0x114=0
// ppcdiff-run: PPC_RET=fn_8031AC24=0,fn_8031B850=0,fn_801BF5C4=0,fn_801BF94C=0x48,fn_801BA0CC=0x92700000,fn_8031B414=0,fn_8031BAD8=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=1,a3=0x1234 PPC_POKE=a1+0x68=0x92600000,a1+0x60=0x92610000,a1+0x64=0x92620000,a1+0x78=3,0x92700000=0x00000000,0x92700004=0,a1+0x114=1
// ppcdiff-run: PPC_RET=fn_8031AC24=0,fn_8031B850=0,fn_801BF5C4=0x92800000,fn_801BF94C=0x48,fn_801BA0CC=0x92700000,fn_8031B414=0,fn_8031BAD8=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=1,a3=0x1234 PPC_POKE=a1+0x68=0x92600000,a1+0x60=0x92610000,a1+0x64=0x92620000,a1+0x78=3,0x92700000=0x01010101,0x92700004=0x01010100,a1+0x114=0
// ppcdiff-run: PPC_RET=fn_8031AC24=0,fn_8031B850=0,fn_801BF5C4=0x92800000,fn_801BF94C=0x48,fn_801BA0CC=0x92700000,fn_8031B414=0,fn_8031BAD8=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x1234 PPC_POKE=a1+0x68=0x92600000,a1+0x60=0x92610000,a1+0x64=0x92620000,a1+0x78=3,0x92700000=0x03000002,0x92700004=0x02020202,a1+0x114=1
// ppcdiff-run: PPC_RET=fn_8031AC24=0,fn_8031B850=0,fn_801BF5C4=0x92800000,fn_801BF94C=0x48,fn_801BA0CC=0x92700000,fn_8031B414=0,fn_8031BAD8=0 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x1234 PPC_POKE=a1+0x68=0x92600000,a1+0x60=0x92610000,a1+0x64=0x92620000,a1+0x78=3,0x92700000=0x02000001,0x92700004=0x01010101,a1+0x114=0
// ppcdiff-run: PPC_RET=fn_8031AC24=0,fn_8031B850=0,fn_801BF5C4=0x92800000,fn_801BF94C=0x48,fn_801BA0CC=0x92700000,fn_8031B414=-5 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x1234 PPC_POKE=a1+0x68=0x92600000,a1+0x60=0x92610000,a1+0x64=0x92620000,a1+0x78=3,0x92700000=0x01020300,a1+0x114=1
// ppcdiff-run: PPC_RET=fn_8031AC24=0,fn_8031B850=0,fn_801BF5C4=0x92800000,fn_801BF94C=0x20,fn_801BA0CC=0x92700000,fn_8031B414=0,fn_8031BAD8=-2 PPC_VRET=2 PPC_ARGS=a1=0x92500000,a2=0,a3=0x1234 PPC_POKE=a1+0x68=0x92600000,a1+0x60=0x92610000,a1+0x64=0x92620000,a1+0x78=3,0x92700000=0x01020300,a1+0x114=0,0x92600010=0
