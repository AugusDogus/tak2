#include "port/types.h"
extern "C" { extern GP(void) lbl_80405910; void fn_802C5A5C(void); void DebugWindowGroup__Destroy(void* l, int a); }
struct N { char pad[0x10]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
extern "C" L lbl_803DAFD8;
extern "C" void DebugWindowGroup__Release(N* n) {
    if (n) {
        if (n == lbl_80405910) fn_802C5A5C();
        L* l = &lbl_803DAFD8;
        if (l->head == n) l->head = n->next;
        else n->prev->next = n->next;
        if (l->tail == n) l->tail = n->prev;
        else n->next->prev = n->prev;
        if (l->flag) { if (n) DebugWindowGroup__Destroy(n, 3); }
        else { n->prev = 0; n->next = 0; }
        l->count = l->count - 1;
    }
}
