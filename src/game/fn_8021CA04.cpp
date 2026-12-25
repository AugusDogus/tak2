#include "port/types.h"
extern "C" {
void* memset(void*, int, unsigned);
int MemFree(void*);   // free
}
struct Y;
struct Z;
extern "C" {
void TerrainMesh__Destroy(Y*, int);   // destructors
void fn_802304BC(Z*, int);
}
struct Y { char p0[0x608]; GP(Y) prev; GP(Y) next; };
struct Z { char p0[0x108]; GP(Z) prev; GP(Z) next; };
struct X { S32 id, key; GP(Y) y; GP(Z) z; GP(X) prev; GP(X) next; };
struct QItem { char p0[0x18]; GP(QItem) prev; GP(QItem) next; };
static inline void Destroy(Y* n) { if (n) TerrainMesh__Destroy(n, 3); }
static inline void Destroy(Z* n) { if (n) fn_802304BC(n, 3); }
static inline void Destroy(X* n) { delete n; }
static inline void Destroy(QItem* n) { delete n; }
// Intrusive doubly linked list that can own its nodes.
template <class T> struct ListBase {
    GP(T) head;
    GP(T) tail;
    S32 own;
    S32 count;
    void Delete(T* n)
    {
        if (head == n) head = n->next;
        else n->prev->next = n->next;
        if (tail == n) tail = n->prev;
        else n->next->prev = n->prev;
        if (own) {
            Destroy(n);
        } else {
            n->prev = 0;
            n->next = 0;
        }
        count--;
    }
    void DeleteAll() { while (head) Delete(head); }
};
template <class T> struct List : ListBase<T> {
    ~List() { if (own) DeleteAll(); }
};
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clearOnFree, f14;
    T& operator[](int i) { return data[i]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    T& At(int k) { k = Wrap(k); return (*this)[k]; }
    void Clear()
    {
        if (clearOnFree && data) memset(data, 0, cap * 4);
        count = 0;
    }
    ~Array() { if (data) PORT_DELETE(data); }
};
// Array of pointers held through a pointer; deletes the elements when it owns them.
template <class T> struct ArrayRef {
    GP(Array<GP(T)>) r;
    S32 own;
    unsigned Count() const { return r->count; }
    void Clear()
    {
        if (own) {
            unsigned n = Count();
            for (unsigned i = 0; i < n; i++) PORT_DELETE(r->At(i));
        }
        r->Clear();
    }
    ~ArrayRef() { Clear(); delete r; }
};
// Free-list pool: the blocks are new[]'d arrays of T.
template <class T> struct Pool {
    GP(T) head;
    S32 n;
    GP(Array<GP(T)>) blocks;
    S32 used;
    ~Pool()
    {
        if (blocks) {
            int c = blocks->count;
            for (int i = 0; i < c; i++) delete[] (T*)(*blocks)[i];
            delete blocks;
            blocks = 0;
        }
    }
};
struct QNode {
    F32 x0, z0, x1, z1;
    List<QItem> items;
    GP(QNode) kids[4];
    Pool<QItem> pool30;
    Pool<QItem> pool40;
    ArrayRef<QNode> nodes;
    S32 f58;
    Array<GP(void)> results;
    ~QNode() {}
};
struct QTree {
    GP(QNode) root;
    void Clear() { delete root; root = 0; }
};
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
    void Release();
};
// The engine's stack-like pool; root is the bottom mark, marks the topmost one.
struct NodePool {
    GP(char) base;
    S32 owns;
    U32 size;
    S32 top;
    S32 last;
    U32 limit;
    S32 f18;
    PoolMark root;
    GP(PoolMark) marks;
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
    void Destroy();
};
inline void PoolMark::Release()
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
// Back to the topmost mark.
inline void NodePool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
inline void NodePool::Destroy()
{
    while (root.next) root.next->Release();
    if (base && owns) MemFree(base);
    base = 0;
    size = 0;
    limit = 0;
    Rewind();
}
struct World {
    S32 f0;
    NodePool pool;
    char p38[0x74 - 0x38];
    ListBase<Y> ys;
    char p84[0x10c4 - 0x84];
    ListBase<Z> zs;
    char p10d4[0x10e4 - 0x10d4];
    QTree tree;
    ListBase<X> xs;
};
// Tears the world down: the two part lists, the quadtree, the pool and the pair list.
extern "C" void fn_8021CA04(World* w)
{
    w->ys.DeleteAll();
    w->zs.DeleteAll();
    w->tree.Clear();
    w->pool.Destroy();
    w->xs.DeleteAll();
}
