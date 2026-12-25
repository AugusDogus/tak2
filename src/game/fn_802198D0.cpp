#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8037FEA8[], lbl_8037FEC0[], lbl_8037FED8[];
extern GP(Vec3f) lbl_803A81F4[];
}
struct Arena;
// A block taken from an arena; the vtable pointer follows at +0x10.
struct Block {
    GP(Arena) arena;
    S32 prev;
    S32 top, end;
};
struct BlockV : Block {
    virtual void D(int);   // destructor (2: destroy in place, 3: delete)
};
// Bump allocator with block headers.
struct Arena {
    GP(char) base;
    S32 p4, p8;
    U32 used;
    S32 last;
    U32 size;
    Block* At(const S32& off) { return (Block*)(base + off); }
    char* Top() { return base + used; }
    void* Alloc(unsigned n)
    {
        if (used + n >= size) return 0;
        Block* p = (Block*)(base + used);
        p->prev = last;
        last = used;
        used += n;
        p->top = used;
        p->end = used;
        return p;
    }
    void Free(Block* n)
    {
        if (n->end == (S32)used) {
            last = n->prev;
            if (last == -1) used = 0;
            else {
                Block* t = At(last);
                used = t->end;
                t->top = used;
            }
        } else {
            Block* p = At(n->top);
            p->prev = n->prev;
            if (n->prev != -1) At(n->prev)->top = n->top;
        }
    }
};
// Growable array in an arena (grows at the arena's end) or on the heap.
template <class E> struct ArenaArray : Block {
    GP(char) vt;
    S32 grow, count, cap;
    GP(E) data;
    ArenaArray(Arena* a)
    {
        vt = E::Table();
        arena = a;
        cap = 0;
        count = 0;
        data = (E*)a->Top();
    }
    ArenaArray(int g)
    {
        vt = E::Table();
        arena = 0;
        cap = 0;
        count = 0;
        grow = g;
        data = 0;
    }
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Arena* a) throw() { return a->Alloc(n); }
    int Count() const { return count; }
    char* Extend(int size)
    {
        Arena* p = arena;
        unsigned old = p->used;
        unsigned top1 = old + size;
        if (top1 >= p->size) return 0;
        p->used = top1;
        top = p->used;
        end = p->used;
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
            if (!arena) {
                int add = grow;
                while (add < extra) add += grow;
                if (!Resize(cap + add)) return false;
            } else {
                if (!ExtendBy(extra)) return false;
            }
        }
        return true;
    }
    E* Alloc(int n)
    {
        int extra = n + count - cap;
        if (extra > 0) {
            if (!arena) {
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
template <class E> inline ArenaArray<E>* NewArray(Arena* a, E*)
{
    if (a) return new (a) ArenaArray<E>(a);
    return new ArenaArray<E>(5);
}
static inline void Release(Block* a)
{
    BlockV* n = (BlockV*)a;
    if (n) {
        if (n->arena) {
            n->D(2);
            n->arena->Free(n);
        } else
            n->D(3);
    }
}
struct T24 { unsigned char b0, b1, b2; int Get() const { return b0 | (b1 << 8) | (b2 << 16); } };
struct Tri {
    S32 id;                // last query that returned this triangle
    S32 f4;
    Vec3f n;
    S32 i14, i18;
    T24 i1c;
    unsigned char set;
    Vec3f N() const { return n; }
    Vec3f& P0() { return lbl_803A81F4[set][i14]; }
    Vec3f& P1() { return lbl_803A81F4[set][i18]; }
    Vec3f& P2() { return lbl_803A81F4[set][i1c.Get()]; }
};
struct Bounds {
    Vec3f min, max;
    const Vec3f& Min() const { return min; }
    const Vec3f& Max() const { return max; }
    void Set(const Vec3f& a, const Vec3f& b) { min = a; max = b; }
};
struct Edge {
    S32 a, b, c, d, e, f;
    Edge() {}
    static char* Table() { return lbl_8037FEC0; }
};
struct Face {
    GP(Tri) tri;
    Edge edges[3];
    static char* Table() { return lbl_8037FEA8; }
};
struct Vert {
    S32 a, b;
    static char* Table() { return lbl_8037FED8; }
};
// Triangles found by a query, with the edge and vertex arrays built from them later.
struct Hits {
    S32 f0;
    GP(Arena) arena;
    S32 open;
    GP(ArenaArray<Face>) faces;
    GP(ArenaArray<Edge>) edges;
    GP(ArenaArray<Vert>) verts;
    bool Begin(Arena* a)
    {
        Release(verts);
        Release(edges);
        Release(faces);
        arena = a;
        edges = 0;
        verts = 0;
        faces = NewArray(a, (Face*)0);
        if (!faces) return false;
        open = 1;
        return true;
    }
    void Add(Tri* t)
    {
        Face* f = faces->Alloc(1);
        if (f) f->tri = t;
    }
    void End()
    {
        if (open) {
            int n = faces->count;
            if (n <= 0) {
                Release(faces);
                faces = 0;
            } else {
                n *= 3;
                edges = NewArray(arena, (Edge*)0);
                if (edges && !edges->Reserve(n)) {
                    Release(edges);
                    edges = 0;
                }
                verts = NewArray(arena, (Vert*)0);
                if (verts && !verts->Reserve(n)) {
                    Release(verts);
                    verts = 0;
                }
            }
            open = 0;
        }
    }
    int Count() const
    {
        if (faces) return faces->Count();
        return 0;
    }
};
struct Seg { GP(GP(Tri)) items; S32 n; };
struct SegStack {
    char pad[0x18];
    S32 stamp;
    void Close(int s)
    {
        if (s == stamp) {
            stamp = (s & 0x7fffffff) + 1;
            if (stamp < 0) stamp = 0;
        }
    }
};
// Triangle lists gathered by fn_8023165C; valid as long as the stamp is the stack's.
struct SegList {
    GP(SegStack) stack;
    S32 n;
    GP(Seg) segs;
    S32 stamp;
    int Count() const { return n; }
    Seg& Top(int i) const { return segs[n - i - 1]; }
    void Close()
    {
        if (stack && stamp) stack->Close(stamp);
        stamp = 0;
    }
};
// Walks the lists, last one first.
struct TriIter {
    SegList list;
    S32 i, j;
    Tri* Next(int id)
    {
        while (i != list.Count()) {
            if (j == list.Top(i).n) {
                i++;
                if (i == list.Count()) {
                    list.Close();
                    return 0;
                }
                j = 0;
            }
            Tri* t = list.Top(i).items[j++];
            if (t->id != id) {
                t->id = id;
                return t;
            }
        }
        list.Close();
        return 0;
    }
};
struct TriQuery {
    Bounds box;
    TriIter it;
};
struct Part {
    U32 layers;
    S32 pad[6];
    S32 id;
    S32 pad2[4];
    int Id() const { return id; }
};
struct Mesh {
    GP(U32) layers;
    Part parts[32];
    S32 n;
    S32 f608;
    GP(Mesh) next;
    bool Active(const Part& p) const { return (p.layers & *layers) != 0; }
};
extern "C" int fn_8023165C(TriQuery* q, Part* p, SegStack* s);
struct MeshIter {
    GP(Mesh) mesh;
    GP(SegStack) stack;
    S32 i;
    TriQuery q;
    bool First()
    {
        for (i = 0; i < mesh->n; i++) {
            Part& p = mesh->parts[i];
            if (mesh->Active(p) && fn_8023165C(&q, &p, stack)) return true;
        }
        return false;
    }
    Tri* Next()
    {
        Tri* t;
        Tri* s = q.it.Next(mesh->parts[i].Id());
        t = s;
        if (s) return t;
        for (i++; i < mesh->n; i++) {
            Part& p = mesh->parts[i];
            if (mesh->Active(p) && fn_8023165C(&q, &p, stack)) {
                Tri* s = q.it.Next(p.id);
                t = s;
                if (s) return t;
            }
        }
        return 0;
    }
};
struct WorldIter {
    GP(Mesh) cur;
    MeshIter it;
    bool First(Mesh* m)
    {
        cur = m;
        while (cur) {
            it.mesh = cur;
            if (it.First()) break;
            cur = cur->next;
        }
        return cur != 0;
    }
    Tri* Next()
    {
        Tri* t = it.Next();
        while (!t && (cur = cur->next)) {
            it.mesh = cur;
            if (it.First()) t = it.Next();
        }
        return t;
    }
};
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    float x = Y(a) * Z(b) - Y(b) * Z(a);
    float y = -(X(a) * Z(b) - X(b) * Z(a));
    float z = X(a) * Y(b) - X(b) * Y(a);
    Self(r).Set(x, y, z);
    return r;
}
// The projections p and q of the triangle lie beyond the box radius r on opposite sides of the cross product axis.
#define APART(p, q, r) (((p) > (r) && (q) < -(r)) || ((p) < -(r) && (q) > (r)))
// Separating axis test of a triangle against an axis aligned box.
static inline bool Touches(const Bounds& b, const Vec3f& p0, const Vec3f& p1, const Vec3f& p2, const Vec3f& n)
{
    if (p0.x > b.Max().x && p1.x > b.Max().x && p2.x > b.Max().x) return false;
    if (p0.x < b.Min().x && p1.x < b.Min().x && p2.x < b.Min().x) return false;
    if (p0.y > b.Max().y && p1.y > b.Max().y && p2.y > b.Max().y) return false;
    if (p0.y < b.Min().y && p1.y < b.Min().y && p2.y < b.Min().y) return false;
    if (p0.z > b.Max().z && p1.z > b.Max().z && p2.z > b.Max().z) return false;
    if (p0.z < b.Min().z && p1.z < b.Min().z && p2.z < b.Min().z) return false;
    Vec3f c = (b.Min() + b.Max()) * 0.5f;
    Vec3f h = (b.Max() - b.Min()) * 0.5f;
    Vec3f v0 = p0 - c.Ref();
    Vec3f v1 = p1 - c.Ref();
    Vec3f v2 = p2 - c.Ref();
    if (__builtin_fabsf(Dot(n, v0)) > Dot(h, Abs(n))) return false;
    Vec3f c0 = Cross(v1, v0);
    Vec3f c1 = Cross(v2, v1);
    Vec3f c2 = Cross(v0, v2);
    Vec3f a = Abs(v1 - v0);
    Vec3f s = c1 + c2;
    float r = h.y * a.z + h.z * a.y + 1e-4f;
    if (APART(c0.x, s.x, r)) return false;
    r = h.x * a.z + h.z * a.x + 1e-4f;
    if (APART(c0.y, s.y, r)) return false;
    r = h.x * a.y + h.y * a.x + 1e-4f;
    if (APART(c0.z, s.z, r)) return false;
    a = Abs(v2 - v1);
    s = c0 + c2;
    r = h.y * a.z + h.z * a.y + 1e-4f;
    if (APART(c1.x, s.x, r)) return false;
    r = h.x * a.z + h.z * a.x + 1e-4f;
    if (APART(c1.y, s.y, r)) return false;
    r = h.x * a.y + h.y * a.x + 1e-4f;
    if (APART(c1.z, s.z, r)) return false;
    a = Abs(v0 - v2);
    s = c0 + c1;
    r = h.y * a.z + h.z * a.y + 1e-4f;
    if (APART(c2.x, s.x, r)) return false;
    r = h.x * a.z + h.z * a.x + 1e-4f;
    if (APART(c2.y, s.y, r)) return false;
    r = h.x * a.y + h.y * a.x + 1e-4f;
    if (APART(c2.z, s.z, r)) return false;
    return true;
}
struct Shape { S32 kind; Bounds box; };
struct MeshList { S32 f0, f4; GP(Mesh) head; };
struct Collector {
    GP(Arena) arena;
    char pad[0x14];
    GP(Shape) shape;     // 0x18
    GP(MeshList) meshes; // 0x1c
    U32 flags;           // 0x20
    S32 any;             // 0x24
    Hits hits;           // 0x28
    WorldIter it;        // 0x40
};
// Collects the triangles of all active meshes that touch the shape's box.
extern "C" void fn_802198D0(Collector* o)
{
    o->flags |= 1;
    o->it.it.q.box.Set(o->shape->box.min, o->shape->box.max);
    if (o->hits.Begin(o->arena)) {
        if (o->it.First(o->meshes->head)) {
            while (Tri* t = o->it.Next()) {
                Vec3f n = t->N();
                if (Touches(o->shape->box, t->P0(), t->P1(), t->P2(), n)) o->hits.Add(t);
            }
        }
    }
    o->hits.End();
    o->any = o->hits.Count() > 0;
}
