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
struct World {
    char pad0[4];
    NodePool pool;
};
struct Obj { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS1(e) virtual void Q33(void* p, void* r); };
extern "C" {
extern GP(char) lbl_80405750;
void* fn_802538AC(void* a, void* c, void* b, void* p);
}
extern "C" void fn_80253468(void* a, Obj* b, void* c)
{
    PoolMark m;
    m.Set(&((World*)lbl_80405750)->pool);
    void* r = fn_802538AC(a, c, b, lbl_80405750 + 0x38);
    if (r) b->Q33(lbl_80405750 + 0x38, r);
    r = fn_802538AC(a, c, b, lbl_80405750 + 0x1088);
    if (r) b->Q33(lbl_80405750 + 0x1088, r);
    m.Release();
    m.Release();
}
