#include "port/types.h"
#include "game/vtab.h"
struct A { virtual void v0(); virtual void v1(void* a); };
struct BB { char d[0x30]; VS6(f0) virtual void s6(int a); };
struct B : BB { char pad[0x84 - 0x34]; S32 p84, p88; };
struct O { GP(void) p0; GP(A) p4; };
extern "C" void fn_8023E12C(O* o) {
    while (o->p0) {
        A* a = o->p4;
        void* x = o->p0;
        B* b = *(GP(B)*)x;
        a->v1(x);
        int f = 0;
        if (b->p88) f = (b->p84 == 0);
        if (f && b) b->s6(3);
    }
}
