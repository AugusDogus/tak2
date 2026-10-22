#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000,fn_80190E70=6 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x00040002,0x92000004=0x41424344,0x92000008=0x45460000,0x9200000c=0x3f800000,0x92000010=0x40000000
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000,fn_80190E70=6 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x00050002,0x92000004=0x41424344,0x92000008=0x45460000,0x9200000c=0x3f800000,0x92000010=0x40000000
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000,fn_80190E70=6 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x00060002,0x92000004=0x41424344,0x92000008=0x45460000,0x9200000c=0x3f800000,0x92000010=0x40000000
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000,fn_80190E70=6 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x00070002,0x92000004=0x41424344,0x92000008=0x45460000,0x9200000c=0x3f800000,0x92000010=0x40000000
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000,fn_80190E70=6 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x00080002,0x92000004=0x41424344,0x92000008=0x45460000,0x9200000c=0x3f800000,0x92000010=0x40000000
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000,fn_80190E70=6 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x00090002,0x92000004=0,0x92000008=0x45460000,0x9200000c=0x3f800000,0x92000010=0x40000000
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000,fn_80190E70=6 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x000a0002,0x92000004=0x41424344,0x92000008=0x45460000,0x9200000c=0x3f800000,0x92000010=0x40000000
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000,fn_80190E70=6 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x000b0002,0x92000004=0x41424344,0x92000008=0x45460000,0x9200000c=0x3f800000,0x92000010=0x40000000
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000,fn_80190E70=6 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x000c0002,0x92000004=0x41424344,0x92000008=0x45460000,0x9200000c=0x3f800000,0x92000010=0x40000000
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000,fn_80190E70=6 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x000d0002,0x92000004=0x41424344,0x92000008=0x45460000,0x9200000c=0x3f800000,0x92000010=0x40000000
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000,fn_80190E70=6 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x00030002,0x92000004=0x41424344,0x92000008=0x45460000,0x9200000c=0x3f800000,0x92000010=0x40000000
// ppcdiff-run: PPC_RET=fn_801C66B0=0x92100000 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x00090002,0x92000004=7
// ppcdiff-run: PPC_RET=fn_801C66B0=0 PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0x00050002
// ppcdiff-run: PPC_POKE=0x804056a8=0x92000000,0x804056ac=0x92300000,0x92000000=0
// ppcdiff-run: PPC_POKE=0x804056a8=0x92000000,0x804056ac=0
// ppcdiff-run: PPC_POKE=0x804056a8=0
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
extern "C" {
extern GP(char) lbl_804056A8;               // script blob cursor
extern GP(char) lbl_804056AC;               // current group
void fn_801C676C(void);                  // consume group records
char* fn_801C66B0(char*, unsigned);      // group target by index
void fn_80190DEC(char*, const char*);    // strcpy
int fn_80190E70(const char*);            // strlen
void* Copy(void*, const void*, unsigned) asm("memcpy");
}
// Read one value record (type << 16 | index) into the current group's target.
extern "C" int fn_801C68EC(void)
{
    if (!lbl_804056A8) return 0;
    fn_801C676C();
    if (!lbl_804056AC) return 0;
    unsigned w = *(U32*)lbl_804056A8;
    if (!w) return 1;
    lbl_804056A8 += 4;
    int type = w >> 16;
    char* t = fn_801C66B0(lbl_804056AC, w & 0xffff);
    if (!t) return 0;
    switch (type) {
    case 4:
        *(F32*)t = *(F32*)lbl_804056A8;
        lbl_804056A8 += 4;
        break;
    case 5:
        *(S32*)t = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        break;
    case 6:
        *(S32*)t = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        break;
    case 7: {
        int x = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        *(S16*)t = x;
        break;
    }
    case 8: {
        int x = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        *(char*)t = x;
        break;
    }
    case 9: {
        int x = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        int b = 1;
        if (!x) b = 0;
        *(S32*)t = b;
        break;
    }
    case 10:
        fn_80190DEC(t, lbl_804056A8);
        lbl_804056A8 += (fn_80190E70(lbl_804056A8) + 4) & ~3;
        break;
    case 11:
        Copy(t, lbl_804056A8, 0xc);
        lbl_804056A8 += 0xc;
        break;
    case 12:
        Copy(t, lbl_804056A8, 0x40);
        lbl_804056A8 += 0x40;
        break;
    case 13:
        Copy(t, lbl_804056A8, 0x24);
        lbl_804056A8 += 0x24;
        break;
    }
    return 1;
}
