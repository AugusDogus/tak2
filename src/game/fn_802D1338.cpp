#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80389498[];
void fn_802C68FC(void*, int);
}
#define D(p) fn_802C68FC((p), 2)
extern "C" void fn_802D1338(char* o, int flags)
{
    F(void*, o, 0xb44) = lbl_80389498;
    char* e2 = o + 0x9c4;
    if (e2 && e2 != o + 0xb44) {
        char* p = o + 0xb44;
        do {
            p -= 0x60;
            D(p + 0x30);
            D(p);
        } while (e2 != p);
    }
    char* e8 = o + 0x3c4;
    if (e8 && e8 != o + 0x9c4) {
        char* p = o + 0x9c4;
        do {
            p -= 0x180;
            D(p + 0x150);
            D(p + 0x120);
            D(p + 0xf0);
            D(p + 0xc0);
            D(p + 0x90);
            D(p + 0x60);
            D(p + 0x30);
            D(p);
        } while (e8 != p);
    }
    D(o + 0x394);
    D(o + 0x364);
    D(o + 0x334);
    D(o + 0x304);
    D(o + 0x2d4);
    D(o + 0x2a4);
    D(o + 0x274);
    D(o + 0x244);
    D(o + 0x214);
    D(o + 0x1e4);
    D(o + 0x1b4);
    D(o + 0x184);
    D(o + 0x154);
    D(o + 0x124);
    D(o + 0xf4);
    D(o + 0xc4);
    D(o + 0x94);
    D(o + 0x64);
    D(o + 0x34);
    D(o + 0x0);
    if (flags & 1)
        delete o;
}
