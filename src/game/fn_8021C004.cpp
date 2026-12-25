// ppcdiff-plain: off with moderate random values (--sane) the record loop count read from the stubbed fn_80274F60 block is unbounded (step limit); the steered runs below fix the count and pass with and without --sane
// ppcdiff-coverage: the 98 uncovered instructions are dead for this caller: PoolInit tests the length it has just set to 0x20 (both inlined copies), and ArrAdd grow/insert paths need a full array, but the arrays were created empty a few lines earlier
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80274F60=0x92900000 PPC_AFTER=fn_80274F60:a4+0=100 PPC_POKE=0x9290001c=0x01000000,0x92500034=0x92510000,0x925010e4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80274F60=0x92900000 PPC_AFTER=fn_80274F60:a4+0=100 PPC_POKE=0x9290001c=0x03000000,0x92500034=0x92510000,0x925010e4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80274F60=0x92900000 PPC_AFTER=fn_80274F60:a4+0=100 PPC_FEWVALS=3 PPC_CMPVALS=1 PPC_POKE=0x9290001c=0x02000000,0x92500034=0x92510000,0x925010e4=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_80274F60=0x92900000 PPC_AFTER=fn_80274F60:a4+0=100 PPC_POKE=0x9290001c=0x01000000,0x92500034=0x92510000,0x925010e4=0x92700000
#include "port/types.h"
#include "math/vec.h"
#ifdef TAK2_HOST
#include <string.h>
#include <new>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
inline void* operator new(unsigned, void* p) { return p; }
#endif
struct Header;
struct World;
extern "C" {
Header* fn_80274F60(int, const char*, int, S32*);   // load a resource
int fn_801BAC74(void*);          // engine heap free
char* fn_801BA0CC(int, int);     // engine heap alloc
void fn_80237904(F32*);          // makes a rectangle square
int fn_8021CF54(World*, int, int);
void fn_8021D368(World*);
}
static inline S32 Swap(S32 in)
{
    S32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline F32 Swap(F32 in)
{
    F32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline void SwapAt(S32& v) { v = Swap(v); }
static inline void SwapAt(Vec3f& v)
{
    v.x = Swap(v.x);
    v.y = Swap(v.y);
    v.z = Swap(v.z);
}
// XZ rectangle.
template <class T> inline void Swap(T& a, T& b) { T t = a; a = b; b = t; }
struct Rect {
    F32 x0, z0, x1, z1;
    Rect() {}
    Rect(float a, float b, float c, float d) { x0 = a; z0 = b; x1 = c; z1 = d; }
    void Set(float a, float b, float c, float d)
    {
        x0 = a;
        z0 = b;
        x1 = c;
        z1 = d;
    }
    const Rect& Ref() const { return *this; }
    void Grow(float k)
    {
        float w = (x1 - x0) * k;
        float h = (z1 - z0) * k;
        x0 -= w;
        x1 += w;
        z0 -= h;
        z1 += h;
    }
};
struct Part {
    Vec3f lo, hi;
    S32 id;
};
// The resource: version, bounds, part count and the parts.
struct Header {
    S32 version;
    Vec3f lo, hi;
    S32 count;
    Part parts[1];
    Rect Bounds() const
    {
        Rect r(lo.x, lo.z, hi.x, hi.z);
        return r;
    }
};
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Array(int c, int g, int clear = 0)
    {
        data = PORT_NEW_ARR(T, c);
        count = 0;
        cap = c;
        grow = g;
        clearOnFree = clear;
        f14 = 0;
        if (clearOnFree && data) memset(data, 0, c * sizeof(T));
    }
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)PORT_NEW_ARR(char, newSize);
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
    // Appends n null entries.
    void Fill(int n) { for (int i = 0; i < n; i++) Add(0); }
};
// Free-list pool: blocks of n nodes; the first word of a free node points to the next one.
template <class T> struct Pool {
    GP(T) head;
    S32 n;
    GP(Array<GP(T)>) blocks;
    S32 used;
    Pool(int perBlock, int initial)
    {
        n = perBlock;
        head = 0;
        used = 0;
        if (!initial) blocks = 0;
        else Init(initial);
    }
    void Init(int c)
    {
        if (n == 0) blocks = new Array<GP(T)>(1, 0);
        else blocks = new Array<GP(T)>(8, 4);
        Grow(c);
    }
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
            p->next = nx;
            p = nx;
        }
        last->next = head;
        head = first;
        return 1;
    }
};
struct ItemList {
    GP(void) head;
    GP(void) tail;
    S32 own;
    S32 count;
    ItemList() { head = tail = 0; own = 0; count = 0; }
};
struct Tree;
struct FreeNode {
    GP(FreeNode) next;
    char pad4[0x2c];
};
struct FreeItem {
    GP(FreeItem) next;
    char pad4[0x1c];
};
struct ItemRef {
    GP(Array<GP(void)>) a;
    S32 owns;
    ItemRef(int c, int g, int own = 0) { a = new Array<GP(void)>(c, g); owns = own; }
};
struct Node {
    Rect box;
    ItemList items;
    GP(Node) kids[4];
};
// Quadtree root with its pools and the items of all shapes.
struct Tree {
    Node root;
    Pool<FreeNode> nodes;
    Pool<FreeItem> itemPool;
    ItemRef items;
    F32 minArea;
    Array<GP(void)> results;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Tree(const Rect& r, float minSize) : nodes(0x20, 0x20), itemPool(0x20, 0x40), items(0x40, 0x20), results(0x40, 0x40)
    {
        results.Fill(0);  // starts empty; the loop leaves no code, only its stack slot
        Rect b = r;
        Rect u;
        b.Set(r.x0, r.z0, r.x1, r.z1);
        if (!(b.x0 <= b.x1)) Swap(b.x1, b.x0);
        if (!(b.Ref().z0 <= b.Ref().z1)) Swap(b.z1, b.z0);
        fn_80237904(&b.x0);
        b.Grow(0.5f);
        root.box.Set(b.x0, b.z0, b.x1, b.z1);
        root.kids[3] = 0;
        root.kids[2] = 0;
        root.kids[1] = 0;
        root.kids[0] = 0;
        minArea = minSize * minSize;
    }
};
struct TreeRef {
    GP(Tree) t;
    void Create(const Rect& r) { if (!t) t = new Tree(r, 1.0f); }
};
struct PoolMark { S32 w[3]; S32 top, last; };
// The engine's stack-like pool; root is the bottom mark, marks the topmost one.
struct MarkPool {
    GP(char) base;
    S32 owns;
    U32 size;
    S32 top;
    S32 last;
    U32 limit;
    S32 f18;
    PoolMark root;
    GP(PoolMark) marks;
    void Rewind()
    {
        top = marks->top;
        last = marks->last;
        limit = size;
    }
    void Create(int n)
    {
        if (base && owns) fn_801BAC74(base);
        base = fn_801BA0CC(n, 8);
        f18 = 0;
        owns = 1;
        size = n;
        limit = n;
        Rewind();
    }
};
struct Filter {
    GP(void) vt;
    GP(MarkPool) pool;
    void Set(MarkPool* p) { pool = p; }
};
struct World {
    GP(Header) file;
    MarkPool pool;
    char p38[0x10d4 - 0x38];
    Filter filter;
    char p10dc[0x10e4 - 0x10dc];
    TreeRef tree;
};
// Loads the world resource, byte-swaps it, sets up the pool and, on first use, the quadtree over the bounds.
extern "C" int fn_8021C004(World* o, int name)
{
    S32 size;
    Header* h = fn_80274F60(0x283, "1000", name, &size);
    o->file = h;
    if (!h || size == 0) return 0;
    SwapAt(h->version);
    SwapAt(h->lo);
    SwapAt(h->hi);
    SwapAt(h->count);
    for (int i = 0; i < h->count; i++) {
        Part* p = &h->parts[i];
        SwapAt(p->lo);
        SwapAt(p->hi);
        SwapAt(p->id);
    }
    o->pool.Create(0x1c000);
    o->filter.Set(&o->pool);
    o->tree.Create(o->file->Bounds());
    fn_8021CF54(o, 0, name);
    fn_8021D368(o);
    return 1;
}
