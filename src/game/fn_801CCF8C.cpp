#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct Nd { GP(Nd) prev; GP(Nd) next; };
struct L { GP(Nd) head; GP(Nd) tail; S32 pad; S32 count; };
struct Req { char pad[8]; GP(struct Q) q; char pad2[8]; S32 f14; S32 f18; };
struct Q { char pad[0x8c]; S32 f8c; };
struct O { char pad[0x144]; L l; char padx[8]; GP(Nd) cur; };
extern "C" {
void fn_801CC34C(O*, void*, int);
void fn_80273C58(void*, int, int, int, O*, void*);
int fn_80273BEC(void*, int, int, int, int, int);
void fn_801CD090(O*, int);
}
extern "C" void fn_801CCF8C(O* o, int flag)
{
    if (!o->cur) {
        L* l = &o->l;
        Nd* n = l->head;
        o->cur = n;
        if (n) {
            l->head = n->next;
            if (l->tail == n) l->tail = n->prev;
            else n->next->prev = n->prev;
            n->prev = 0;
            n->next = 0;
            l->count--;
            char buf[0x40];
            fn_801CC34C(o, buf, ((Req*)o->cur)->q->f8c);
            if (flag) {
                fn_80273C58(buf, ((Req*)o->cur)->f14, ((Req*)o->cur)->f18, 0, o, (void*)fn_801CD090);
            } else {
                int r = fn_80273BEC(buf, ((Req*)o->cur)->f14, ((Req*)o->cur)->f18, 0, 0, 0);
                fn_801CD090(o, r);
            }
        }
    }
}
