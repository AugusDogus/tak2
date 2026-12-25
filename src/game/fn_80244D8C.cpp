// ppcdiff-plain: off the pool global lbl_80405750 is 0 in the DOL image, so unsteered runs put the pool at address 4 where every list pointer aliases it (harness artefact, identical once the pool is a real pointer)
// ppcdiff-coverage: the RelH copies at the loop top, on the early exit and after the loop are unreachable (every iteration that links H releases it before the next test), 169 instructions
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x81000014=-1,0x80407090=0 PPC_VRET=1 PPC_ARGS=a5=0
// ppcdiff-coverage: the RelH copies at the loop top, on the early exit and after the loop are unreachable (every iteration that links H releases it before the next test), about 150 instructions
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_POKE=0x80405750=0x81000000
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x80407090=0 PPC_VRET=0
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x80407090=0,0x80407088=0x10 PPC_VRET=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x80407090=-1
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x81000034=0x81000100,0x80407090=0 PPC_VRET=1
// ppcdiff-plain: off the pool global lbl_80405750 is 0 in the DOL image, so unsteered runs put the pool at address 4 where every list pointer aliases it (harness artefact, identical once the pool is a real pointer)
// ppcdiff-coverage: the RelH copies at the loop top, on the early exit and after the loop are unreachable (every iteration that links H releases it before the next test), about 150 instructions
// ppcdiff-run: PPC_ARGFILL=1 PPC_VARGFILL=1 PPC_SEEDSTUB=1 PPC_POKE=0x80405750=0x81000000,0x81000010=0x100,0x81000018=0x1000,0x81000004=0x82000000,0x82000100=0x81000004,0x80407090=0,0x80407088=-1 PPC_VRET=0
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
extern GP(Engine) lbl_80405750;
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
        Hit* hit = fn_8021EC98(b, o, &lbl_80405750->pool);
        if (hit) {
            m.Set(&lbl_80405750->pool);
            PORT_TEMP0(U32, mine);
            PORT_TEMP0(U32, theirs);
            if (!b->Test(o, hit, &mine, &theirs) && !o->Test(b, hit, &theirs, &mine)) {
                mine = b->Collide(o, hit, 0);
                theirs = o->Collide(b, hit, Has(mine, lbl_80407088));
            }
            lbl_80405750->pool.Rewind();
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
