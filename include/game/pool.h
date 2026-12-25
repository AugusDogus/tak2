#ifndef GAME_POOL_H
#define GAME_POOL_H
#include "port/types.h"
#include "game/array.h"
#include "game/check.h"
#include "game/list.h"

// The first word of a node that is on the free list of a NodePool.
struct PoolLink {
    GP(PoolLink) next;
};

// Free-list pool of T: blocks of perBlock nodes, never given back before the pool dies (descriptive name).
// The constructor of T does not run.
template <class T> struct NodePool {
    GP(T) head;
    S32 perBlock;                 // 0: fixed size, the pool does not grow
    GP(Array<GP(T)>) blocks;
    S32 unk_0C;

#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    static PoolLink* Link(T* p) { return (PoolLink*)(void*)p; }
    NodePool(int n, int initial)
    {
        perBlock = n;
        head = 0;
        unk_0C = 0;
        if (!initial) blocks = 0;
        else Init(initial);
    }
    ~NodePool()
    {
        if (blocks) {
            int c = blocks->count;
            for (int i = 0; i < c; i++) delete[] (PoolLink*)(void*)(*blocks)[i];
            delete blocks;
            blocks = 0;
        }
    }
    void Init(int c)
    {
        if (perBlock == 0) blocks = new Array<GP(T)>(1, 0);
        else blocks = new Array<GP(T)>(8, 4);
        Grow(c);
    }
    // Adds a block of c nodes to the free list.
    int Grow(int c)
    {
        GP(T) blk = PORT_NEW_ARR(T, c);
        if (!blk || !blocks->Add(blk)) return 0;
        T* first;
        T* last;
        T* p = blk;
        for (unsigned i = 0; i < (unsigned)c; i++) {
            if (i == 0) first = p;
            if ((int)i == c - 1) last = p;
            T* nx = p + 1;
            Link(p)->next = Link(nx);
            p = nx;
        }
        Link(last)->next = Link(head);
        head = first;
        return 1;
    }
    T* Alloc()
    {
        if (!blocks) Init(perBlock);
        if (!head) {
            if (!perBlock || !Grow(perBlock)) return 0;
        }
        T* p = head;
        head = (T*)(void*)Link(p)->next;
        return p;
    }
    // Destroys the node and puts it on the free list.
    void Free(T* p)
    {
        if (p) {
            p->~T();
            Link(p)->next = Link(head);
            head = p;
        }
    }
};
// new (pool) T: with throw(), so that the constructor is only called if the pool had a node.
template <class T> inline void* operator new(unsigned, NodePool<T>& pool) throw() { return pool.Alloc(); }
typedef NodePool<PoolLink> NodePoolLink;
SIZE_CHECK(NodePoolLink, 0x10);

// List whose nodes come from its own pool; the list itself does not own them.
template <class T> struct PoolList : List<T> {
    NodePool<T> pool;

#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    PoolList(int perBlock, int initial) : List<T>(0), pool(perBlock, initial) {}
    ~PoolList() { while (head) Free(head); }
    void Free(T* n)
    {
        Remove(n);
        pool.Free(n);
    }
};

#ifndef TAK2_HOST
struct MarkPool;
struct PooledObject;

// Marks a position in a MarkPool: it holds one empty object there, and everything above can be released at once.
struct PoolMark {
    PooledObject* node;
    PoolMark* prev;
    PoolMark* next;
    S32 top;              // 0x0C, the pool's top and last after the allocation
    S32 last;             // 0x10

    void Clear()
    {
        node = 0;
        prev = 0;
        next = 0;
        top = 0;
        last = -1;
    }
    PoolMark()
    {
        node = 0;
        prev = 0;
        next = 0;
        top = 0;
        last = -1;
    }
    PooledObject* Get() const { return node; }
    void Release();
    void Take(MarkPool* p);
    void Set(MarkPool* p);
};
SIZE_CHECK(PoolMark, 0x14);

