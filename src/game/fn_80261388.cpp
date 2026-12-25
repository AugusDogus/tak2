#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80382740[];
int fn_80261728(void*);
void fn_8025EEB8(void*, int);
void SoundChannel__Destroy(void*, int);
}
struct N0 { GP(N0) next; GP(N0) prev; };
struct N2 { char pad[0x28]; GP(N2) prev; GP(N2) next; };
struct L0 { GP(N0) head; GP(N0) tail; S32 own; S32 count; };
struct L2 { GP(N2) head; GP(N2) tail; S32 own; S32 count; };
extern "C" void fn_80261388(char* o, int flag)
{
    F(char*, o, 0x60) = lbl_80382740;
    fn_80261728(o);
    L0* a = (L0*)(o + 0x4fc);
    if (a->own && a->head) {
        do {
            N0* n = a->head;
            a->head = n->next;
            if (a->tail == n)
                a->tail = n->prev;
            else
                n->next->prev = n->prev;
            if (a->own)
                delete n;
            else {
                n->prev = 0;
                n->next = 0;
            }
            a->count--;
        } while (a->head);
    }
    L0* b = (L0*)(o + 0x4ec);
    L2* c = (L2*)(o + 0x4dc);
    if (b->own && b->head) {
        do {
            N0* n = b->head;
            b->head = n->next;
            if (b->tail == n)
                b->tail = n->prev;
            else
                n->next->prev = n->prev;
            if (b->own)
                delete n;
            else {
                n->prev = 0;
                n->next = 0;
            }
            b->count--;
        } while (b->head);
    }
    if (c->own && F(N2*, o, 0x4dc)) {
        do {
            N2* n = c->head;
            c->head = n->next;
            if (c->tail == n)
                c->tail = n->prev;
            else
                n->next->prev = n->prev;
            if (c->own) {
                if (n)
                    SoundChannel__Destroy(n, 3);
            } else {
                n->prev = 0;
                n->next = 0;
            }
            c->count--;
        } while (c->head);
    }
    fn_8025EEB8(o, flag);
}
