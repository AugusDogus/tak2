#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ln { GP(Ln) prev; GP(Ln) next; };
struct Ls { GP(Ln) head; GP(Ln) tail; S32 owns; S32 count; };
extern "C" {
int fn_801CADA8(void*);
void Partition__Destroy(void*, int);
}
static inline Ln* Pop(Ls* l)
{
    Ln* n = l->head;
    l->head = n->next;
    if (l->tail == n)
        l->tail = n->prev;
    else
        n->next->prev = n->prev;
    return n;
}
extern "C" void LoadContext__Destroy(char* o, unsigned flags)
{
    Ls* a = (Ls*)(o + 0x168);
    fn_801CADA8(o);
    if (a->head) {
        do {
            Ln* n = Pop(a);
            if (a->owns)
                delete n;
            else {
                n->prev = 0;
                n->next = 0;
            }
            a->count--;
        } while (a->head);
    }
    Ls* b = (Ls*)(o + 0x168);
    Ls* c = (Ls*)(o + 0x144);
    Ls* d = (Ls*)(o + 0x134);
    Ls* e = (Ls*)(o + 0x124);
    Ls* f = (Ls*)(o + 0x114);
    if (b->owns && F(int, o, 0x168)) {
        do {
            Ln* n = Pop(b);
            if (b->owns)
                delete n;
            else {
                n->prev = 0;
                n->next = 0;
            }
            b->count--;
        } while (b->head);
    }
#define CLR(l, off) if ((l)->owns && F(int, o, off)) { do { Ln* n = Pop(l); if ((l)->owns) { if (n) Partition__Destroy(n, 3); } else { n->prev = 0; n->next = 0; } (l)->count--; } while ((l)->head); }
    CLR(c, 0x144)
    CLR(d, 0x134)
    CLR(e, 0x124)
    CLR(f, 0x114)
    if (flags & 1)
        delete o;
}