// Stack-like allocator of the collision world (gCollision + 4, 0x1C000 bytes). Objects are pushed at the top; one that
// is freed below the top only leaves the chain. Scratch memory for one owner at a time is taken from the other end.
struct MarkPool {
    char* base;
    S32 owns;             // 0x04, base was allocated by Create
    U32 size;             // 0x08
    S32 top;              // 0x0C
    S32 last;             // 0x10, offset of the topmost object, -1 if there is none
    U32 limit;            // 0x14, start of the scratch memory
    S32 key;              // 0x18, sign bit: the scratch memory is in use, by the owner that has this key
    PoolMark root;        // 0x1C, bottom of the mark list
    PoolMark* marks;      // 0x30, topmost mark

    void* Alloc(unsigned n);
    void Free(PooledObject* n);
    char* Top() { return base + top; }
    // Releases everything above the topmost mark.
    void Rewind()
    {
        top = marks->top;
        last = marks->last;
        limit = size;
    }
    MarkPool()
    {
        base = 0;
        marks = &root;
        size = 0;
        limit = 0;
        Rewind();
    }
    // Defined inline in the file of the collision world; they use MemAlloc and MemFree.
    void Create(int n);
    void Destroy();
    ~MarkPool();

    bool Locked() const { return key < 0; }
    bool Owns(int k) const { return Locked() && k == key; }
    // Takes the scratch memory; returns the key, 0 if it is in use.
    int Lock()
    {
        if (Locked()) return 0;
        key |= 0x80000000;
        return key;
    }
    void Unlock(int k)
    {
        if (k == key) {
            key = (k & 0x7fffffff) + 1;
            if (key < 0) key = 0;
        }
    }
    void ResetScratch(int k) { if (k == key) limit = size; }
    void* AllocScratch(int k, unsigned n)
    {
        if (k != key) return 0;
        unsigned t = limit;
        limit = t - n;
        if (limit < (unsigned)top) {
            limit = t;
            return 0;
        }
        return base + limit;
    }
};
SIZE_CHECK(MarkPool, 0x34);
OFFSET_CHECK(MarkPool, root, 0x1C);
OFFSET_CHECK(MarkPool, marks, 0x30);

// Base of the objects that live in a MarkPool, or on the heap if pool is 0 (descriptive name).
struct PooledObject {
    MarkPool* pool;
    S32 prev;             // 0x04, offset of the object below, -1 if there is none
    S32 self;             // 0x08, offset of the object above (the end of this one when it was made)
    S32 end;              // 0x0C, offset of the end
    // vtable pointer at 0x10, vtable 0x80344EA0

    void* operator new(unsigned n);
    void* operator new(unsigned n, MarkPool* p) throw();
    void* operator new(unsigned n, void* at) { return at; }
    PooledObject() {}
    PooledObject(MarkPool* p);   // 0x80181434; derived constructors set `pool` themselves
    virtual ~PooledObject() {}                // slot 0, 0x80004328
};
SIZE_CHECK(PooledObject, 0x14);

// The order of these definitions matters: an inline function is only inlined into code that follows it.
inline void* MarkPool::Alloc(unsigned n)
{
    if ((unsigned)(top + n) >= limit) return 0;
    PooledObject* p = (PooledObject*)(base + top);
    p->prev = last;
    last = top;
    top = last + n;
    p->self = top;
    p->end = top;
    return p;
}
inline void MarkPool::Free(PooledObject* n)
{
    if (n->end == top) {
        last = n->prev;
        if (last == -1) {
            top = 0;
        } else {
            PooledObject* p = (PooledObject*)(base + last);
            top = p->end;
            p->self = top;
        }
    } else {
        ((PooledObject*)(base + n->self))->prev = n->prev;
        if (n->prev != -1) ((PooledObject*)(base + n->prev))->self = n->self;
    }
}
inline void* PooledObject::operator new(unsigned n) { return ::operator new(n); }
inline void* PooledObject::operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
inline void PoolMark::Release()
{
    if (node) {
        MarkPool* p = node->pool;
        if (this == p->marks) p->marks = prev;
        prev->next = next;
        if (next) next->prev = prev;
        node->~PooledObject();
        p->Free(node);
        Clear();
    }
}
inline void PoolMark::Take(MarkPool* p)
{
    int off = p->top;
    PooledObject* n = (PooledObject*)p->Alloc(sizeof(PooledObject));
    if (n) {
        new ((void*)n) PooledObject(p);
        node = n;
        prev = p->marks;
        next = 0;
        top = p->top;
        last = off;
        p->marks->next = this;
        p->marks = this;
    }
}
inline PooledObject::PooledObject(MarkPool* p) { pool = p; }
inline void PoolMark::Set(MarkPool* p)
{
    Release();
    Take(p);
}
// Deletes an object, whether it lives in a pool or on the heap. The caller tests for null.
inline void PoolDelete(PooledObject* n)
{
    if (n->pool) {
        n->~PooledObject();
        n->pool->Free(n);
    } else {
        delete n;
    }
}

