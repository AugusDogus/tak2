// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x92200000=0x92100000,0x92000004=0x92300000,0x92100088=1,0x92100084=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000000=0x92200000,0x92200000=0x92400000,0x92200014=0x92500000,0x92500000=0x92100000,0x92000004=0x92300000,0x92100088=1,0x92100084=1
// ppcdiff-run: PPC_ARGS=a2=0
#include "port/types.h"
#include "game/vtab.h"
struct A { virtual void v0(); virtual void v1(void* a); };
struct BB { char d[0x30]; VS6(f0) virtual void s6(int a); };
struct B : BB { char pad[0x84 - 0x34]; S32 p84, p88; };
struct Nd { GP(B) b; char pad[0x10]; GP(Nd) next; };
struct O { GP(Nd) head; GP(A) p4; };
extern "C" int fn_8023DF34(O* o, B* n) {
    Nd* c = o->head;
    if (c) {
        int nz = n != 0;
        do {
            if (n == c->b) {
                o->p4->v1(c);
                int f = 0;
                if (n->p88) f = (n->p84 == 0);
                if (f && nz) n->s6(3);
                return 1;
            }
            c = c->next;
        } while (c);
    }
    return 0;
}
