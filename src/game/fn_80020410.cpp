#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0xc4];
    virtual void Call_pad0();
    virtual void Call();
};
extern "C" { extern GP(char) lbl_80404EDC; }
extern "C" void fn_80020410() { F(V*, lbl_80404EDC, 0xdc)->Call(); }
