#include "port/types.h"
#include "game/vtab.h"
struct B {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS5(f3)
    virtual void s29(int a, int b);
};
struct A {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS3(f2)
    virtual B* s19();
};
extern "C" B* fn_802C9824(A* o, int u, int a, int b)
{
    B* bb = o->s19();
    if (bb) bb->s29(a, b);
    return bb;
}
