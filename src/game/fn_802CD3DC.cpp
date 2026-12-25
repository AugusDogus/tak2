#include "port/types.h"
#include "game/vtab.h"
struct NB {
    char pad[0x10];
    VS8(a) VS1(b)
    virtual NB* B();
    virtual NB* A();
};
struct N : NB { S32 f14; char pad2[0x3a0 - 0x18]; S32 f3a0; };
struct OB {
    char pad[0x10];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e)
    virtual void V(int);
};
struct O : OB { char pad2[0x6a54 - 0x14]; GP(void) p; };
extern "C" N* ItemSelector__FindItemById(O*, void*);
extern "C" void fn_802CD3DC(O* o) {
    N* n = ItemSelector__FindItemById(o, o->p);
    if (n) {
        n = (N*)n->A();
        while (!n->f3a0) {
            if (n->A()) n = (N*)n->A();
            else { while (n->B()) n = (N*)n->B(); }
        }
        o->V(n->f14);
    }
}
