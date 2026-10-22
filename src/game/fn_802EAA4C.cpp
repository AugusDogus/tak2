#include "port/types.h"
struct N { char pad[0xf4]; GP(N) prev; GP(N) next; };
struct A { GP(GP(void)) p0; S32 n; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O {
    char pad[0x34];
    L l;
    char pad2[4];
    GP(A) a4c;
};
extern "C" {
void fn_802EB890(O*, N*);
void fn_801BBA44(void*);
void __builtin_delete(void*);
}
extern "C" void fn_802EAA4C(O* o, int a) {
    N* n = o->l.head;
    if (n) {
        do {
            N* cur = n;
            n = n->next;
            fn_802EB890(o, cur);
        } while (n);
    }
    O* oo = (O*)((char*)o + 0x44 - 0x44);
    char* base44 = (char*)o + 0x44;
    L* l = &o->l;
    GP(A)* ap = (GP(A)*)(base44 + 8);
    if (*ap) {
        int cnt = (*ap)->n;
        if (cnt > 0) {
            int off = 0;
            do {
                void* e = *(GP(void)*)((char*)(int)(*ap)->p0 + off);
                if (e) fn_801BBA44(e);
                off += 4;
                cnt--;
            } while (cnt);
        }
        A* t = *ap;
        if (t) {
            if (t->p0) __builtin_delete(t->p0);
            __builtin_delete(t);
        }
        *ap = 0;
    }
    if (l->flag) {
        if (o->l.head) {
            do {
                N* x = l->head;
                l->head = x->next;
                if (l->tail == x) l->tail = x->prev;
                else x->next->prev = x->prev;
                if (l->flag) __builtin_delete(x);
                else { x->prev = 0; x->next = 0; }
                l->count = l->count - 1;
            } while (l->head);
        }
    }
    if (a & 1) __builtin_delete(o);
}
