#include "port/types.h"
#include "game/vtab.h"
struct P;
struct P {
    char d[0x10];
    VS2(f0)
    virtual void s2(int a);
    VS6(f1)
    virtual P* s9();
    VS8(f2)
    VS1(f3)
    virtual int s19();
};
extern "C" P* fn_802CE21C(void* o, int a);
struct Big { char d[0x53c]; };
extern "C" void fn_802CE990(int u, int a) {
    P* p = fn_802CE21C(new Big, a);
    while (p) {
        if (p->s19() == a) { p->s2(3); break; }
        p = p->s9();
    }
}
