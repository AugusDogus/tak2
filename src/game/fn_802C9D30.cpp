#include "port/types.h"
struct V {
    char pad[0x8];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
struct W : V { };
struct P { char pad[0x18]; W arr[4]; };
extern "C" void BaseMenu__ClearColumn(P* p, int i) { p->arr[i].v4(); }
