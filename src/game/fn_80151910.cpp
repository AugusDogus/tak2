#include "port/types.h"
struct V {
    char pad[0x4];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};
extern "C" void fn_80151910(V* o) { o->v6(); }
