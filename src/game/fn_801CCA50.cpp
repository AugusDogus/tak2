#include "port/types.h"
struct Nd { GP(Nd) prev; GP(Nd) next; S32 key; };
struct L { GP(Nd) head; GP(Nd) tail; S32 flag; S32 count; };
struct O { char pad[0x114]; L a114; L a124; L a134; L a144; char padz[4]; GP(Nd) c158; GP(Nd) c15c; GP(GP(Nd)) l2; };
extern "C" {
int PartitionMgr__ListContains(O*, void*, int);
void Partition__Destroy(Nd*, int);
}
static inline void Unlink(L* l, Nd* n)
{
    if (l->head == n) l->head = n->next;
    else n->prev->next = n->next;
    if (l->tail == n) l->tail = n->prev;
    else n->next->prev = n->prev;
}
static inline void Release(O* o, L* l, Nd* n)
{
    Unlink(l, n);
    if (l->flag) {
        if (n) Partition__Destroy(n, 3);
    } else {
        n->prev = 0;
        n->next = 0;
    }
    l->count--;
    GP(Nd)* r = o->l2;
    if (n) {
        Partition__Destroy(n, 2);
        n->prev = *r;
        *r = n;
    }
}
extern "C" void fn_801CCA50(O* o)
{
    Nd* x = o->a134.head;
    while (x) {
        Nd* cur = x;
        x = cur->next;
        if (PartitionMgr__ListContains(o, &o->a124, cur->key)) continue;
        Release(o, &o->a134, cur);
    }
    while (o->a124.head) {
        Nd* n = o->a124.head;
        if (PartitionMgr__ListContains(o, &o->a114, n->key) || PartitionMgr__ListContains(o, &o->a134, n->key) || PartitionMgr__ListContains(o, &o->a144, n->key) ||
            (o->c158 && o->c158->key == n->key) || (o->c15c && o->c15c->key == n->key)) {
            Release(o, &o->a124, n);
        } else {
            L* l = &o->a124;
            L* b = &o->a134;
            Unlink(l, n);
            n->prev = 0;
            n->next = 0;
            l->count--;
            if (!o->a134.head) {
                b->tail = n;
                o->a134.head = n;
                n->next = 0;
                n->prev = 0;
            } else {
                n->next = 0;
                n->prev = b->tail;
                b->tail->next = n;
                b->tail = n;
            }
            b->count++;
        }
    }
}
