#include "port/types.h"
extern "C" void fn_801BBA44(void* p);
struct Ob { char d[0x50]; virtual ~Ob(); };
struct It { char pad[0xc]; GP(Ob) pc; };
struct A { char pad[8]; S32 n; char pad2[8]; GP(It) p14; };
struct O { char pad[8]; GP(A) p8; };
extern "C" void fn_8025ED5C(O* o) {
    if (o->p8) {
        int i = 0;
        if (i < o->p8->n) {
            int off = 0;
            do {
                It* it = (It*)((char*)o->p8->p14 + off);
                if (it->pc) {
                    delete it->pc;
                    ((It*)((char*)o->p8->p14 + off))->pc = 0;
                }
                i++;
                off += 0x10;
            } while (i < o->p8->n);
        }
        if (o->p8) fn_801BBA44(o->p8);
        o->p8 = 0;
    }
}
