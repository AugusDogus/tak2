#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Screen {
    char data[0x8];
    virtual void v0();
    virtual void Leave();           // vtable +0x10
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Close();           // vtable +0x48
};
extern "C" {
extern GP(char) lbl_80404EDC;              // HUD
extern GP(char) lbl_80404F64;              // game globals
}

// Back out of the pause menu one level (not in level types 1 and 7): close this screen and
// return to the game screen.
extern "C" void fn_80040A18(Screen* s) {
    if (F(int, lbl_80404EDC, 0xac) <= 0) return;
    int type = F(int, F(char*, lbl_80404F64, 0x3a0), 0x20);
    if (type == 7 || type == 1) return;
    s->Close();
    if (F(int, lbl_80404EDC, 0xac) == 3) F(int, lbl_80404EDC, 0xac) = 2;
    if (F(int, lbl_80404EDC, 0xac) == 11 || F(int, lbl_80404EDC, 0xac) == 13) F(int, lbl_80404EDC, 0xac) = 2;
    char* h = lbl_80404EDC;
    char* g = lbl_80404F64;
    F(int, h, 0xc8) = 0;
    F(int, h, 0xac) -= 1;
    F(Screen*, g, 0x3878)->Leave();
}
