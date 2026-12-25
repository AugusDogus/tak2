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
    PoolMark() { Clear(); }
    void Release()
    {
        if (node) {
            NodePool* p = node->pool;
            if (this == p->marks) p->marks = prev;
            prev->next = next;
            if (next) next->prev = prev;
            node->~PoolNode();
            p->Free(node);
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
struct Engine { S32 f0; NodePool pool; };
struct List;
struct Hit {
    char pad[0x20];
    GP(List) owner;
    GP(Hit) prev;
    GP(Hit) next;
    char pad1[4];
    S32 linked;
};
struct List {
    char pad[0x14];
    GP(Hit) hits;
    void Add(Hit* h, int own) { h->next = hits; h->prev = 0; h->owner = this; h->linked = own; hits = h; }
};
// Body with vptr at +0x30: slot 31 = collide with another body (other, hit, touched), returns a flag mask.
struct Body {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS6(d)
    virtual int Test(Body* other, Hit* hit, U32* mine, U32* theirs);   // slot 30; out a4=1 a5=1
    virtual unsigned Collide(Body* other, Hit* hit, int);
};
struct Node { GP(Body) o; char pad[0x10]; GP(Node) next; };
struct Bodies {
    GP(Node) head;
    Node* Next(Node* n) { return n ? n->next : head; }
};
extern "C" {
extern GP(Engine) gCollision;
extern U32 lbl_80407084, lbl_80407088, lbl_80407090;
void fn_8023E5B8(Node*, void*, int);
Hit* fn_8021EC98(Body* a, Body* b, NodePool* pool);   // collision test of two bodies, returns a hit record
}
static inline int Has(unsigned a, unsigned b) { int f = 1; if (!(a & b)) f = 0; return f; }
// Like fn_802453C8, but the pair test (slot 30) may settle a hit alone, and nodes that report lbl_80407088 are rebound to `x`.
extern "C" unsigned fn_80244D8C(void* unused, GP(List)* out, Body* b, Bodies* list, Node* n, void* x)
{
    PoolMark m;
    unsigned flags = lbl_80407084;
    n = list->Next(n);
    while (n) {
        Body* o = n->o;
        Node* next = n->next;
        Hit* hit = fn_8021EC98(b, o, &gCollision->pool);
        if (hit) {
            m.Set(&gCollision->pool);
            PORT_TEMP0(U32, mine);
            PORT_TEMP0(U32, theirs);
            if (!b->Test(o, hit, &mine, &theirs) && !o->Test(b, hit, &theirs, &mine)) {
                mine = b->Collide(o, hit, 0);
                theirs = o->Collide(b, hit, Has(mine, lbl_80407088));
            }
            gCollision->pool.Rewind();
            m.Release();
            unsigned r = theirs;
            unsigned k = lbl_80407088;
            if (r & k) fn_8023E5B8(n, x, 0);
            flags |= mine | (theirs & ~k);
            if (flags & lbl_80407090) {
                m.Release();
                return flags;
            }
            (*out)->Add(hit, 1);
        }
        n = next;
    }
    m.Release();
    return flags;
}
