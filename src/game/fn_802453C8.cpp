// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8021EC98=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a5=0
// ppcdiff: poke=0x80405750:0x92100000
// ppcdiff: poke=0x92100018:0x400
// ppcdiff: poke=0x92100010:0
// ppcdiff: poke=0x92100004:0x92180000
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
struct List { char pad[0x14]; GP(Hit) hits; };
// Body with vptr at +0x30: slot 31 = collide with another body (other, hit, 0), returns a flag mask.
struct Body {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS7(d)
    virtual unsigned Collide(Body* other, Hit* hit, int);
};
struct Node { GP(Body) o; char pad[0x10]; GP(Node) next; };
struct Bodies {
    GP(Node) head;
    Node* Next(Node* n) { return n ? n->next : head; }
};
extern "C" {
extern GP(Engine) lbl_80405750;
extern U32 lbl_80407084, lbl_80407090;
Hit* fn_8021EC98(Body* a, Body* b, NodePool* pool);   // collision test of two bodies, returns a hit record
}
// Collides body `b` with every node of a list (after n, or from the head when n is 0), building a hit
// record per overlap under a pool mark. Hits whose flags miss lbl_80407090 are linked into the record list at
// (*out)+0x14; stops at the first hit that has them. Returns the accumulated flags.
extern "C" unsigned fn_802453C8(void* unused, GP(List)* out, Body* b, Bodies* list, Node* n)
{
    unsigned flags = lbl_80407084;
    PoolMark m;
    while ((n = list->Next(n)) != 0) {
        Body* o = n->o;
        Hit* hit = fn_8021EC98(b, o, &lbl_80405750->pool);
        if (hit) {
            m.Set(&lbl_80405750->pool);
            unsigned r = b->Collide(o, hit, 0);
            r |= o->Collide(b, hit, 0);
            flags |= r;
            lbl_80405750->pool.Rewind();
            m.Release();
            if (flags & lbl_80407090) {
                m.Release();
                return flags;
            }
            List* l = *out;
            hit->next = l->hits;
            hit->prev = 0;
            hit->linked = 1;
            hit->owner = l;
            l->hits = hit;
        }
    }
    m.Release();
    return flags;
}
