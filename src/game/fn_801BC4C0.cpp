#include "port/types.h"
#include "game/curnode.h"
struct N { GP(void) data; GP(N) prev; GP(N) next; char pad[0x28]; };
struct LH { GP(N) head; GP(N) tail; S32 pad; S32 count; };
extern "C" { extern LH lbl_803D40C4; extern LH lbl_803D40D4; extern GP(CurNode) lbl_80405F20; void fn_801BAC74(void*); }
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
// Kill task t (unless it is the running task or protected by bit 2): run its exit hook, free
// its buffer and return the node to the free list.
extern "C" void fn_801BC4C0(CurNode* t) {
    if (t) {
        if (t != lbl_80405F20) {
            unsigned f = t->w & 4;
            if (!f) {
                if (t->onExit) t->onExit(t);
                fn_801BAC74(t->buf);
                t->buf = (void*)f;
                Unlink(&lbl_803D40C4, (N*)t);
                PushFront(&lbl_803D40D4, (N*)t);
            }
        }
    }
}
