#include "port/types.h"
struct V {
    char pad[0x8];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
};
extern "C" void fn_802D6C38(V* o) { o->v5(); }
