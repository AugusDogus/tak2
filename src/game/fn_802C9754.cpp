#include "port/types.h"
#include "game/vtab.h"
struct B {
    char d[0x10];
    VS8(a) VS8(b) VS8(c) VS2(e)
    virtual void s26(int a);
};
struct A {
    char d[0x10];
    VS8(a) VS8(b) VS3(c)
    virtual B* s19();
};
extern "C" B* fn_802C9754(A* o, int x, int y)
{
    B* b = o->s19();
    if (b) b->s26(y);
    return b;
}
