#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void LeafSystem__Clear(void*);
struct N1 { char pad[0x28]; GP(N1) prev; GP(N1) next; };
struct N2 { char pad[0x68]; GP(N2) prev; GP(N2) next; };
struct N3 { char pad[0x7c]; GP(N3) prev; GP(N3) next; };
struct L1 { GP(N1) head; GP(N1) tail; S32 own; S32 count; };
struct L2 { GP(N2) head; GP(N2) tail; S32 own; S32 count; };
struct L3 { GP(N3) head; GP(N3) tail; S32 own; S32 count; };
#define DRAIN(L, N, Ty) \
    if (L->own && L->head) { \
        do { \
            Ty* n = L->head; \
            L->head = n->next; \
            if (L->tail == n) \
                L->tail = n->prev; \
            else \
                n->next->prev = n->prev; \
            if (L->own) \
                delete n; \
            else { \
                n->prev = 0; \
                n->next = 0; \
            } \
            L->count--; \
        } while (L->head); \
    }
extern "C" void LeafSystem__Destroy(char* o, int flag)
{
    L1* a = (L1*)(o + 0x254);
    LeafSystem__Clear(o);
    DRAIN(a, N1, N1)
    L2* b = (L2*)(o + 0x238);
    DRAIN(b, N2, N2)
    L3* c = (L3*)o;
    DRAIN(c, N3, N3)
    if (flag & 1)
        delete o;
}
