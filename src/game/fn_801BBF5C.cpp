#include "port/types.h"
struct N { GP(void) buf; GP(N) prev; GP(N) next; S32 b; S32 c; S32 key; S32 z; S32 e; S32 f; S32 g; F32 h; char ctx[1]; };
extern "C" {
void* MemAlloc(int, int); void* memset(void*, int, unsigned); void fn_801B7748(void*, int, void*, int, int);
}
struct LH {
    GP(N) head; GP(N) tail; S32 pad; S32 count;
    void Remove(N* n) {
        if (head == n) head = n->next;
        else n->prev->next = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        n->prev = 0;
        n->next = 0;
        count--;
    }
    void AddTail(N* n) {
        if (!head) {
            tail = n;
            head = n;
            n->next = 0;
            n->prev = 0;
        } else {
            n->next = 0;
            n->prev = tail;
            tail->next = n;
            tail = n;
        }
        count++;
    }
    void InsertBefore(N* n, N* p) {
        if (p->prev) p->prev->next = n;
        else head = n;
        n->prev = p->prev;
        n->next = p;
        p->prev = n;
        count++;
    }
    void Insert(N* n) {
        if (!head) { AddTail(n); return; }
        N* p = head;
        while (p && p->key > n->key) p = p->next;
        if (!p) AddTail(n);
        else InsertBefore(n, p);
    }
};
extern "C" { extern LH lbl_803D40C4; extern LH lbl_803D40D4; }
// Take a node from the free list, set up its stack buffer, and insert it into the active list
// ordered by descending key.
extern "C" N* fn_801BBF5C(int a, int b, int c, int key, int e, int f, int g) {
    N* n = lbl_803D40D4.head;
    if (!n) return 0;
    int total = e + f;
    n->key = key;
    n->e = e;
    n->c = c;
    n->z = 0;
    n->h = 0.0f;
    n->f = f;
    n->b = b;
    n->g = g;
    n->buf = MemAlloc(total, 8);
    memset(n->buf, 0, total);
    fn_801B7748(n->ctx, a, n->buf, e, f);
    lbl_803D40D4.Remove(n);
    lbl_803D40C4.Insert(n);
    return n;
}
