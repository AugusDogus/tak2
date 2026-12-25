#include "port/types.h"
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_80245E6C=0 PPC_FEWVALS=2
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
struct Contacts { char d[0x1050]; };
struct Engine { S32 f0; NodePool pool; Contacts a, b; };
struct Hit;
// Body with vptr at +0x30: slot 32 = handle a pair, 33 = register a contact.
struct Body {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d)
    virtual int Pair(void* other, Hit* hit);
    virtual void Contact(void* other, Hit* hit);
};
struct Node { GP(Body) o; char pad[0x10]; GP(Node) next; };
struct List { GP(Node) head; };
extern "C" {
extern GP(Engine) lbl_80405750;
Hit* fn_80246050(List* o, void* ctx, Body* b, Contacts* buf);
Hit* fn_80245E6C(List* o, void* ctx, Body* b, Body* c);
}
// Resolves the contacts of every body with the two static buffers and with every later body of the list.
extern "C" void fn_80245948(List* o, void* ctx)
{
    PoolMark m;
    m.Set(&lbl_80405750->pool);
    for (Node* a = o->head; a; a = a->next) {
        Body* b = a->o;
        Hit* r = fn_80246050(o, ctx, b, &lbl_80405750->a);
        if (r) b->Contact(&lbl_80405750->a, r);
        r = fn_80246050(o, ctx, b, &lbl_80405750->b);
        if (r) b->Contact(&lbl_80405750->b, r);
        for (Node* n = a->next; n; n = n->next) {
            Body* c = n->o;
            r = fn_80245E6C(o, ctx, b, c);
            if (r && !b->Pair(c, r) && !c->Pair(b, r)) {
                b->Contact(c, r);
                c->Contact(b, r);
            }
        }
    }
    m.Release();
    m.Release();
}
