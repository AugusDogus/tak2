#include "game/curnode.h"
struct N { void* data; N* prev; N* next; char pad[0x28]; };
struct LH { N* head; N* tail; int pad; int count; };
extern "C" { extern LH lbl_803D40C4; extern LH lbl_803D40E4; extern CurNode* lbl_80405F20; extern char lbl_80405F38[12] __attribute__((section(".sbss")));
void fn_801BD518(void*) __asm__("fn_801BD470+168"); }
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
// Finish the current task: run its exit hook, move it from the active list to list E4.
// (The original calls fn_801BD470+0xA8, a mid-function entry; reproduced with an asm label.)
extern "C" void fn_801BC1C4() {
    CurNode* c = lbl_80405F20;
    if (c->onExit) c->onExit(c);
    Unlink(&lbl_803D40C4, (N*)c);
    PushFront(&lbl_803D40E4, (N*)c);
    fn_801BD518(lbl_80405F38);
}
