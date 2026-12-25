#include "port/types.h"
extern "C" {
void TerrainMesh__Destroy(void*, int);
void fn_802304BC(void*, int);
}
struct A { char pad[0x608]; GP(A) prev; GP(A) next; };
struct B { char pad[0x108]; GP(B) prev; GP(B) next; };
struct C { char pad[0x10]; GP(C) prev; GP(C) next; };
struct LA { GP(A) head; GP(A) tail; S32 own; S32 count; };
struct LB { GP(B) head; GP(B) tail; S32 own; S32 count; };
struct LC { GP(C) head; GP(C) tail; S32 own; S32 count; };
struct Pair { char pad[8]; GP(A) a; GP(B) b; };
#define UNLINK(L, n) \
    if ((L)->head == (n)) \
        (L)->head = (n)->next; \
    else \
        (n)->prev->next = (n)->next; \
    if ((L)->tail == (n)) \
        (L)->tail = (n)->prev; \
    else \
        (n)->next->prev = (n)->prev;
extern "C" void fn_8021D0B0(char* o, Pair* p)
{
    if (p) {
        if (p->a) {
            LA* l = (LA*)(o + 0x74);
            A* n = p->a;
            UNLINK(l, n)
            if (l->own) {
                if (n)
                    TerrainMesh__Destroy(n, 3);
            } else {
                n->prev = 0;
                n->next = 0;
            }
            l->count--;
        }
        if (p->b) {
            LB* l = (LB*)(o + 0x10c4);
            B* n = p->b;
            UNLINK(l, n)
            if (l->own) {
                if (n)
                    fn_802304BC(n, 3);
            } else {
                n->prev = 0;
                n->next = 0;
            }
            l->count--;
        }
        LC* l = (LC*)(o + 0x10e8);
        C* n = (C*)p;
        UNLINK(l, n)
        if (l->own)
            delete n;
        else {
            n->prev = 0;
            n->next = 0;
        }
        l->count--;
    }
}
