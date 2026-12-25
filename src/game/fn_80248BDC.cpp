#include "port/types.h"
extern "C" { void fn_8023E5B8(void* n, int m, void* c); void ActorNode__InsertAfter(void* n, void* p); }   // r4 = *cur (protoscan 2026-10-07)
struct N { char pad[0x10]; GP(void) p10; char pad2[0x10]; GP(N) n24; GP(N) n28; char pad3[0x14]; S32 m40; };
struct B { char pad[0x184]; GP(N) n184; };
extern "C" void fn_80248BDC(void* a, B* b, GP(N)* cur, int mode) {
    N* n = b->n184;
    if (n->m40 != mode) {
        fn_8023E5B8(n, mode, *cur);
        n->m40 = mode;
    } else if (n->p10 != *cur) ActorNode__InsertAfter(n, *cur);
    *cur = n;
    if (n->n24) fn_80248BDC(a, (B*)n->n24, cur, mode);
    if (n->n28) fn_80248BDC(a, (B*)n->n28, cur, mode);
}
