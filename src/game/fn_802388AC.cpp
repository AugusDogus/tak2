#include "port/types.h"
extern "C" { void fn_80238D28(void* p); void fn_80238BA4(void* p, int a); void Audio__ResumeAfterMovie(int a); extern S32 gSound; }
struct N { char pad[0x84]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O { GP(void) p0; L l; };
extern "C" void fn_802388AC(O* o) {
    L* l = &o->l;
    if (l->head) {
        do {
            N* n = l->head;
            l->head = n->next;
            if (l->tail == n) l->tail = n->prev;
            else n->next->prev = n->prev;
            if (l->flag) delete n;
            else { n->prev = 0; n->next = 0; }
            l->count = l->count - 1;
        } while (l->head);
    }
    if (o->p0) {
        fn_80238D28(o->p0);
        if (o->p0) fn_80238BA4(o->p0, 3);
        o->p0 = 0;
    }
    Audio__ResumeAfterMovie(gSound);
}