// Growable array of plain values. In a pool it must be the topmost object and grows in place; on the heap (pool 0) it
// is reallocated in steps of `grow`. Declare `extern template struct PooledArray<E>;` before the first use.
template <class E> struct PooledArray : PooledObject {
    S32 grow;             // 0x14
    S32 count;            // 0x18
    S32 cap;              // 0x1C
    E* data;              // 0x20

    PooledArray(MarkPool* p) : PooledObject(p)
    {
        cap = 0;
        count = 0;
        data = (E*)p->Top();
    }
    PooledArray(int g) : PooledObject(0)
    {
        cap = 0;
        count = 0;
        grow = g;
        data = 0;
    }
    virtual ~PooledArray();   // slot 0
    int Count() const { return count; }
    E& operator[](int i) { return data[i]; }
    // Moves the top of the pool up by n bytes.
    char* Extend(int n)
    {
        MarkPool* p = pool;
        unsigned old = p->top;
        unsigned end1 = old + n;
        if (end1 >= p->limit) return 0;
        p->top = end1;
        self = p->top;
        end = p->top;
        return p->base + old;
    }
    bool Resize(int n)
    {
        E* nd = new E[n];
        if (!nd) return false;
        for (int i = 0; i < cap; i++) nd[i] = data[i];
        if (data) operator delete[](data);
        data = nd;
        cap = n;
        return true;
    }
    bool ExtendBy(int extra)
    {
        if (!Extend(extra * sizeof(E))) return false;
        cap += extra;
        return true;
    }
    bool Reserve(int n)
    {
        int extra = n - cap;
        if (extra > 0) {
            if (!pool) {
                int add = grow;
                while (add < extra) add += grow;
                if (!Resize(cap + add)) return false;
            } else {
                if (!ExtendBy(extra)) return false;
            }
        }
        return true;
    }
    // Appends n elements, not initialised; returns the first.
    E* Alloc(int n)
    {
        int extra = n + count - cap;
        if (extra > 0) {
            if (!pool) {
                int add = grow;
                while (add < extra) add += grow;
                if (!Resize(cap + add)) return 0;
            } else {
                if (!ExtendBy(extra)) return 0;
            }
        }
        E* d = data + count;
        count += n;
        return d;
    }
};
#endif

// The same operations on raw memory, for code that does not use the classes yet.
#define PF(T, p, off) PORT_F(T, p, off)
inline void PoolNodeDtor(char* n, int flags)
{
    char* vt = PF(char*, n, 0x10);
    PORT_FNAT(void, (void*, int), vt, 0xc)(n + PF(short, vt, 0x8), flags);
}
inline void PoolFree(char* pool, char* n)
{
    if (PF(int, n, 0xc) == PF(int, pool, 0xc)) {
        int prev = PF(int, n, 0x4);
        PF(int, pool, 0x10) = prev;
        if (prev == -1) {
            PF(int, pool, 0xc) = 0;
        } else {
            char* p = PF(char*, pool, 0x0) + prev;
            int t = PF(int, p, 0xc);
            PF(int, pool, 0xc) = t;
            PF(int, p, 0x8) = t;
        }
    } else {
        PF(int, PF(char*, pool, 0x0) + PF(int, n, 0x8), 0x4) = PF(int, n, 0x4);
        if (PF(int, n, 0x4) != -1) PF(int, PF(char*, pool, 0x0) + PF(int, n, 0x4), 0x8) = PF(int, n, 0x8);
    }
}
inline void PoolDelete(char* n)
{
    if (PF(char*, n, 0x0)) {
        PoolNodeDtor(n, 2);
        PoolFree(PF(char*, n, 0x0), n);
    } else {
        PoolNodeDtor(n, 3);
    }
}
#endif
