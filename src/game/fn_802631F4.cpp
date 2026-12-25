#include "port/types.h"
#include "game/vtab.h"
extern "C" void DVDStopStreamAtEndAsync(void* b, int a);
struct EB { char d[0x28]; VS1(f0) virtual void s1(); };
struct E : EB { S32 f2c, f30, f34, f38; char pad[0x48 - 0x3c]; S32 f48; };
struct B { char pad[0x2c]; GP(E) e; };
extern "C" void DvdStream__PrepareCallback(int a, B* b) {
    E* e = b->e;
    e->f34 = 0;
    e->f48 = a;
    if (a == 0) {
        e->f38 = 1;
        e->s1();
        if (e->f30 == 0) DVDStopStreamAtEndAsync(b, 0);
    }
}
