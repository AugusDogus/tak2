#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
extern "C" { int fn_80238D98(int a, void* n, int b, void* cb, void* o); void fn_80238A54(void); }
struct N { char pad[0x80]; S32 c80; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 pad; S32 count; };
struct O { S32 p0; L l; };
static inline void Inline1(L* l, int v1) { l->count = v1; }
extern "C" int fn_802387BC(O* o, int a) {
    if (!o->p0) return 0;
    L* l = &o->l;
    N* n = l->head;
    if (!n) return 0;
    l->head = n->next;
    if (l->tail == n) l->tail = n->prev;
    else n->next->prev = n->prev; 
    
    n->prev = 0; n->next = 0; Inline1(l, l->count - 1); 
    
    
    int t1 = n->c80; if (t1) fn_80238D98(o->p0, n, a, (void*)fn_80238A54, o);
    else fn_80238D98(o->p0, n, a, 0, 0); 
    int r1; delete n;
    if (!(&o->l)->head) r1 = 0; else r1 = 1;
    return r1;
}
