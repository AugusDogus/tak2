#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
struct N { char pad[0x10]; U32 flags; };
struct Draw {
    GP(N) node;
    char pad0[0x10 - 4];
    GP(Draw) base;
    char pad1[0x28 - 0x14];
    GP(N) child;
    char pad2[0x40 - 0x2c];
    S32 mode;
    GP(Draw) next;
    GP(Draw) prev;
};
struct List;
extern "C" {
extern U32 lbl_80405BD0;
Draw* fn_80259998(List*);   // empty
Draw* fn_80259990(List*);   // first
void fn_8023E5B8(Draw*, int, Draw*);
void fn_8023E690(Draw*, Draw*);
void fn_80248804(void*, N*, GP(Draw)*, int, List*);
int fn_80248928(void*, N*, N*, GP(Draw)*, int, List*);
void fn_80248BDC(void*, N*, GP(Draw)*, int);
}
struct List {
    GP(Draw) head;
    GP(Draw) tail;
    List() { head = 0; tail = 0; }
    void Add(Draw* d)
    {
        Draw* r = fn_80259998(this);
        if (r) {
            tail = d;
            head = d;
            d->next = 0;
            d->prev = 0;
        } else {
            d->next = r;
            d->prev = tail;
            tail->next = d;
            tail = d;
        }
    }
    Draw* Pop()
    {
        Draw* d = head;
        if (d) {
            head = d->next;
            if (tail == d) tail = d->prev;
            else d->next->prev = d->prev;
            d->prev = 0;
            d->next = 0;
        }
        return d;
    }
    Draw* Next(Draw* d) { if (d) return d->next; return head; }
    void Remove(Draw* d)
    {
        if (d) {
            if (head == d) head = d->next;
            else d->prev->next = d->next;
            if (tail == d) tail = d->prev;
            else d->next->prev = d->prev;
            d->prev = 0;
            d->next = 0;
        }
    }
    ~List() { while (fn_80259990(this)) Remove(fn_80259990(this)); }
};
static inline int Sorted(Draw* d) { int f = 1; if (!(d->node->flags & lbl_80405BD0)) f = 0; return f; }
static inline void Bind(Draw* d, int mode, GP(Draw)* cur)
{
    if (d->mode != mode) {
        fn_8023E5B8(d, mode, *cur);
        d->mode = mode;
    } else if (d->base != *cur) {
        fn_8023E690(d, *cur);
    }
    *cur = d;
}
// Draws a list: opaque entries at once, the sorted ones and their children afterwards.
extern "C" void fn_802484A4(void* o, List* src, int mode)
{
    List l;
    GP(Draw) cur = 0;
    Draw* d;
    while ((d = src->Pop()) != 0) {
        if (Sorted(d)) {
            l.Add(d);
        } else {
            Bind(d, mode, &cur);
            if (d->child) fn_80248804(o, d->child, &cur, mode, &l);
        }
    }
    d = l.head;
    while (d) {
        if (d->child && fn_80248928(o, d->node, d->child, &cur, mode, &l)) {
            Draw* k = d;
            d = l.Next(d);
            l.Remove(k);
        } else {
            d = l.Next(d);
        }
    }
    while ((d = l.Pop()) != 0) {
        Bind(d, mode, &cur);
        if (d->child) fn_80248BDC(o, d->child, &cur, mode);
    }
}
