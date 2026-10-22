#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
S32 fn_8031A75C(S32 chan, const char* name, void* fileInfo);       // CARDOpen
S32 fn_8031A878(void* fileInfo);                                    // CARDClose
S32 fn_8031B098(void* fileInfo, void* buf, S32 len, S32 offset);    // CARDRead
S32 fn_8031B850(S32 chan, S32 fileNo, void* stat);                  // CARDGetStatus   out a3=27
S32 CARDUnmount(S32 chan);
int fn_801AE11C(char*, int);             // card error -> save state
void* memcpy(void*, const void*, unsigned);
}
struct Saver { char pad[0xc]; VS5(a) virtual S32 Blocks(S32 bytes); };   // 0x2000-byte blocks needed for a size
// Load a save file from memory card `chan` into dst (len bytes). The file starts with a 0x20-byte header inside the
// first 0x2000 block of the work buffer (o+0x68): magic 0xabbeabbe at +0xc, word count at +0x10 and their xor at +8.
// The data area starts in the second block and must begin and end with the same 0x20-byte stamp (game code o+8,
// magic 0xabadfade, two more words). Data is then read up to 8 blocks at a time. The slot's state goes to
// o+0x6c[chan] (13 = loaded); returns 0, 7 for a damaged file, or the mapped card error.
extern "C" S32 fn_801AD384(char* o, S32 chan, char* dst, S32 len)
{
    char* fi = o + 0x74;
    S32 r = fn_8031A75C(chan, F(GP(char), o, 0x64), fi);
    if (r == 0) {
        len += 0x20;
        S32 blocks = ((Saver*)o)->Blocks(len);
        fn_8031B098(fi, F(GP(void), o, 0x68), 0x2000, 0);
        char* hdr = F(GP(char), o, 0x68);
        if (F(U32, hdr, 0xc) != 0xabbeabbe)
            return 7;
        U32 n = F(U32, hdr, 0x10);
        if (n > 0x7f8)
            return 7;
        U32 x = 0;
        for (U32 i = 0; i < n; i++)
            x ^= F(U32, hdr, 0x20 + i * 4);
        if (F(U32, hdr, 8) != x)
            return 7;
        PORT_TEMP0(U32, stat[27]);
        r = fn_8031B850(chan, F(S32, o, 0x78), stat);
        if (r == 0) {
            S32 fileBlocks = ((Saver*)o)->Blocks((S32)stat[8]);
            r = fn_8031B098(fi, F(GP(void), o, 0x68), 0x2000, 0x2000);
            U32 head[8], tail[8];
            if (r == 0) {
                for (int i = 0; i < 8; i++)
                    head[i] = F(U32, F(GP(char), o, 0x68), i * 4);
                r = fn_8031B098(fi, F(GP(void), o, 0x68), 0x2000, (fileBlocks - 1) << 13);
            }
            if (r == 0) {
                for (int i = 0; i < 8; i++)
                    tail[i] = F(U32, F(GP(char), o, 0x68), 0x1fe0 + i * 4);
                if (head[3] != F(U32, o, 8) || tail[3] != head[3] || head[2] != 0xabadfade || tail[2] != head[2] || head[0] != tail[0] || head[1] != tail[1]) {
                    fn_8031A878(fi);
                    CARDUnmount(chan);
                    return 7;
                }
                char* out = dst - 0x20;
                S32 off = 0x2000;
                while (blocks != 0) {
                    S32 nb = blocks < 8 ? blocks : 8;
                    S32 size = nb << 13;
                    r = fn_8031B098(fi, F(GP(void), o, 0x68), size, off);
                    if (r != 0)
                        break;
                    S32 take = size < len ? size : len;
                    memcpy(out, F(GP(void), o, 0x68), take);
                    out += take;
                    off += size;
                    len -= take;
                    blocks -= nb;
                }
                fn_8031A878(fi);
                CARDUnmount(chan);
                if (r == 0) {
                    F(S32, o, 0x6c + chan * 4) = 0xd;
                    return 0;
                }
                S32 v = fn_801AE11C(o, r);
                F(S32, o, 0x6c + chan * 4) = v;
                return v;
            }
        }
        fn_8031A878(fi);
        CARDUnmount(chan);
    }
    S32 v = fn_801AE11C(o, r);
    F(S32, o, 0x6c + chan * 4) = v;
    return v;
}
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
