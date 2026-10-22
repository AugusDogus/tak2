// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0xABCDEF12 PPC_POKE=0x80405640=3
// ppcdiff-run: PPC_ARGS=a1=0x0123456F PPC_POKE=0x80405640=1
// ppcdiff-run: PPC_ARGS=a1=0xFFFFFFFF PPC_POKE=0x80405640=0
#include "port/types.h"
extern "C" { extern S32 lbl_80405640; extern char lbl_803A6AF8[]; }
extern "C" char* fn_801B9D00(unsigned v) {
    unsigned mask = 0xf0000000;
    int sh = 28;
    char* p = lbl_803A6AF8 + lbl_80405640 * 9;
    do {
        unsigned x = v & mask;
        v = v & ~mask;
        char d = x >> sh;
        *p = d;
        *p = d > 9 ? d + 0x37 : d + 0x30;
        p++;
        sh -= 4;
        mask >>= 4;
    } while (mask);
    char* r = lbl_803A6AF8 + lbl_80405640 * 9;
    lbl_80405640++;
    if (lbl_80405640 > 3) lbl_80405640 = mask;
    return r;
}
