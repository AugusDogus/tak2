#include "port/types.h"
struct Rect { F32 x0, z0, x1, z1; };
struct Draw;
// Which kinds a body belongs to and which it touches.
struct Body {
    char pad[0x10];
    U32 own, hit, hitNot, skip, skipNot;
    char pad1[0x174 - 0x24];
    Rect rect;
    GP(Draw) draw;
};
struct Draw {
    GP(Body) body;
    char pad0[0x24 - 4];
    GP(Body) parent;
    GP(Body) child;
    GP(Draw) prv[2];
    GP(Draw) nxt[2];
    S32 state;
    S32 mode;
    GP(Draw) next;
    GP(Draw) prev;
};
struct List;
struct World;
extern "C" {
int fn_80259998(List*);   // empty
int fn_80247A38(World*, Draw*, List*, List*);
}
struct List {
    GP(Draw) head;
    GP(Draw) tail;
    void Add(Draw* d)
    {
        if (d) {
            if (fn_80259998(this)) {
                tail = d;
                head = d;
                d->next = 0;
                d->prev = 0;
            } else {
                d->next = 0;
                d->prev = tail;
                tail->next = d;
                tail = d;
            }
        }
    }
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
};
static inline int Test(unsigned a, unsigned b) { int f = 1; if (!(a & b)) f = 0; return f; }
static inline int Accept(Body* a, Body* b)
{
    int ok = 0;
    if ((Test(a->hit, b->own) || Test(a->hitNot, ~b->own)) && !Test(a->skip, b->own) && !Test(a->skipNot, ~b->own)
        && (Test(b->hit, a->own) || Test(b->hitNot, ~a->own)) && !Test(b->skip, a->own) && !Test(b->skipNot, ~a->own)) ok = 1;
    return ok;
}
static inline int Overlap(const Rect& a, const Rect& b, int k)
{
    if (k == 0) return a.z1 >= b.z0 && a.z0 <= b.z1;
    else return a.x1 >= b.x0 && a.x0 <= b.x1;
}
static inline int Touch(Draw* d, Draw* n, int k)
{
    if (!n) return 0;
    return Overlap(d->body->rect, n->body->rect, k);
}
extern "C" int fn_80247A38(World* w, Draw* d, List* from, List* to)
{
    int found = 0;
    Draw* n;
    if (d->state != 1) {
        from->Remove(d);
        to->Add(d);
    } else {
        if (d->parent) {
            n = d->parent->draw;
            if (n->state) {
                d->state = 0;
                found = 1;
                fn_80247A38(w, n, from, to);
            }
        }
    }
    d->state = 0;
    if (d->child) {
        n = d->child->draw;
        if (n->state) {
            found = 1;
            fn_80247A38(w, n, from, to);
        }
    }
    Body* b = d->body;
    n = d->nxt[0];
    if (n) do {
        if (d->body->rect.x1 <= n->body->rect.x0) break;
        if (n->state && Accept(b, n->body) && Touch(d, n, 0)) {
            found = 1;
            fn_80247A38(w, n, from, to);
        }
        n = n->nxt[0];
    } while (n);
    n = d->nxt[1];
    if (n) do {
        if (d->body->rect.z1 <= n->body->rect.z0) break;
        if (n->state && Accept(b, n->body) && Touch(d, n, 1)) {
            found = 1;
            fn_80247A38(w, n, from, to);
        }
        n = n->nxt[1];
    } while (n);
    n = d->prv[0];
    if (n) do {
        if (d->body->rect.x0 >= n->body->rect.x1) break;
        if (n->state && Accept(b, n->body) && Touch(d, n, 0)) {
            found = 1;
            fn_80247A38(w, n, from, to);
        }
        n = n->prv[0];
    } while (n);
    n = d->prv[1];
    if (n) do {
        if (d->body->rect.z0 >= n->body->rect.z1) break;
        if (n->state && Accept(b, n->body) && Touch(d, n, 1)) {
            found = 1;
            fn_80247A38(w, n, from, to);
        }
        n = n->prv[1];
    } while (n);
    return found;
}
