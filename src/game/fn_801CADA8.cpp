#include "port/types.h"
struct Nd { GP(Nd) prev; GP(Nd) next; };
struct L { GP(Nd) head; GP(Nd) tail; S32 flag; S32 count; };
struct Arr { GP(GP(void)) data; S32 count; };
struct Pool { char pad[8]; GP(Arr) arr; };
struct O { GP(void) p0; char pad[8]; GP(void) pc; char pad1[0x114 - 0x10]; L a114; L a124; L a134; L a144; char pad2[0xc]; GP(Pool) pool; };
extern "C" {
void fn_801CA940(Nd*, int);
}
static inline void Drain(O* o, L* l)
{
    while (l->head) {
        Nd* n = l->head;
        GP(Nd)* r = (GP(Nd)*)o->pool;
        if (n) {
            fn_801CA940(n, 2);
            n->prev = *r;
            *r = n;
        }
        Nd* h = l->head;
        l->head = h->next;
        if (l->tail == h) l->tail = h->prev;
        else h->next->prev = h->prev;
        if (l->flag) {
            if (h) fn_801CA940(h, 3);
        } else {
            h->next = 0;
            h->prev = 0;
        }
        l->count--;
    }
}
extern "C" void fn_801CADA8(O* o)
{
    if (o->p0) delete[] (char*)o->p0;
    o->p0 = 0;
    if (o->pc) delete[] (char*)o->pc;
    o->pc = 0;
    Drain(o, &o->a114);
    Drain(o, &o->a124);
    Drain(o, &o->a134);
    Drain(o, &o->a144);
    Pool* p = o->pool;
    if (p) {
        if (p->arr) {
            if (p->arr->count > 0) {
                int n = p->arr->count;
                int i = 0;
                do {
                    void* x = p->arr->data[i];
                    if (x) delete[] (char*)x;
                    i++;
                } while (--n);
            }
            Arr* a = p->arr;
            if (a) {
                if (a->data) delete (char*)a->data;
                delete (char*)a;
            }
            p->arr = 0;
        }
        delete (char*)p;
    }
    o->pool = 0;
}
