#include "port/types.h"
struct V {
    char pad[0x54];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual float v6();
};
// The virtual returns a float the caller fn_80267440 compares (retlive 2026-10-06).
extern "C" float fn_80268734(V* o) { return o->v6(); }
