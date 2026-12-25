#include "port/types.h"
struct E { char pad[4]; S32 f4, f8, fc; };
struct P { GP(char) arr; char pad[8]; S32 fc; S32 f10; };
struct X { GP(P) owner; S32 f4, f8, fc; virtual ~X(); };
struct N { char pad[0x168]; GP(X) x; char pad2[4]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 a8; S32 count; };
struct O { char pad[0x10]; L l; };
extern "C" {
void SceneMgr__DetachInstance(N*, int);
int fn_801BDA3C(N*);
int MemFree(void*);
}
extern "C" void fn_802E8700(O* o, N* n) {
    L* l = &o->l;
    if (l->head == n) l->head = n->next;
    else n->prev->next = n->next;
    if (l->tail == n) l->tail = n->prev;
    else n->next->prev = n->prev;
    int z = 0;
    n->prev = (N*)z;
    n->next = (N*)z;
    l->count = l->count - 1;
    SceneMgr__DetachInstance(n, 0);
    fn_801BDA3C(n);
    X* x = n->x;
    if (x) {
        if (x->owner) {
            x->~X();
            P* ow = x->owner;
            if (x->fc == ow->fc) {
                int nx = x->f4;
                ow->f10 = nx;
                if (nx == -1) ow->fc = z;
                else {
                    E* e = (E*)(ow->arr + nx);
                    int v = e->fc;
                    ow->fc = v;
                    e->f8 = v;
                }
            } else {
                E* e = (E*)(ow->arr + x->f8);
                e->f4 = x->f4;
                int nx = x->f4;
                if (nx != -1) {
                    E* e2 = (E*)(ow->arr + nx);
                    e2->f8 = x->f8;
                }
            }
        } else {
            delete x;
        }
    }
    MemFree(n);
}
