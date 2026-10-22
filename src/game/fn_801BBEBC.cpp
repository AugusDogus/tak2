#include "port/types.h"
struct N { S32 a; GP(N) prev; GP(N) next; char pad[0x28]; };
struct LH { GP(N) head; GP(N) tail; S32 pad; S32 count; };
extern "C" { extern LH lbl_803D40D4; extern GP(N) lbl_80405648; void fn_801BBCC8(); void fn_801BAC74(void*); }
extern "C" void fn_801BBEBC() {
    fn_801BBCC8();
    LH* l = &lbl_803D40D4;
    if (l->head) {
        do {
            N* n = l->head;
            l->head = n->next;
            if (l->tail == n) l->tail = n->prev;
            else n->next->prev = n->prev;
            n->prev = 0;
            n->next = 0;
            l->count--;
        } while (l->head);
    }
    if (lbl_80405648) {
        fn_801BAC74(lbl_80405648);
        lbl_80405648 = 0;
    }
}
