#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
struct Pg { GP(Pg) prev; GP(Pg) next; char pad[0x8 - 8]; GP(void) arr[100]; S32 i198; };
struct Lst { GP(Pg) head; GP(Pg) tail; S32 a8; S32 count; };
struct G { char pad[0x10]; Lst l; GP(Pg) p20; };
extern "C" {
extern GP(G) lbl_8040586C;
void fn_801BADE8(Pg*);
void* __builtin_new(unsigned);
void __builtin_delete(void*);
}
struct O { char pad[0x2c]; GP(void) p2c; };
extern "C" void fn_802C0EAC(O* o, int a) {
    void* p = o->p2c;
    if (p) {
        G* g = lbl_8040586C;
        int ok;
        if (!g->p20) {
            Pg* np = (Pg*)__builtin_new(0x19c);
            np->i198 = 0;
            g->p20 = np;
            fn_801BADE8(np);
            Lst* l = &g->l;
            Pg* q = g->p20;
            if (!l->head) {
                l->tail = q;
                l->head = q;
                q->next = 0;
                q->prev = 0;
            } else {
                q->next = l->head;
                q->prev = 0;
                l->head->prev = q;
                l->head = q;
            }
            l->count = l->count + 1;
        }
        Pg* c = g->p20;
        if (c->i198 > 99) {
            ok = 0;
        } else {
            c->arr[c->i198] = p;
            ok = 1;
            c->i198 = c->i198 + 1;
        }
        if (!ok) {
            Pg* np = (Pg*)__builtin_new(0x19c);
            np->i198 = ok;
            g->p20 = np;
            fn_801BADE8(np);
            Lst* l = &g->l;
            Pg* q = g->p20;
            if (!l->head) {
                l->tail = q;
                l->head = q;
                q->next = 0;
                q->prev = 0;
            } else {
                q->next = l->head;
                q->prev = 0;
                l->head->prev = q;
                l->head = q;
            }
            l->count = l->count + 1;
            Pg* d = g->p20;
            if (d->i198 <= 99) {
                d->arr[d->i198] = p;
                d->i198 = d->i198 + 1;
            }
        }
    }
    if (a & 1) __builtin_delete(o);
}
