#include "port/types.h"
struct N1 { char pad[0x170]; GP(N1) prev; GP(N1) next; };
struct N0 { char pad[8]; GP(N0) prev; GP(N0) next; };
struct L1 { GP(N1) head; GP(N1) tail; S32 flag; S32 count; };
struct L0 { GP(N0) head; GP(N0) tail; S32 flag; S32 count; };
struct O { L0 l0; L1 l1; };
extern "C" {
void Render__DestroyAllObjects(O*);
void __builtin_delete(void*);
}
extern "C" void Render__Destroy(O* o, int a) {
    L1* l1 = &o->l1;
    Render__DestroyAllObjects(o);
    if (l1->flag) {
        if (o->l1.head) {
            do {
                N1* n = l1->head;
                l1->head = n->next;
                if (l1->tail == n) l1->tail = n->prev;
                else n->next->prev = n->prev;
                if (l1->flag) __builtin_delete(n);
                else { n->prev = 0; n->next = 0; }
                l1->count = l1->count - 1;
            } while (l1->head);
        }
    }
    if (o->l0.flag) {
        if (o->l0.head) {
            do {
                N0* n = o->l0.head;
                o->l0.head = n->next;
                if (o->l0.tail == n) o->l0.tail = n->prev;
                else n->next->prev = n->prev;
                if (o->l0.flag) __builtin_delete(n);
                else { n->prev = 0; n->next = 0; }
                o->l0.count = o->l0.count - 1;
            } while (o->l0.head);
        }
    }
    if (a & 1) __builtin_delete(o);
}
