#include "game/curnode.h"
struct N { void* data; N* prev; N* next; char pad[0x28]; };
struct LH { N* head; N* tail; int pad; int count; };
extern "C" {
extern LH lbl_803D40C4; extern LH lbl_803D40D4; extern LH lbl_803D40E4; extern CurNode* lbl_80405F20;
extern char lbl_80405F38[12] __attribute__((section(".sbss")));
void fn_801B7784(void*, void*); void fn_801BAC74(void*);
}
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
// Advance all active tasks: countdown (int mode) or time (float mode, step dtA or dtB),
// complete finished ones, then recycle everything parked on list E4.
extern "C" void fn_801BC2BC(int flag, float dtA, float dtB) {
    CurNode* cur = (CurNode*)lbl_803D40C4.head;
    lbl_80405F20 = cur;
    if (cur) {
        do {
            CurNode* c = lbl_80405F20;
            CurNode* next = c->next;
            int ok = 1;
            if (!flag) ok = 0;
            unsigned w = c->w;
            if (ok && !(w & 1)) {
            } else if ((int)w < 0) {
                c->v = c->v - 1;
                if (c->v <= 0) {
                    c->v = 0;
                    fn_801B7784(c->ctx, lbl_80405F38);
                }
            } else {
                float t;
                if (w & 2) t = c->f - dtA;
                else t = c->f - dtB;
                c->f = t;
                c = lbl_80405F20;
                if (!(c->f > 0.0f)) {
                    c->f = 0.0f;
                    fn_801B7784(c->ctx, lbl_80405F38);
                }
            }
            lbl_80405F20 = next;
        } while (lbl_80405F20);
    }
    if (lbl_803D40E4.head) {
        do {
            N* n = lbl_803D40E4.head;
            lbl_80405F20 = (CurNode*)n;
            fn_801BAC74(n->data);
            N* m = (N*)lbl_80405F20;
            m->data = 0;
            Unlink(&lbl_803D40E4, m);
            PushFront(&lbl_803D40D4, (N*)lbl_80405F20);
        } while (lbl_803D40E4.head);
    }
    lbl_80405F20 = 0;
}
