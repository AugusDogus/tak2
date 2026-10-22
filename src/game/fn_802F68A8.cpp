#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000040=0x92100000,0x92000044=0x92100000,0x92000048=0,0x9210007c=0,0x92100080=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000040=0x92200000,0x92000044=0x92300000,0x92000048=0,0x9210007c=0x92200000,0x92100080=0x92300000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000040=0x92100000,0x92000044=0x92300000,0x92000048=0,0x9210007c=0,0x92100080=0x92300000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x92000040=0x92200000,0x92000044=0x92100000,0x92000048=0,0x9210007c=0x92200000,0x92100080=0
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
extern "C" void fn_802F75D0(void* a, void* n);
struct VB { virtual ~VB(); };
struct N : VB { char pad[0x78]; GP(N) next; GP(N) prev; };   // next at +0x7c, prev at +0x80 (were swapped: unlinking the head set it to prev; fixed 2026-10-07)
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O { GP(void) p0; char pad[0x3c]; L l; };
extern "C" void fn_802F68A8(O* o, N* n) {
    if (n) {
        L* l = &o->l;
        if (l->head == n) l->head = n->next;
        else n->prev->next = n->next;
        if (l->tail == n) l->tail = n->prev;
        else n->next->prev = n->prev;
        if (l->flag) { if (n) delete n; }
        else { n->prev = 0; n->next = 0; }
        l->count = l->count - 1;
        fn_802F75D0(o->p0, n);
    }
}
