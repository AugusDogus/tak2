#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0,0x92000074=1,0x92000084=0,0x92000058=2,0x9200005c=2,0x92000060=12,0x92000064=6,0x9200007c=0x92800000,0x92000080=0xa0,0x92000054=3,0x92000004=0x41424344,0x92000008=0x45464748,0x9200000c=0x494a4b4c,0x92000010=0x4d4e4f50,0x92000014=0x51525354,0x80405914=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=1,0x92000074=1,0x92000084=0,0x92000058=2,0x9200005c=2,0x92000060=12,0x92000064=6,0x9200007c=0x92800000,0x92000080=0xa0,0x92000054=20,0x92000004=0x41424344,0x92000008=0x45464748,0x9200000c=0x494a4b4c,0x92000010=0x4d4e4f50,0x92000014=0x51525354
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=2,0x92000074=1,0x92000084=0,0x92000058=2,0x9200005c=2,0x92000060=12,0x92000064=6,0x9200007c=0x92800000,0x92000080=0xa0,0x92000054=0,0x92000004=0x41424344,0x92000008=0x45464748,0x9200000c=0x494a4b4c,0x92000010=0x4d4e4f50,0x92000014=0x51525354,0x80405914=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0,0x92000074=1,0x92000084=0,0x92000058=2,0x9200005c=2,0x92000060=5,0x92000064=6,0x9200007c=0x92800000,0x92000080=0xa0,0x92000054=3,0x92000004=0x41424344,0x92000008=0x45464748,0x9200000c=0x494a4b4c,0x92000010=0x4d4e4f50,0x92000014=0x51525354,0x80405914=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0,0x92000074=1,0x92000084=0,0x92000058=2,0x9200005c=2,0x92000060=2,0x92000064=6,0x9200007c=0x92800000,0x92000080=0xa0,0x92000054=3,0x92000004=0x41424344,0x92000008=0x45464748,0x9200000c=0x494a4b4c,0x92000010=0x4d4e4f50,0x92000014=0x51525354,0x80405914=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0,0x92000074=1,0x92000084=0,0x92000058=2,0x9200005c=2,0x92000060=1,0x92000064=6,0x9200007c=0x92800000,0x92000080=0xa0,0x92000054=0,0x92000004=0x41424344,0x92000008=0x45464748,0x9200000c=0x494a4b4c,0x92000010=0x4d4e4f50,0x92000014=0x51525354,0x80405914=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000074=1,0x92000084=0,0x92000000=0xffffffff
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000074=1,0x92000084=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000074=0
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_ZEROBSS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Con { char pad[8]; VS1(a) virtual void Begin(); virtual void Dirty(int, int, int, int); };
extern "C" {
extern GP(Con) lbl_80405914;
extern GP(unsigned char) lbl_803A96CC[];
}
extern "C" void fn_802C6488(char* o)
{
    if (F(int, o, 0x74) == 0)
        return;
    if (F(int, o, 0x84) != 0)
        return;
    int left = F(int, o, 0x58);
    int top = F(int, o, 0x5c);
    int w = F(int, o, 0x60) - left;
    char* row0 = F(char*, o, 0x7c) + (left - 1) * 2;
    int rowOff = (top - 1) * 0xa0;
    int adj = F(int, o, 0x80) - (w + 2) * 2;
    int inner = w - 4;
    char* p = row0 + rowOff;
    if (F(int, o, 0) == -1)
        return;
    if (lbl_80405914)
        lbl_80405914->Begin();
    unsigned char* cs = lbl_803A96CC[F(int, o, 0)];
    row0[rowOff] = cs[0];
    p[1] = 0xf;
    p += 2;
    if (F(int, o, 0x54) > 0 && inner > 0) {
        unsigned char* c8 = lbl_803A96CC[F(int, o, 0)];
        p[1] = 0xf;
        p[0] = c8[8];
        p += 2;
        p[0] = 0x20;
        p[1] = 0xf;
        p += 2;
        int n = inner;
        if (F(int, o, 0x54) < inner)
            n = F(int, o, 0x54);
        for (int k = 0; k < n; k++) {
            p[1] = 0xf;
            p[0] = F(unsigned char, o + 4, k);
            p += 2;
        }
        p[1] = 0xf;
        p[0] = 0x20;
        p += 2;
        p[0] = lbl_803A96CC[F(int, o, 0)][9];
        p[1] = 0xf;
        p += 2;
        int fill = inner - F(int, o, 0x54);
        if (fill > 0) {
            for (int k = fill; k != 0; k--) {
                p[1] = 0xf;
                p[0] = lbl_803A96CC[F(int, o, 0)][1];
                p += 2;
            }
        }
    } else if (w > 0) {
        for (int k = 0; k < w; k++) {
            p[0] = lbl_803A96CC[F(int, o, 0)][1];
            p[1] = 0xf;
            p += 2;
        }
    }
    p[0] = lbl_803A96CC[F(int, o, 0)][2];
    p[1] = 0xf;
    p += 2;
    p += adj;
    int h = F(int, o, 0x64) - F(int, o, 0x5c);
    for (int r = 0; r < h; r++) {
        p[0] = lbl_803A96CC[F(int, o, 0)][3];
        p[1] = 0xf;
        p += (w + 1) * 2;
        p[0] = lbl_803A96CC[F(int, o, 0)][4];
        p[1] = 0xf;
        p += 2;
        p += adj;
    }
    p[0] = lbl_803A96CC[F(int, o, 0)][5];
    p[1] = 0xf;
    p += 2;
    if (w > 0) {
        for (int k = 0; k < w; k++) {
            p[0] = lbl_803A96CC[F(int, o, 0)][6];
            p[1] = 0xf;
            p += 2;
        }
    }
    p[0] = lbl_803A96CC[F(int, o, 0)][7];
    p[1] = 0xf;
    if (lbl_80405914)
        lbl_80405914->Dirty(0, 0, 0x4f, 0x2a);
}
