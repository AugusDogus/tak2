#include "port/types.h"
struct N { char pad[0x10]; S32 c10; char pad2[0x18]; S32 c2c; char pad3[0x24]; GP(N) p54; GP(N) p58; };
struct Big { char d[0x5c]; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
struct O { char pad[0x18]; L l; };
extern "C" N* fn_802EA7DC(void* p, void* o);
extern "C" N* GroundDecalMgr__CreateSet(O* o, int a, int b) {
    N* n = fn_802EA7DC(new Big, o);
    if (!n) return 0;
    L* l = &o->l;
    N* h = l->head;
    if (h == 0) {
        l->tail = n;
        l->head = n;
        n->p58 = h;
        n->p54 = h;
    } else {
        n->p58 = 0;
        n->p54 = l->tail;
        l->tail->p58 = n;
        l->tail = n;
    }
    l->count = l->count + 1;
    n->c10 = a;
    n->c2c = b;
    return n;
}
