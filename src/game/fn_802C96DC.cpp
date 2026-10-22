#include "port/types.h"
#include "game/vtab.h"
struct B {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS3(f3)
    virtual void s27(int a, int b, int c);
};
struct A {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS3(f2)
    virtual B* s19();
};
extern "C" B* fn_802C96DC(A* o, int u, int a, int b, int c)
{
    B* bb = o->s19();
    if (bb) bb->s27(a, b, c);
    return bb;
}
