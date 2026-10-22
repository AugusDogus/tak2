#include "port/types.h"
struct V {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
};
extern "C" void fn_8027BA1C(V* o) { o->v3(); }
