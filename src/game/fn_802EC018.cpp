#include "port/types.h"
struct N {
    char pad[0x54];
    GP(N) prev;
    GP(N) next;
};
struct L {
    GP(N) head;
    GP(N) tail;
    S32 a8;
    S32 count;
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
struct Pair { S32 a, b; };
struct O {
    GP(Pair) p0;
    S32 i4, i8, ic, i10;
    char pad[4];
    L l;
};
extern "C" {
extern char gDataPath[];
void GroundDecalSet__Destroy(N*, int);
int fn_801CB5D4(char*, Pair*);
void* memset(void*, int, unsigned);
}
extern "C" void fn_802EC018(O* o) {
    N* n = o->l.head;
    while (n) {
        N* cur = n;
        n = n->next;
        o->l.Remove(cur);
        if (cur) GroundDecalSet__Destroy(cur, 3);
    }
    for (int i = 0; i < o->i4; i++) fn_801CB5D4(gDataPath, &o->p0[i]);
    if (o->i10 && o->p0) memset(o->p0, 0, o->i8 * sizeof(Pair));
    o->i4 = 0;
}
