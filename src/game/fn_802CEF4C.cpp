#include "port/types.h"
#include "game/vtab.h"
struct N {
    char d[0x10];
    VS8(f0)
    VS1(f1)
    virtual N* s9();
    virtual N* s10();
};
struct Ov {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS8(f5)
    VS8(f6)
    VS8(f7)
    VS8(f8)
    VS8(f9)
    VS8(f10)
    VS8(f11)
    VS8(f12)
    VS8(f13)
    VS8(f14)
    VS8(f15)
    VS8(f16)
    VS8(f17)
    VS8(f18)
    VS7(f19)
    virtual void s159();
};
extern "C" N* fn_802CC668(char* p);
extern "C" void fn_802CEF4C(Ov* o)
{
    char* g = (char*)o + 0x10000;
    N* c = *(GP(N)*)(g - 0x557c);
    *(GP(N)*)(g - 0x5578) = c;
    if (c) {
        N* n = c->s10();
        *(S32*)(g - 0x54f8) = 0;
        *(GP(N)*)(g - 0x557c) = n;
        if (n) goto done;
    }
    *(S32*)(g - 0x54f8) = 1;
    *(GP(N)*)(g - 0x557c) = fn_802CC668(g - 0x5590);
    while (*(GP(N)*)(g - 0x557c)) {
        if (!(*(GP(N)*)(g - 0x557c))->s9()) break;
        *(GP(N)*)(g - 0x557c) = (*(GP(N)*)(g - 0x557c))->s9();
    }
done:
    o->s159();
}
