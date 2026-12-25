// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a3=0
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
    void Unpack(Node* c)
    {
        if (c) {
            count = c->n;
            tris = (S32)((char*)c + 4);
            unsigned flags = c->flags;
            S32* src = (S32*)((char*)c + (c->n * 4 + 4));
            for (int j = 0; j < 8; j++, flags >>= 1) {
                if (flags & 1) ch[j] = *src++;
                else ch[j] = 0;
            }
        } else {
            count = 0;
            for (int j = 0; j < 8; j++) ch[j] = 0;
        }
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
struct Box {
    Vec3f lo, hi;
    const Vec3f& Hi() const { return hi; }
    bool Touches(const Cube& s) const
    {
        return !(Hi().x < s.c.x - s.h) && !(lo.x > s.c.x + s.h) && !(Hi().y < s.c.y - s.h) && !(lo.y > s.c.y + s.h)
            && !(Hi().z < s.c.z - s.h) && lo.z <= s.c.z + s.h;
    }
};
struct BoxWalk { Box box; TriList found; };
// Adds the triangles of the node to the list and visits the children that touch the box.
extern "C" void fn_802318BC(BoxWalk* o, Cube* c, Node* node, Box* box)
{
    Blk b;
    b.Unpack(node);
    int n = b.count;
    if (n) {
        int t = b.tris;
        Chunk* k = o->found.Alloc();
        if (k) k->Set(t, n);
    }
    for (int i = 0; i < 8; i++) {
        if (b.ch[i]) {
            Cube q = c->Child(i);
            if (box->Touches(q)) fn_802318BC(o, &q, (Node*)b.ch[i], box);
        }
    }
}
