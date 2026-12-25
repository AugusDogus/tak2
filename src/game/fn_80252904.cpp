// ppcdiff-plain: off random pool state: the mark list head (pool+0x30) is rewritten with the caller's stack address M, so the two versions' frame layouts make random-state trials differ by that address only; steered runs give a valid pool and node pool pointer
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0x92800000,V@00001234=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0,V@00001234=0 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0x92800000,V@00001234=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0,V@00001234=1 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0x92800000,V@00001234=4 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0,V@00001234=4 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0x92800000,V@00001234=5 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
// ppcdiff-run: PPC_ARGS=a2=0x92500000,a3=0x92600000 PPC_AFTER=fn_80181434:a1+0=0x92100004 PPC_RET=fn_8021EC98=0,V@00001234=5 PPC_POKE=0x80405750=0x92100000,0x92100034=0x92100100,0x9210010c=0,0x92100110=0xffffffff,0x9210000c=0x100000,0x92100004=0x92300000,0x92500030=0x92900000,0x92900100=0,0x92900104=0x1234,0x92800014=11,0x92800018=22,0x92800010=0,0x9280001c=0x92810000,0x92810028=0x92820000,0x92810024=0,0x92820028=0,0x92820024=0x92810000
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
static inline List* NewList(NodePool* p) { if (p) return new (p) List(p); return new List(p); }
struct Contacts { char d[0x1050]; };
struct Engine { S32 f0; NodePool pool; Contacts a, b; };
// Body with vptr at +0x30: slot 31 = collide with a static buffer, returns a flag mask (1: move again, 4: stop).
struct Body {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS7(d)
    virtual unsigned Collide(Contacts* other, Hit* hit, int);
};
extern "C" {
extern GP(Engine) lbl_80405750;
Hit* fn_8021EC98(Body* a, Contacts* b, NodePool* pool);   // collision test of a body, returns a hit record
}
// Collides the body with the two static buffers, up to five times while it moves, and collects the hits in a new list.
extern "C" unsigned fn_80252904(void* unused, Body* b, GP(List)* out)
{
    NodePool* p = &lbl_80405750->pool;
    p->Rewind();
    *out = NewList(p);
    if (!*out) return 0;
    PoolMark m;
    unsigned flags = 0;
    int i = 0;
    do {
        flags &= ~1;
        Hit* hit = fn_8021EC98(b, &lbl_80405750->b, &lbl_80405750->pool);
        Touches* list;
        if (hit && (list = &hit->touches)->head) {
            Hit* h;
            do {
                h = hit;
                if (list->head->next) {
                    h = NewHit(&lbl_80405750->pool);
                    if (h) {
                        h->touches.Take(list, list->head, h, 0);
                        h->SetCell(hit->f14, hit->f18);
                    } else {
                        h = hit;
                    }
                }
                m.Set(&lbl_80405750->pool);
                flags |= b->Collide(&lbl_80405750->b, h, 0);
                lbl_80405750->pool.Rewind();
                m.Release();
                if (flags & 4) {
                    m.Release();
                    return flags;
                }
                (*out)->Add(h, 1);
            } while (h != hit);
        }
        hit = fn_8021EC98(b, &lbl_80405750->a, &lbl_80405750->pool);
        if (hit) {
            m.Set(&lbl_80405750->pool);
            flags |= b->Collide(&lbl_80405750->a, hit, 0);
            lbl_80405750->pool.Rewind();
            m.Release();
            if (flags & 4) {
                m.Release();
                return flags;
            }
            (*out)->Add(hit, 1);
        }
    } while ((flags & 1) && ++i <= 4);
    m.Release();
    return flags;
}
