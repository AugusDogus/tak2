#include "port/types.h"
struct N { char pad[0x54]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 a8; S32 count; };
struct O {
    GP(char) p0;
    S32 i4, i8, ic, i10;
    char pad[4];
    L l;
};
extern "C" {
extern char lbl_803D53E4[];
void fn_802EAA4C(N*, int);
void fn_801CB5D4(char*, char*);
void* memset(void*, int, unsigned);
}
extern "C" void fn_802EC018(O* o) {
    N* n = o->l.head;
    if (n) {
        L* l = &o->l;
        int z = 0;
        do {
            N* cur = n;
            n = cur->next;
            if (l->head == cur) l->head = cur->next;
            else cur->prev->next = cur->next;
            if (l->tail == cur) l->tail = cur->prev;
            else cur->next->prev = cur->prev;
            cur->prev = (N*)z;
            cur->next = (N*)z;
            l->count = l->count - 1;
            if (cur) fn_802EAA4C(cur, 3);
        } while (n);
    }
    int i = 0;
    int off = 0;
    if (i < o->i4) {
        do {
            fn_801CB5D4(lbl_803D53E4, o->p0 + off);
            i++;
            off += 8;
        } while (i < o->i4);
    }
    if (o->i10 && o->p0) memset(o->p0, 0, o->i8 << 3);
    o->i4 = 0;
}
