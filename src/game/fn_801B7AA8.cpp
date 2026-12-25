#include "port/types.h"
extern "C" {
extern int lbl_804055E0, lbl_804055E4, lbl_804055EC; extern GP(void) lbl_804055E8;
void* MemAlloc(int, int);
void* memset(void*, int, unsigned);
void fn_801B7C3C(int);
}
extern "C" int FileStream__InitializePools(int nA, int nB, int mode) {
    int szA = nA * 0x28;
    lbl_804055E4 = nA;
    if (szA) {
        if (!(lbl_804055E0 = (int)MemAlloc(szA, 8))) return 0;
        memset((void*)lbl_804055E0, 0, szA);
    }
    int szB = nB * 0x18;
    lbl_804055EC = nB;
    if (!(lbl_804055E8 = MemAlloc(szB, 8))) return 0;
    memset(lbl_804055E8, 0, szB);
    fn_801B7C3C(mode);
    return 1;
}
