// ppcdiff-plain: off the tail walk follows random Y->c links (cycles / step limit with --sane); steered chains below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x83000000,0x8100000c=0x81000100,0x83000004=0x84000000,0x8400000c=0x84000100,0x8400010c=0x84000200,0x8400020c=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0x83000000,0x8100000c=0,0x83000004=0x84000000,0x8400000c=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x82000000 PPC_POKE=0x81000000=0,0x8100000c=0x81000100
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x81000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0
#include "port/types.h"
#include "game/vtab.h"
struct Y { char pad[0xc]; GP(Y) c; };
struct X { S32 p0; GP(Y) p4; };
struct Ob { GP(X) p0; S32 p4; GP(Ob) p8; GP(Ob) pc; VS7(f0) virtual void s7(); };
extern "C" void fn_802CC4C4(Ob* a, Ob* b) {
    if (b && b != a) {
        b->s7();
        Ob* t = a->pc;
        b->p0 = a->p0;
        b->p8 = a;
        b->pc = t;
        if (a->pc) a->pc->p8 = b;
        X* x = a->p0;
        a->pc = b;
        if (x) {
            if (x->p4->c) {
                do { a->p0->p4 = a->p0->p4->c; } while (a->p0->p4->c);
            }
        }
    }
}
