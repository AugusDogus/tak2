#include "port/types.h"
#include "game/vtab.h"
struct N { char pad[8]; GP(N) p8; GP(void) pc; };
struct OoB {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS8(f5)
    VS4(f6)
    virtual void s52(void* a);
    VS1(f7)
    virtual void s54();
};
struct Oo : OoB { char pad[0x90 - 0x14]; GP(N) p90; };
extern "C" void BaseMenu__FocusPrev(Oo* o) {
    o->s54();
    N* n = o->p90;
    if (n) {
        if (n->pc) o->s52(n->pc);
        else {
            while (n->p8) { o->s52(o->p90->p8); n = o->p90; }
        }
    }
}
