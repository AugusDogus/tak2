#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
extern "C" { void fn_8023E5B8(void* n, int m, void* c); void fn_8023E690(void* n, void* p); }   // r4 = *cur (protoscan 2026-10-07)
struct N { char pad[0x10]; GP(void) p10; char pad2[0x10]; GP(N) n24; GP(N) n28; char pad3[0x14]; S32 m40; };
struct B { char pad[0x184]; GP(N) n184; };
extern "C" void fn_80248BDC(void* a, B* b, GP(N)* cur, int mode) {
    N* n = b->n184;
    if (n->m40 != mode) {
        fn_8023E5B8(n, mode, *cur);
        n->m40 = mode;
    } else if (n->p10 != *cur) fn_8023E690(n, *cur);
    *cur = n;
    if (n->n24) fn_80248BDC(a, (B*)n->n24, cur, mode);
    if (n->n28) fn_80248BDC(a, (B*)n->n28, cur, mode);
}
