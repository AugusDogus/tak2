#include "port/types.h"
struct V {
    char pad[0x4];
    virtual void v0();
};
extern "C" void fn_801D58E4(V* o) { o->v0(); }
