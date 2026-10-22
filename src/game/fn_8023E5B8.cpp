#include "port/types.h"
struct N { GP(struct P) p0; GP(N) p4; GP(N) p8; GP(GP(N)) pc; GP(N) p10; GP(N) p14; };
struct P { char pad[0x84]; GP(N) n84; };
extern "C" void fn_8023E5B8(N* n, GP(N)* head, N* after) {
    if (n->p4) n->p4->p8 = n->p8;
    else n->p0->n84 = n->p8;
    if (n->p8) n->p8->p4 = n->p4;
    if (n->p10) n->p10->p14 = n->p14;
    else *n->pc = n->p14;
    if (n->p14) n->p14->p10 = n->p10;
    n->p4 = 0;
    N* h = n->p0->n84;
    n->p8 = h;
    if (h) h->p4 = n;
    n->p0->n84 = n;
    n->pc = head;
    n->p10 = after;
    if (after == 0) {
        n->p14 = *head;
        *head = n;
    } else {
        n->p14 = after->p14;
        after->p14 = n;
    }
    if (n->p14) n->p14->p10 = n;
}
