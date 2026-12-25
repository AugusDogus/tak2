#include "port/types.h"
#include "game/curnode.h"
struct LH {
    GP(CurNode) head; GP(CurNode) tail; S32 pad; S32 count;
    void Remove(CurNode* n) {
        if (head == n) head = n->next;
        else n->prev->next = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        n->prev = 0;
        n->next = 0;
        count--;
    }
    void AddHead(CurNode* n) {
        if (!head) {
            head = n;
            tail = n;
            n->next = 0;
            n->prev = 0;
        } else {
            n->next = head;
            n->prev = 0;
            head->prev = n;
            head = n;
        }
        count++;
    }
};
extern "C" {
extern LH lbl_803D40C4; extern LH lbl_803D40D4; extern LH lbl_803D40E4; extern GP(CurNode) lbl_80405F20;
extern char lbl_80405F38[12] __attribute__((section(".sbss")));
void fn_801B7784(void*, void*); void fn_801BAC74(void*);
}
// 0 or 1 without a branch in the caller.
static inline int On(int f) { int v = 1; if (!f) v = 0; return v; }
static inline int NotRunning(CurNode* c) { return (c->w & 1) == 0; }
// Advance all active tasks: countdown (int mode) or time (float mode, step dtA or dtB),
// complete finished ones, then recycle everything parked on list E4.
extern "C" void fn_801BC2BC(int flag, float dtA, float dtB) {
    lbl_80405F20 = lbl_803D40C4.head;
    while (lbl_80405F20) {
        CurNode* next = lbl_80405F20->next;
        if (On(flag) & NotRunning(lbl_80405F20)) {
            lbl_80405F20 = next;
            continue;
        }
        if ((int)lbl_80405F20->w < 0) {
            if (--lbl_80405F20->v <= 0) {
                lbl_80405F20->v = 0;
                fn_801B7784(lbl_80405F20->ctx, lbl_80405F38);
            }
        } else {
            if (lbl_80405F20->w & 2) lbl_80405F20->f = lbl_80405F20->f - dtA;
            else lbl_80405F20->f = lbl_80405F20->f - dtB;
            if (!(lbl_80405F20->f > 0.0f)) {
                lbl_80405F20->f = 0.0f;
                fn_801B7784(lbl_80405F20->ctx, lbl_80405F38);
            }
        }
        lbl_80405F20 = next;
    }
    while (lbl_803D40E4.head) {
        lbl_80405F20 = lbl_803D40E4.head;
        fn_801BAC74(lbl_80405F20->buf);
        lbl_80405F20->buf = 0;
        lbl_803D40E4.Remove(lbl_80405F20);
        lbl_803D40D4.AddHead(lbl_80405F20);
    }
    lbl_80405F20 = 0;
}
