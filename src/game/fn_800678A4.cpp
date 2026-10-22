#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_80066AC8(char*, int);
void fn_8006797C(char*, int);
void fn_8028AAE8(void);
void fn_802F7BEC(char*, int);
char* fn_8029ABE0(char*);
void fn_802B3FBC(char*);
}
struct Slot { char d[0x228]; };
// Game message handler (owns its literal).
extern "C" void fn_800678A4(char* g, unsigned msg, int arg)
{
    switch (msg) {
    case 0xc0039:
        fn_80066AC8(g, 1);
        break;
    case 0x4003a:
        F(int, g, 0x28) = 1;
        break;
    case 0x40005:
        fn_8006797C(g, arg);
        break;
    case 0x40028:
        fn_8028AAE8();
        fn_802F7BEC((char*)&((Slot*)(g + 0x1684))[F(int, g, 0x1ad4)], 1);
        fn_802B3FBC(fn_8029ABE0(F(char*, g, 0x3d0)) + 0xc);
        F(float, g, 0x1bbc) = 15.0f;
        break;
    }
}
