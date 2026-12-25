#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=1
#include "game/vtab.h"   // matching build only (virtual class with data)
struct Heap;
// A block that may live in a relocatable heap (links are offsets from the heap base, -1 = none).
struct Block {
    GP(Heap) heap; S32 next, prev, off;
    virtual ~Block();
};
struct Hdr { S32 f0, next, prev, off; };
struct Heap {
    GP(char) base; S32 f4, f8; S32 head, tail;
    void Free(Block* b) {
        if (b->off == head) {
            int n = b->next;
            tail = n;
            if (n == -1) head = 0;
            else {
                Hdr* h = (Hdr*)(base + n);
                head = h->off;
                h->prev = head;
            }
        } else {
            ((Hdr*)(base + b->prev))->next = b->next;
            if (b->next != -1) ((Hdr*)(base + b->next))->prev = b->prev;
        }
    }
};
extern "C" void fn_802EE26C(void*);
extern "C" void fn_802EE140(void*, int);
struct Sub { S32 h; ~Sub() { fn_802EE140(this, 2); } };
struct N { char pad[0x38]; GP(Block) block; Sub sub; GP(N) prev; GP(N) next; };
struct L {
    GP(N) head; GP(N) tail; S32 flag; S32 count;
    void Remove(N* n) {
        if (head == n) head = n->next;
        else n->prev->next = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        n->prev = 0;
        n->next = 0;
        count--;
    }
};
struct O { char pad[0x44]; L l; };
inline void Destroy(Block* b) {
    if (b) {
        if (b->heap) {
            b->~Block();
            b->heap->Free(b);
        } else delete b;
    }
}
extern "C" void fn_802EC7A0(O* o, N* n)
{
    if (n) {
        fn_802EE26C(&n->sub);
        Destroy(n->block);
        o->l.Remove(n);
        delete n;
    }
}
