#include "port/types.h"
extern "C" { extern S32 lbl_804058E4; int fn_802BCDF0(int a, void* b, int c, int d); }
struct T { char pad[0x14]; GP(char) p14; };
extern "C" void fn_802BDD70(char* o, int i, unsigned short id, int b6, int b7, int b8, int b9, int b10) {
    char buf[0x10];
    int one = id != 0;
    *(unsigned char*)(buf + 8) = b6;
    *(unsigned char*)(buf + 4) = one;
    *(unsigned char*)(buf + 0xd) = 0;
    *(U16*)(buf + 6) = id;
    *(unsigned char*)(buf + 0xa) = b7;
    *(unsigned char*)(buf + 0xb) = b8;
    *(unsigned char*)(buf + 0xc) = b9;
    *(unsigned char*)(buf + 9) = b10;
    int h = fn_802BCDF0(lbl_804058E4, buf, 0, 0);
    char* p = *(GP(char)*)(o + 0x14);
    *(S32*)(p + 0x30 + i * 4) = h;
    *(U16*)(*(GP(char)*)(o + 0x14) + 0x50 + i * 2) = id;
    *(unsigned char*)(*(GP(char)*)(o + 0x14) + 0x60 + i) = b7;
    *(unsigned char*)(*(GP(char)*)(o + 0x14) + 0x68 + i) = b8;
    *(unsigned char*)(*(GP(char)*)(o + 0x14) + 0x70 + i) = b9;
    *(unsigned char*)(*(GP(char)*)(o + 0x14) + 0x78 + i) = b10;
}
