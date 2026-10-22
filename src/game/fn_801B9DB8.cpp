#include "port/types.h"
struct Blk { S32 a, b; GP(Blk) next; S32 c; char pad[8]; S32 d; char pad2[0xc]; };
extern "C" {
extern Blk lbl_803D4900[4]; extern char lbl_803D49A0[];
extern S32 lbl_80405F2C; extern GP(Blk) lbl_80405F30; extern S32 lbl_80405F34;
void fn_8019DD28(void*);
}
extern "C" void fn_801B9DB8() {
    fn_8019DD28(lbl_803D49A0);
    int i;
    for (i = 0; i < 4; i++) {
        lbl_803D4900[i].c = 0;
        lbl_803D4900[i].d = 0;
        lbl_803D4900[i].a = 0;
        lbl_803D4900[i].b = 0;
        if (i == 3) *(GP(Blk)*)((char*)&lbl_803D4900[0].next + 0x78) = 0;
        else lbl_803D4900[i].next = &lbl_803D4900[i + 1];
    }
    lbl_80405F2C = 0;
    lbl_80405F30 = lbl_803D4900;
    lbl_80405F34 = 0;
}
