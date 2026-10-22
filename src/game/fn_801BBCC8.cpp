#include "port/types.h"
struct N { GP(void) data; GP(N) prev; GP(N) next; char pad[0x28]; };
struct LH { GP(N) head; GP(N) tail; S32 pad; S32 count; };
extern "C" { extern LH lbl_803D40C4; extern LH lbl_803D40D4; extern LH lbl_803D40E4; extern S32 lbl_80405F20; void fn_801BAC74(void*); }
static inline void Unlink(LH* l, N* n) {
    if (l->head == n) l->head = n->next;
    else n->prev->next = n->next;
    if (l->tail == n) l->tail = n->prev;
    else n->next->prev = n->prev;
    n->prev = 0;
    n->next = 0;
    l->count--;
}
static inline void PushFront(LH* l, N* n) {
    if (!l->head) {
        l->head = n;
        l->tail = n;
        n->next = 0;
        n->prev = 0;
    } else {
        n->next = l->head;
        n->prev = 0;
        l->head->prev = n;
        l->head = n;
    }
    l->count++;
}
// Release the payloads of all nodes on the two active lists and return the nodes to the free list.
extern "C" void fn_801BBCC8() {
    if (lbl_803D40C4.head) {
        do {
            N* n = lbl_803D40C4.head;
            fn_801BAC74(n->data);
            n->data = 0;
            Unlink(&lbl_803D40C4, n);
            PushFront(&lbl_803D40D4, n);
        } while (lbl_803D40C4.head);
    }
    if (lbl_803D40E4.head) {
        do {
            N* n = lbl_803D40E4.head;
            fn_801BAC74(n->data);
            n->data = 0;
            Unlink(&lbl_803D40E4, n);
            PushFront(&lbl_803D40D4, n);
        } while (lbl_803D40E4.head);
    }
    lbl_80405F20 = 0;
}
