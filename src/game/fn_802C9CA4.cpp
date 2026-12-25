#include "port/types.h"
struct V {
    char pad[0x8];
    virtual void Call_pad0();
    virtual void Call_pad1();
    virtual void Call_pad2();
    virtual void Call_pad3();
    virtual void Call_pad4();
    virtual void Call(int);
};
struct W : V { };
struct P { char pad[0x18]; W arr[4]; };
extern "C" void BaseMenu__SetColumnText(P* p, int i, int b) { p->arr[i].Call(b); }
