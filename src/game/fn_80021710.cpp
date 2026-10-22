#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0xc4];
    virtual void Call_pad0();
    virtual void Call_pad1();
    virtual void Call_pad2();
    virtual void Call_pad3();
    virtual void Call_pad4();
    virtual void Call_pad5();
    virtual void Call_pad6();
    virtual void Call_pad7();
    virtual void Call_pad8();
    virtual void Call_pad9();
    virtual void Call_pad10();
    virtual void Call_pad11();
    virtual void Call();
};
extern "C" { extern GP(char) lbl_80404EDC; }
extern "C" void fn_80021710() { F(V*, lbl_80404EDC, 0xdc)->Call(); }
