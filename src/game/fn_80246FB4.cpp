#include "port/types.h"
#include "game/vtab.h"
struct Rect { F32 x0, z0, x1, z1; };
// Body with vptr at +0x30; slot 42 = Update(dt).
struct BodyBase {
    char pad[0x10];
    U32 flags, f14, f18;
    char pad1[0x30 - 0x1c];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS2(f) virtual void Update(float dt);
};
struct Body : BodyBase { char pad2[0x174 - 0x34]; Rect rect; };
struct Mat { S32 a, b, c; };
struct Draw {
    GP(Body) body;
    char pad0[0x1c - 4];
    GP(Draw) parent;
    char pad1[0x28 - 0x20];
    GP(Draw) child;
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
extern U32 kLayer1FBFFFFF, lbl_80405BD0;
Draw* fn_80259998(List*);   // empty
Draw* fn_80259990(List*);   // first
void ProtagonistGroup__ResolveAttachments(World*);
void fn_8023E5B8(Draw*, Mat*, int);
int fn_80247A38(World*, Draw*, List*, List*);
char* fn_80248240(World*, List*);
char* fn_802474DC(World*);
char* ProtagonistGroup__FindSmallestSubgroup(World*);
void fn_802484A4(World*, List*, char*);
void ProtagonistGroup__RemoveEmptySubgroups(World*);
}
struct List {
    GP(Draw) head;
    GP(Draw) tail;
    List() { head = 0; tail = 0; }
    void Add(Draw* d)
    {
        if (d) {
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
    ~List() { while (fn_80259990(this)) Remove(fn_80259990(this)); }
};
// The bodies linked twice, sorted along x and along z.
struct Sweep {
    GP(Draw) head[2];
    GP(Draw) tail[2];
    // Exchanges d and its successor on the axis.
    void Swap(Draw* d, int k)
    {
        Draw* n = d->nxt[k];
        Draw* p = d->prv[k];
        n->prv[k] = p;
        if (p) p->nxt[k] = n;
        else head[k] = n;
        Draw* nn = n->nxt[k];
        d->nxt[k] = nn;
        if (nn) nn->prv[k] = d;
        else tail[k] = d;
        n->nxt[k] = d;
        d->prv[k] = n;
    }
};
struct World { char pad[0x14]; Sweep sweep; Mat solid; Mat sorted; };
static inline int Test(unsigned a, unsigned b) { int f = 1; if (!(a & b)) f = 0; return f; }
static inline int Idle(Draw* d) { return d->parent == 0 && d->child == 0; }
static inline int Compare(const Rect& a, const Rect& b, int k)
{
    float d;
    if (k == 0) d = (a.x0 + a.x1) * 0.5f - (b.x0 + b.x1) * 0.5f;
    else d = (a.z0 + a.z1) * 0.5f - (b.z0 + b.z1) * 0.5f;
    if (d > 0.0001f) return 1;
    if (d < -0.0001f) return -1;
    return 0;
}
static inline void Reset(World* o, Draw* d)
{
    if (d->mode) {
        if (Test(d->body->flags, lbl_80405BD0)) fn_8023E5B8(d, &o->sorted, 0);
        else fn_8023E5B8(d, &o->solid, 0);
        d->mode = 0;
    }
}
// World step for the broad phase: update every node's body, sort the two sweep lists (x, z) by
// centre (bubble sort, epsilon compare), classify the nodes, then build and draw the groups.
extern "C" void fn_80246FB4(World* o, float dt)
{
    ProtagonistGroup__ResolveAttachments(o);
    Draw* d;
    for (d = o->sweep.head[0]; d; d = d->nxt[0]) d->body->Update(dt);
    Sweep& s = o->sweep;
    for (unsigned k = 0; k < 2; k++) {
        int sorted;
        do {
            sorted = 1;
            Draw* n = s.head[k];
            while (n && n->nxt[k]) {
                if (Compare(n->body->rect, n->nxt[k]->body->rect, k) > 0) {
                    s.Swap(n, k);
                    sorted = 0;
                } else {
                    n = n->nxt[k];
                }
            }
        } while (!sorted);
    }
    List roots;
    for (d = o->sweep.head[0]; d; d = d->nxt[0]) {
        int visible = 0;
        if (Test(d->body->f14, kLayer1FBFFFFF) || Test(d->body->f18, kLayer1FBFFFFF)) visible = 1;
        if (!visible && Idle(d)) {
            d->state = 0;
            Reset(o, d);
        } else {
            if (d->parent == 0) {
                roots.Add(d);
                d->state = 2;
            } else {
                d->state = 1;
            }
        }
    }
    while ((d = roots.head) != 0) {
        List l;
        if (!fn_80247A38(o, d, &roots, &l)) {
            Reset(o, d);
        } else {
            char* m = fn_80248240(o, &l);
            if (!m) m = fn_802474DC(o);
            if (!m) m = ProtagonistGroup__FindSmallestSubgroup(o);
            fn_802484A4(o, &l, m);
        }
        ProtagonistGroup__RemoveEmptySubgroups(o);
    }
}
