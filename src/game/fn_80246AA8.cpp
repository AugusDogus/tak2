#include "port/types.h"
struct Rect { F32 x0, z0, x1, z1; };
struct Draw;
struct Body {
    char pad[0x10];
    U32 flags;
    char pad1[0x174 - 0x14];
    Rect rect;
    GP(Draw) draw;
};
struct World;
typedef GFN(void, FreeFn, (World*, Draw*));
// Entry of one body; linked in a body list (+0x14) and in the two sorted lists of the sweep.
struct Draw {
    GP(Body) body;
    char pad0[0x14 - 4];
    GP(Draw) link;
    char pad1[0x2c - 0x18];
    GP(Draw) prv[2];
    GP(Draw) nxt[2];
    char pad2[0x4c - 0x3c];
    FreeFn onFree;
    GP(World) world;
    void SetOnFree(FreeFn f, World* w) { onFree = f; world = w; }
};
struct BodyList {
    GP(Draw) first;
    S32 f4, f8;
    int Has(Body* b)
    {
        for (Draw* d = first; d; d = d->link)
            if (b == d->body) return 1;
        return 0;
    }
};
struct Group { BodyList list; S32 fc; GP(Group) next; };
extern "C" {
extern U32 lbl_80405BD0;
Draw* fn_8023DEF8(BodyList*, Body*);
void fn_80248484(World*, Draw*);
}
static inline int Test(unsigned a, unsigned b) { int f = 1; if (!(a & b)) f = 0; return f; }
static inline int Compare(const Rect& a, const Rect& b, int k)
{
    float d;
    if (k == 0) d = (a.x0 + a.x1) * 0.5f - (b.x0 + b.x1) * 0.5f;
    else d = (a.z0 + a.z1) * 0.5f - (b.z0 + b.z1) * 0.5f;
    if (d > 0.0001f) return 1;
    if (d < -0.0001f) return -1;
    return 0;
}
// The bodies linked twice, sorted along x and along z.
struct Sweep {
    GP(Draw) head[2];
    GP(Draw) tail[2];
    void First(Draw* d, int k)
    {
        tail[k] = d;
        head[k] = d;
        d->nxt[k] = 0;
        d->prv[k] = 0;
    }
    void Append(Draw* d, int k)
    {
        if (!head[k]) First(d, k);
        else {
            d->nxt[k] = 0;
            d->prv[k] = tail[k];
            tail[k]->nxt[k] = d;
            tail[k] = d;
        }
    }
    void Before(Draw* at, Draw* d, int k)
    {
        if (at->prv[k]) at->prv[k]->nxt[k] = d;
        else head[k] = d;
        d->prv[k] = at->prv[k];
        d->nxt[k] = at;
        at->prv[k] = d;
    }
    void Insert(Draw* d)
    {
        for (unsigned k = 0; k < 2; k++) {
            if (!head[k]) {
                First(d, k);
                continue;
            }
            Draw* n = head[k];
            while (n && Compare(n->body->rect, d->body->rect, k) > 0) n = n->nxt[k];
            if (!n) Append(d, k);
            else Before(n, d, k);
        }
    }
};
struct World {
    char pad[0x14];
    Sweep sweep;
    BodyList solid;
    BodyList sorted;
    GP(Group) groups;
};
// Adds a body to the world unless one of its groups or lists has it already.
extern "C" void fn_80246AA8(World* o, Body* b)
{
    for (Group* g = o->groups; g; g = g->next)
        if (g->list.Has(b)) return;
    if (o->solid.Has(b)) return;
    if (o->sorted.Has(b)) return;
    Draw* d;
    if (Test(b->flags, lbl_80405BD0)) d = fn_8023DEF8(&o->sorted, b);
    else d = fn_8023DEF8(&o->solid, b);
    d->SetOnFree(fn_80248484, o);
    o->sweep.Insert(d);
    b->draw = d;
}
