#include "port/types.h"
#include "game/vtab.h"
struct B {
    char d[0x10];
    VS8(a) VS8(b) VS8(c) VS8(d) VS4(e)
    virtual void s36(int a);
};
struct P {
    char d[0x10];
    VS4(a)
    virtual void s4(B* b);
};
struct Ov { char d[0x10]; VS1(a) virtual B* s1(); };
struct O : Ov { char e[0x70]; GP(P) p84; GP(B) v88; };
extern "C" B* BaseMenu__AddItem(O* o, int x)
{
    B* b = o->s1();
    if (b) b->s36(x);
    o->p84->s4(b);
    if (b) o->v88 = b;
    return b;
}
