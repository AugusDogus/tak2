#include "port/types.h"
#include "game/vtab.h"
struct B {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS4(f3)
    virtual void s28(int a);
};
struct A {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS3(f2)
    virtual B* s19();
};
extern "C" B* BaseMenu__AddFunctionItem(A* o, int u, int a)
{
    B* bb = o->s19();
    if (bb) bb->s28(a);
    return bb;
}
