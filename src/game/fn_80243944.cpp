#include "port/types.h"
#include "game/vtab.h"
// Scoped allocation from the engine's stack-like pool. A PoolMark sits in the pool's mark list and owns one
// small node; releasing it unlinks the mark, destroys the node and gives its block back.
struct NodePool;
struct PoolMark;
struct PoolNode {
    GP(NodePool) pool;
    S32 prev;
    S32 self;
    S32 end;
    PoolNode() {}
    virtual ~PoolNode();
};
extern "C" PoolNode* fn_80181434(PoolNode* n, NodePool* p);   // constructor of the marker node
struct NodePool {
    GP(char) base;
    S32 f4;
    U32 size;
    S32 top;
    S32 last;
    U32 limit;
    char pad[0x30 - 0x18];
    GP(PoolMark) marks;
    char* Alloc(int n)
    {
        int off = top;
        if ((unsigned)(off + n) >= limit) return 0;
        PoolNode* p = (PoolNode*)(base + off);
        p->prev = last;
        last = top;
        top = last + n;
        p->self = top;
        p->end = top;
        return (char*)p;
    }
    void Free(PoolNode* n)
    {
        if (n->end == top) {
            last = n->prev;
            if (last == -1) {
                top = 0;
            } else {
                PoolNode* p = (PoolNode*)(base + last);
                top = p->end;
                p->self = top;
            }
        } else {
            ((PoolNode*)(base + n->self))->prev = n->prev;
            if (n->prev != -1) ((PoolNode*)(base + n->prev))->self = n->self;
        }
    }
    void Rewind();
};
struct PoolMark {
    GP(PoolNode) node;
    GP(PoolMark) prev;
    GP(PoolMark) next;
    S32 top;
    S32 last;
    void Clear()
    {
        node = 0;
        prev = 0;
        next = 0;
        top = 0;
        last = -1;
    }
    PoolNode* Get() const { return node; }
    PoolMark() { Clear(); }
    void Release()
    {
        if (node) {
            NodePool* p = node->pool;
            if (this == p->marks) p->marks = prev;
            prev->next = next;
            if (next) next->prev = prev;
            node->~PoolNode();
            p->Free(Get());
            Clear();
        }
    }
    void Set(NodePool* p)
    {
        Release();
        int off = p->top;
        PoolNode* n = (PoolNode*)p->Alloc(sizeof(PoolNode));
        if (n) {
            fn_80181434(n, p);
            node = n;
            prev = p->marks;
            next = 0;
            top = p->top;
            last = off;
            p->marks->next = this;
            p->marks = this;
        }
    }
};
inline void NodePool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
extern "C" {
extern char lbl_80344E50[];
extern char lbl_8037FE78[];
}
// One touching feature of a hit; a hit with several is split, one per call of the body.
struct Touch {
    char pad[0x20];
    GP(void) owner;
    GP(Touch) prev;
    GP(Touch) next;
};
struct Touches {
    GP(Touch) head;
    void Remove(Touch* t)
    {
        if (t->prev) t->prev->next = t->next;
        else head = t->next;
        if (t->next) t->next->prev = t->prev;
    }
    // Takes t out of another list and makes it the first of this one.
    void Take(Touches* from, Touch* t, void* own, Touch* rest)
    {
        from->Remove(t);
        t->next = rest;
        t->owner = own;
        t->prev = 0;
        head = t;
    }
};
struct Hit {
    GP(NodePool) pool;
    S32 h4, h8, hc;
    GP(char) vt;
    S32 f14, f18;
    Touches touches;
    GP(void) owner;
    GP(Hit) prev;
    GP(Hit) next;
    S32 f2c;
    S32 linked;
    Hit(NodePool* p)
    {
        pool = p;
        vt = lbl_8037FE78;
        f14 = 0;
        f18 = 0;
        touches.head = 0;
        owner = 0;
        prev = 0;
        next = 0;
        linked = 0;
    }
    void SetCell(int a, int b) { f14 = a; f18 = b; }
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, NodePool* p) throw() { return p->Alloc(n); }
};
struct List {
    GP(NodePool) pool;
    S32 h4, h8, hc;
    GP(char) vt;
    GP(Hit) hits;
    List(NodePool* p)
    {
        vt = lbl_80344E50;
        pool = p;
        hits = 0;
    }
    void Add(Hit* h, int own)
    {
        h->next = hits;
        h->prev = 0;
        h->owner = this;
        h->linked = own;
        hits = h;
    }
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, NodePool* p) throw() { return p->Alloc(n); }
};
// throw(): the placement form can return 0, so the constructor call is guarded
static inline Hit* NewHit(NodePool* p) { if (p) return new (p) Hit(p); return new Hit(p); }
struct Contacts { char d[0x1050]; };
struct Engine { S32 f0; NodePool pool; Contacts a, b; };
// Body with vptr at +0x30: slot 31 = collide with another body or a static buffer (other, hit, touched), returns a flag mask.
struct Body {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS7(d)
    virtual unsigned Collide(void* other, Hit* hit, int);
};
struct Node { GP(Body) o; char pad[0x10]; GP(Node) next; };
struct Bodies {
    GP(Node) head;
    Node* Next(Node* n) { return n ? n->next : head; }
};
extern "C" {
extern GP(Engine) gCollision;
extern U32 lbl_80407084, lbl_80407088, lbl_80407090;
Hit* fn_8021EC98(Body* a, void* b, NodePool* pool);   // collision test of a body, returns a hit record
}
static inline int Has(unsigned a, unsigned b) { int f = 1; if (!(a & b)) f = 0; return f; }
// Collides body `b` with every node of a list (after n, or from the head when n is 0) and with the two static
// buffers, and links the hits into *out. Stops at the first hit whose flags have lbl_80407090.
extern "C" unsigned fn_80243944(void* unused, GP(List)* out, Body* b, Bodies* nodes, Node* n)
{
    PoolMark m;
    unsigned flags = lbl_80407084;
    Hit* hit;
    while ((n = nodes->Next(n)) != 0) {
        Body* o = n->o;
        hit = fn_8021EC98(b, o, &gCollision->pool);
        if (hit) {
            m.Set(&gCollision->pool);
            unsigned r = b->Collide(o, hit, 0);
            flags |= r;
            unsigned theirs = o->Collide(b, hit, Has(r, lbl_80407088));
            gCollision->pool.Rewind();
            m.Release();
            flags |= theirs;
            if (flags & lbl_80407090) {
                m.Release();
                return flags;
            }
            (*out)->Add(hit, 1);
        }
    }
    hit = fn_8021EC98(b, &gCollision->b, &gCollision->pool);
    Touches* list;
    if (hit && (list = &hit->touches)->head) {
        Hit* h;
        do {
            h = hit;
            if (list->head->next) {
                h = NewHit(&gCollision->pool);
                if (h) {
                    h->touches.Take(list, list->head, h, 0);
                    h->SetCell(hit->f14, hit->f18);
                } else {
                    h = hit;
                }
            }
            m.Set(&gCollision->pool);
            flags |= b->Collide(&gCollision->b, h, 0);
            gCollision->pool.Rewind();
            m.Release();
            if (flags & lbl_80407090) {
                m.Release();
                return flags;
            }
            (*out)->Add(h, 1);
        } while (h != hit);
    }
    hit = fn_8021EC98(b, &gCollision->a, &gCollision->pool);
    if (hit) {
        m.Set(&gCollision->pool);
        flags |= b->Collide(&gCollision->a, hit, 0);
        gCollision->pool.Rewind();
        m.Release();
        if (flags & lbl_80407090) {
            m.Release();
            return flags;
        }
        (*out)->Add(hit, 1);
    }
    m.Release();
    return flags;
}
