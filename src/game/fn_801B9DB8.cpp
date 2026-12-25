// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct HeapEntry {
    S32 f0;
    S32 f4;
    GP(struct HeapEntry) next;
    S32 fC;
    char pad[8];
    S32 f18;
    char pad2[12];
} HeapEntry;
void fn_8019DD28(void*);
extern char lbl_803D49A0[];
extern HeapEntry lbl_803D4900[4];
extern S32 lbl_80405F2C;
extern GP(HeapEntry) lbl_80405F30;
extern S32 lbl_80405F34;
}
extern "C" void fn_801B9DB8(void)
{
    fn_8019DD28(lbl_803D49A0);
    for (int i = 0; i < 4; i++) {
        lbl_803D4900[i].fC = 0;
        lbl_803D4900[i].f18 = 0;
        lbl_803D4900[i].f0 = 0;
        lbl_803D4900[i].f4 = 0;
        if (i == 3) {
            lbl_803D4900[i].next = 0;
        } else {
            lbl_803D4900[i].next = &lbl_803D4900[i + 1];
        }
    }
    lbl_80405F34 = 0;
    lbl_80405F30 = lbl_803D4900;
    lbl_80405F2C = 0;
}
