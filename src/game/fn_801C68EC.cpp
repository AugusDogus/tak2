#include "port/types.h"
extern "C" {
extern GP(char) lbl_804056A8;               // script blob cursor
extern GP(char) lbl_804056AC;               // current group
void fn_801C676C(void);                  // consume group records
char* fn_801C66B0(char*, unsigned);      // group target by index
int strcpy(char*, const char*);    // strcpy
int strlen(const char*);            // strlen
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
    int x;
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
        x = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        *(S16*)t = x;
        break;
    }
    case 8: {
        x = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        *(char*)t = x;
        break;
    }
    case 9: {
        x = *(S32*)lbl_804056A8;
        lbl_804056A8 += 4;
        int b = 1;
        if (!x) b = 0;
        *(S32*)t = b;
        break;
    }
    case 10:
        strcpy(t, lbl_804056A8);
        lbl_804056A8 += (strlen(lbl_804056A8) + 4) & ~3;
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
