#include "port/types.h"
#include "game/vtab.h"
struct B {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS7(f3)
    virtual void s31(int a, S32* p, int c);
};
struct A {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS3(f2)
    virtual B* s19(int id);
};
struct Pr { S32 a, b; };
extern "C" B* fn_802C9910(A* o, int u, int x, Pr p, int c)
{
    B* bb = o->s19(u);
    if (bb) {
        Pr t = p;
        bb->s31(x, (S32*)&t, c);
    }
    return bb;
}
