#include "port/types.h"
#include "game/vtab.h"
struct Nd;
struct Nd {
    char pad[0x10];
    VS5(a) virtual void S5();
    virtual void S6(Nd*);
    VS2(b) virtual Nd* S9();
    virtual Nd* S10();
    VS2(c) virtual Nd* S13(int);
    VS8(d) VS8(e) VS8(f) virtual int S38(int);
};
extern "C" int EzString__StrGreater(int, int);
extern "C" void BaseMenu__SortByColumn(Nd* o, int k)
{
    Nd* a = o->S13(0);
    Nd* b = o->S13(1);
    while (a && b) {
        int x = a->S38(k);
        int y = b->S38(k);
        if (EzString__StrGreater(x, y)) {
            b->S6(a);
            if (b->S10()) {
                a = b->S10();
                continue;
            }
        } else
            a = b;
        b = a->S9();
    }
}
