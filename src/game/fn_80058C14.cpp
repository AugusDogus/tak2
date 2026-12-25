#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Obj {
    char data[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void Update();   // vtable +0x20
};
extern "C" {
extern GP(char) gWorld;              // game globals
Obj* fn_8005F8AC(void);
void CMenuItem_Draw(void*);
}

extern "C" void fn_80058C14(char* w) {
    char* lv = F(char*, gWorld, 0x3a0);
    if (F(int, lv, 0x20) == 7 && F(int, lv, 0x4) == 0x34) fn_8005F8AC()->Update();
    CMenuItem_Draw(w);
}
