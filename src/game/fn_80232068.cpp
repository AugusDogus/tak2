// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=0
#include "port/types.h"
#include "math/vec.h"
// Scratch pool of the triangle walks: entries are taken from the top, one owner at a time (id < 0: locked).
struct Pool {
    GP(char) base;
    S32 p4, p8;
    U32 lo;
    S32 p10;
    U32 cur;
    S32 id;
    bool Locked() const { return id < 0; }
    bool Owns(int k) const { return Locked() && k == id; }
    int Lock()
    {
        if (Locked()) return 0;
        id |= 0x80000000;
        return id;
    }
    void Unlock(int k)
    {
        if (k == id) {
            id = (k & 0x7fffffff) + 1;
            if (id < 0) id = 0;
        }
    }
    void Reset(int k) { if (k == id) cur = p8; }
    void* AllocTop(int k, unsigned size)
    {
        if (k != id) return 0;
        unsigned t = cur;
        cur = t - size;
        if (cur < lo) {
            cur = t;
            return 0;
        }
        return base + cur;
    }
};
struct Tri { S32 mark; };
// Triangles of one octree node.
struct Chunk {
    GP(GP(Tri)) tris;
    S32 count;
    void Set(int t, int n) { tris = (GP(Tri)*)t; count = n; }
};
// The chunks found by a walk, and a cursor over their triangles.
struct TriList {
    GP(Pool) pool;
    S32 count;
    GP(Chunk) chunks;
    S32 id;
    S32 i, j;
    void Release()
    {
        if (pool && id) pool->Unlock(id);
        id = 0;
    }
    void Begin(Pool* p)
    {
        if (pool && id) pool->Unlock(id);
        pool = p;
        id = 0;
        if (!pool->Owns(id)) id = pool->Lock();
        count = 0;
        pool->Reset(id);
        i = 0;
        j = 0;
    }
    int Count() const { return count; }
    Chunk* Alloc()
    {
        Chunk* p = (Chunk*)pool->AllocTop(id, sizeof(Chunk));
        if (!p) return 0;
        count++;
        chunks = p;
        return p;
    }
    Chunk& At(int k) { return chunks[count - k - 1]; }
    // Next triangle that was not visited with this key yet.
    Tri* Next(int key)
    {
        while (i != Count()) {
            if (j == At(i).count) {
                i++;
                if (i == count) { Release(); return 0; }
                j = 0;
            }
            Tri* t = At(i).tris[j++];
            if (t->mark != key) {
                t->mark = key;
                return t;
            }
        }
        Release();
        return 0;
    }
};
// Octree node as stored: triangle count, triangles, then one word for every child whose bit is set.
struct Node { U16 flags, n; S32 w[1]; };
// Octree node, unpacked: eight child words, 0 where there is no child.
struct Blk {
    S32 count;
    S32 tris;
    S32 ch[8];
    Blk() {}
    void SetCount(int n) { count = n; }
    void SetTris(int t) { tris = t; }
    void Unpack(Node* c)
    {
        if (c) {
            SetCount(c->n);
            SetTris((S32)((char*)c + 4));
            unsigned flags = c->flags;
            S32* src = (S32*)((char*)c + (c->n * 4 + 4));
            S32* out = ch;
            for (int j = 0; j < 8; j++, flags >>= 1) {
                if (flags & 1) out[j] = *src++;
                else out[j] = 0;
            }
        } else {
            count = 0;
            for (int j = 0; j < 8; j++) ch[j] = 0;
        }
    }
    Blk(Node* c) { Unpack(c); }
    Blk& operator=(const Blk& o)
    {
        count = o.count;
        tris = o.tris;
        for (int i = 0; i < 8; i++) ch[i] = o.ch[i];
        return *this;
    }
};
extern "C" Vec3f lbl_803D56AC[];   // directions of the eight child cells
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
struct Cube {
    Vec3f c;
    F32 h;
    Cube& operator=(const Cube& o) { c = o.c; h = o.h; return *this; }
    // The child cell in direction i.
    Cube Child(int i) const
    {
        float s = h * 0.5f;
        Vec3f p = c + lbl_803D56AC[i] * s;
        Cube r;
        r.c = p;
        r.h = s;
        return r;
    }
    bool Contains(const Vec3f& p) const
    {
        float x = p.x - c.x, y = p.y - c.y, z = p.z - c.z;
        float r = h;
        Vec3f a = Abs(Vec3f(x, y, z));
        return !(a.x > r) && !(a.y > r) && a.z <= r;
    }
};
struct Cell : Blk {
    Cube box;
    Cell() {}
    Cell(const Cube& n, Node* c) : Blk(c), box(n) {}
    bool Contains(const Vec3f& p) const { return box.Contains(p); }
    // Number of the child cell that p is in.
    int Side(const Vec3f& p) const
    {
        Vec3f d = p - box.c;
        int r = d.x < 0.0f;
        if (!(d.y >= 0.0f)) r |= 2;
        if (!(d.z >= 0.0f)) r |= 4;
        return r;
    }
    Cell Child(int i) const
    {
        Cell r(box.Child(i), (Node*)ch[i]);
        return r;
    }
};
// Path from the root cell to the current one.
struct CellStack {
    Cell cells[32];
    S32 top;
    Cell& Top() { return cells[top]; }
    bool Contains(const Vec3f& p) { return Top().Contains(p); }
    int Side(const Vec3f& p) { return Top().Side(p); }
    int Depth() const { return top; }
    void Pop() { top--; }
    void Down(int i) { cells[top + 1] = cells[top].Child(i); top++; }
};
struct Extent {
    Vec3f mid, ext;
    void Set(const Vec3f& a, const Vec3f& b) { mid = (a + b) * 0.5f; ext = b - mid; }
};
struct SegWalk {
    Vec3f from, to;
    Extent bounds;
    Vec3f pos;
    F32 step;
    Cube root;
    GP(Node) node;
    U32 depth;
    GP(Pool) pool;
    S32 stop;
    Vec3f stopPos;
    S32 done;
    CellStack stack;
    TriList found;
};
extern "C" int fn_802323FC(SegWalk* o);
static inline bool Reached(SegWalk* o)
{
    bool r = false;
    if (o->stop && o->stack.Contains(o->stopPos)) r = true;
    return r;
}
// Next triangle along the segment, 0 at its end or behind the stop position.
extern "C" Tri* fn_80232068(SegWalk* o, int key)
{
    Tri* t = o->found.Next(key);
    while (!t) {
        if (Reached(o) || o->done) return 0;
        fn_802323FC(o);
        t = o->found.Next(key);
    }
    return t;
}
