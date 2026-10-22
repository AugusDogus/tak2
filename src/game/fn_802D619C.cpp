#include "port/types.h"
#include "game/vtab.h"

struct Big { char d[0x1114]; };
struct Oo {
    char d[0x10];
    VS3(f0)
    virtual void s3(int a);
    VS8(f1)
    VS6(f2)
    virtual void s18(int a, int b);
    VS1(f3)
    virtual void s20(int a);
};
extern "C" Oo* fn_802D5EF0(void* p);
struct W { char pad[0x15e8]; GP(Oo) o; S32 c15ec; S32 c15f0; S32 c15f4; };
extern "C" int fn_802D619C(W* w, int a) {
    Oo* o = fn_802D5EF0(new Big);
    int r;
    if (!o) r = 0;
    else {
        w->c15f4 = w->c15f4 + 1;
        o->s18(0, a);
        o->s20(w->c15f4);
        o->s3(w->c15ec);
        w->o = o;
        r = w->c15f4;
    }
    return r;
}
