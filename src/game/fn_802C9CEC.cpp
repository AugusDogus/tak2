#include "port/types.h"
struct V {
    char pad[0x8];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};
struct W : V { };
struct P { char pad[0x18]; W arr[4]; };
extern "C" int BaseMenu__GetColumnText(P* p, int i) { p->arr[i].v8(); }
