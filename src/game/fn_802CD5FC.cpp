#include "port/types.h"
#include "game/vtab.h"
struct N { char d[0x14]; };
struct Nn;
struct Nn {
    char a[0x10];
    VS8(a) VS1(b)
    virtual Nn* s9();
    char pad[0];
};
struct Nd : Nn { S32 v14; };
struct Ov {
    char d[0x10];
    VS8(f0)
    VS3(f1)
    virtual Nd* s11();
};

extern "C" Nd* ItemSelector__FindItemById(Ov* o, int k)
{
    Nd* p = o->s11();
    while (p) {
        if (k == p->v14) return p;
        p = (Nd*)p->s9();
    }
    return 0;
}
