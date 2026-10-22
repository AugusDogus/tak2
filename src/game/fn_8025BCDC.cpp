#include "port/types.h"
struct Obj {
    char pad[0x60];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5();
};
struct A { char pad[0x180]; GP(Obj) o; };
extern "C" void fn_8025BCDC(A* self) { self->o->v5(); }
