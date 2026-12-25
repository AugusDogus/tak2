#include "port/types.h"
struct Nd { GP(Nd) prev; GP(Nd) next; };
extern "C" void Partition__Destroy(Nd*, int);   // node dtor (deleting when flags & 1)
struct List {
    GP(Nd) head;
    GP(Nd) tail;
    S32 owns;
    S32 count;
    Nd* Head() const { return head; }
    void RemoveHead() {
        Nd* n = head;
        head = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        if (owns) {
            if (n) Partition__Destroy(n, 3);
        } else {
            n->prev = 0;
            n->next = 0;
        }
        count--;
    }
};
struct Arr {
    GP(GP(char)) data;
    S32 count;
    GP(char)& At(int i) { return data[i]; }
    ~Arr() { if (data) delete data; }
};
// Free-list pool of nodes: the first word of a free node points to the next one.
struct Pool {
    GP(Nd) head;
    S32 n;
    GP(Arr) blocks;
    void Free(Nd* p) {
        if (p) {
            Partition__Destroy(p, 2);
            p->prev = head;
            head = p;
        }
    }
    ~Pool() {
        if (blocks) {
            int c = blocks->count;
            for (int i = 0; i < c; i++) delete[] blocks->At(i);
            delete blocks;
            blocks = 0;
        }
    }
};
struct Obj {
    GP(char) buf;
    char pad4[8];
    GP(char) bufC;                       // +0xc
    char pad10[0x114 - 0x10];
    List a114, a124, a134, a144;
    char pad154[0xc];
    GP(Pool) pool;                       // +0x160
};
// Frees the two buffers, returns the nodes of the four lists to the pool and deletes the pool.
extern "C" int fn_801CADA8(Obj* o)
{
    delete[] o->buf;
    o->buf = 0;
    delete[] o->bufC;
    o->bufC = 0;
    while (o->a114.Head()) {
        o->pool->Free(o->a114.Head());
        o->a114.RemoveHead();
    }
    while (o->a124.Head()) {
        o->pool->Free(o->a124.Head());
        o->a124.RemoveHead();
    }
    while (o->a134.Head()) {
        o->pool->Free(o->a134.Head());
        o->a134.RemoveHead();
    }
    while (o->a144.Head()) {
        o->pool->Free(o->a144.Head());
        o->a144.RemoveHead();
    }
    delete o->pool;
    o->pool = 0;
}
