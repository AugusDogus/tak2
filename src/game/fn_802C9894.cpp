#include "port/types.h"
#include "game/vtab.h"
struct B {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS6(f3)
    virtual void s30(int a, S32* p);
};
struct A {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS3(f2)
    virtual B* s19();
};
struct Pr { S32 a, b; };
extern "C" B* fn_802C9894(A* o, int u, int x, Pr p)
{
    B* bb = o->s19();
    if (bb) {
        Pr t = p;
        bb->s30(x, (S32*)&t);
    }
    return bb;
}
