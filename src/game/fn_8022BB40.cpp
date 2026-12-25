#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
#else
typedef unsigned SizeT;
#endif
struct Arena;
struct Box;
struct Cell;
extern "C" {
extern char lbl_8037FEA8[], lbl_8037FEC0[], lbl_8037FED8[], lbl_8037FBE0[];
extern GP(Vec3f) lbl_803A81F4[];
int fn_8023165C(Box* box, Cell* cell, int filter);
}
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
    S32 id;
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
    void Unlock(int k)
    {
        if (k == id) {
            id = (k & 0x7fffffff) + 1;
            if (id < 0) id = 0;
        }
    }
};
struct Rec;
struct Edge;
struct Ref;
static inline char* VtOf(Rec*) { return lbl_8037FEA8; }
static inline char* VtOf(Edge*) { return lbl_8037FEC0; }
static inline char* VtOf(Ref*) { return lbl_8037FED8; }
static inline char* VtOf(Vec3f*) { return lbl_8037FBE0; }
// Growable array in an arena (grows at the arena's end) or on the heap.
template <class E> struct ArenaArray : Block {
    GP(char) vt;
    S32 grow, count, cap;
    GP(E) data;
    ArenaArray(Arena* a)
    {
        vt = VtOf((E*)0);
        arena = a;
        cap = 0;
        count = 0;
        data = (E*)a->Top();
    }
    ArenaArray(int g)
    {
        vt = VtOf((E*)0);
        arena = 0;
        cap = 0;
        count = 0;
        grow = g;
        data = 0;
    }
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Arena* a) throw() { return a->Alloc(n); }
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
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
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
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float LenSq(const Vec3f& a) { return (a * a).Ref().Sum(); }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
// v times the transposed matrix
static inline Vec3f MulT(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct T24 { unsigned char b0, b1, q; int Get() const { return b0 | (b1 << 8) | (q << 16); } };
struct Tri {
    S32 stamp;
    S32 p4;
    Vec3f n;
    S32 i14, i18;
    T24 i1c;
    unsigned char set;
    Vec3f N() const { return n; }
    Vec3f& P0() { return lbl_803A81F4[set][i14]; }
    Vec3f& P1() { return lbl_803A81F4[set][i18]; }
    Vec3f& P2() { return lbl_803A81F4[set][i1c.Get()]; }
};
struct Box {
    Vec3f lo, hi;
    void Set(const Vec3f& c, const Vec3f& e) { lo = c - e; hi = c + e; }
};
// Oriented box
struct Obb {
    char p0[0x10];
    Vec3f half;
    F32 radius;
    GP(Mtx33) rot;
    GP(Vec3f) pos;
    const Vec3f& Half() const { return half; }
    void Extent(Vec3f& e) const
    {
        const Vec3f& h = half;
        e.x = h.x * __builtin_fabsf(rot->m[0]) + h.y * __builtin_fabsf(rot->m[3]) + h.z * __builtin_fabsf(rot->m[6]);
        e.y = h.x * __builtin_fabsf(rot->m[1]) + h.y * __builtin_fabsf(rot->m[4]) + h.z * __builtin_fabsf(rot->m[7]);
        e.z = h.x * __builtin_fabsf(rot->m[2]) + h.y * __builtin_fabsf(rot->m[5]) + h.z * __builtin_fabsf(rot->m[8]);
    }
};
// Triangle lists of the cells hit by the query box
struct TriList { GP(GP(Tri)) tris; S32 n; };
struct Queue {
    GP(Arena) arena;
    S32 count;
    GP(TriList) lists;
    S32 id;
    S32 cur, pos;
    // the lists are consumed from the end
    TriList& Back(int i) { return lists[count - i - 1]; }
    void Detach()
    {
        if (arena && id) arena->Unlock(id);
        id = 0;
    }
    bool Is(int k) const { return cur == k; }
    // Next triangle that does not have the stamp yet
    Tri* Next(int stamp)
    {
        while (!Is(count)) {
            if (pos == Back(cur).n) {
                cur++;
                if (cur == count) {
                    Detach();
                    return 0;
                }
                pos = 0;
            }
            Tri* t = Back(cur).tris[pos++];
            if (t->stamp != stamp) {
                t->stamp = stamp;
                return t;
            }
        }
        Detach();
        return 0;
    }
};
struct Cell { U32 mask; char p4[0x18]; S32 stamp; char p20[0x10]; };
struct Grid { U32 mask; };
struct Node {
    GP(Grid) grid;
    Cell cells[32];
    S32 count;
    S32 p608;
    GP(Node) next;
    int Active(Cell* c)
    {
        int r = 1;
        if (!(c->mask & grid->mask)) r = 0;
        return r;
    }
};
struct CellIter {
    GP(Node) node;
    S32 filter;
    S32 idx;
    Box box;
    Queue q;
    bool First()
    {
        for (idx = 0; idx < node->count; idx++) {
            Cell* c = &node->cells[idx];
            if (node->Active(c) && fn_8023165C(&box, c, filter)) return true;
        }
        return false;
    }
    Tri* Cur() { return q.Next((&node->cells[idx])->stamp); }
    Tri* Next()
    {
        Tri* t = Cur();
        if (t) return t;
        for (idx++; idx < node->count; idx++) {
            Cell* c = &node->cells[idx];
            if (node->Active(c) && fn_8023165C(&box, c, filter)) {
                Tri* r = q.Next(c->stamp);
                if (r) {
                    t = r;
                    return t;
                }
            }
        }
        return 0;
    }
};
struct Mesh { char p0[8]; GP(Node) nodes; };
struct NodeIter {
    GP(Node) node;
    CellIter it;
    int Valid() const { int r = 1; if (!node) r = 0; return r; }
    int Start(Mesh* m)
    {
        for (node = m->nodes; node; node = node->next) {
            it.node = node;
            if (it.First()) break;
        }
        return Valid();
    }
    Tri* Next()
    {
        Tri* t = it.Next();
        while (!t && (node = node->next)) {
            it.node = node;
            if (it.First()) t = it.Next();
        }
        return t;
    }
};
// Triangle that overlaps the box, in box space
struct Rec {
    GP(Tri) tri;
    Vec3f n, p[3];
    S32 p34[6];
    void Set(Tri* t, const Vec3f& an, const Vec3f& a, const Vec3f& b, const Vec3f& c)
    {
        tri = t;
        n = an;
        p[0] = a;
        p[1] = b;
        p[2] = c;
    }
};
struct Edge { Vec3f a, b; };
struct Ref { S32 a, b; };
struct Contacts {
    S32 p0;
    GP(Arena) arena;
    S32 building;
    GP(ArenaArray<Rec>) recs;
    GP(ArenaArray<Edge>) edges;
    GP(ArenaArray<Ref>) refs;
    void Clear()
    {
        Release(refs);
        Release(edges);
        Release(recs);
    }
    bool Begin(Arena* a)
    {
        Clear();
        arena = a;
        edges = 0;
        refs = 0;
        recs = NewArray(a, (Rec*)0);
        if (!recs) return false;
        building = 1;
        return true;
    }
    Rec* Add() { return recs->Alloc(1); }
    void End()
    {
        if (building) {
            int n = recs->count;
            if (n <= 0) {
                Release(recs);
                recs = 0;
            } else {
                n *= 3;
                edges = NewArray(arena, (Edge*)0);
                if (edges && !edges->Reserve(n)) {
                    Release(edges);
                    edges = 0;
                }
                refs = NewArray(arena, (Ref*)0);
                if (refs && !refs->Reserve(n)) {
                    Release(refs);
                    refs = 0;
                }
            }
            building = 0;
        }
    }
    int Count() const
    {
        if (!recs) return 0;
        return recs->Count();
    }
};
// Triangle va, vb, vc with normal n against the box: bounding sphere, edges, faces, plane, then the nine edge/axis pairs.
// nb and p0..p2 get the normal and the vertices in box space.
static inline bool Test(const Obb* b, const Vec3f& n, const Vec3f& va, const Vec3f& vb, const Vec3f& vc,
                        Vec3f& nb, Vec3f& p0, Vec3f& p1, Vec3f& p2)
{
    p0 = va - *b->pos;
    float ad = __builtin_fabsf(Dot(n, p0));
    if (ad > b->radius) return false;
    float d;
    float r2 = b->radius * b->radius - ad * ad;
    p1 = vb - *b->pos;
    Vec3f e = p1 - p0;
    d = Dot(p0, Cross(n, e));
    if (d > 0.0f && d * d > LenSq(e.Ref()) * r2) return false;
    p2 = vc - *b->pos;
    e = p2 - p1;
    d = Dot(p1, Cross(n, e));
    if (d > 0.0f && d * d > LenSq(e.Ref()) * r2) return false;
    e = p0 - p2;
    d = Dot(p2, Cross(n, e));
    if (d > 0.0f && d * d > LenSq(e.Ref()) * r2) return false;
    p0 = MulT(p0, *b->rot);
    p1 = MulT(p1, *b->rot);
    p2 = MulT(p2, *b->rot);
    if ((p0.x > b->Half().x && p1.x > b->Half().x && p2.x > b->Half().x)
        || (p0.x < -b->Half().x && p1.x < -b->Half().x && p2.x < -b->Half().x)) return false;
    if ((p0.y > b->Half().y && p1.y > b->Half().y && p2.y > b->Half().y)
        || (p0.y < -b->Half().y && p1.y < -b->Half().y && p2.y < -b->Half().y)) return false;
    if ((p0.z > b->Half().z && p1.z > b->Half().z && p2.z > b->Half().z)
        || (p0.z < -b->Half().z && p1.z < -b->Half().z && p2.z < -b->Half().z)) return false;
    nb = MulT(n, *b->rot);
    Vec3f an = Abs(nb);
    if (ad > Dot(an, b->Half())) return false;
    float r, q;
    Vec3f c[3];
    c[0] = Cross(p1, p0);
    c[1] = Cross(p2, p1);
    c[2] = Cross(p0, p2);
    Vec3f s12 = c[1] + c[2];
    Vec3f s01 = c[0] + c[1];
    Vec3f s02 = c[0] + c[2];
    e = Abs(p1 - p0);
    q = s12.x;
    r = b->Half().y * e.z + b->Half().z * e.y + 1e-4f;
    if ((c[0].x > r && q < -r) || (c[0].x < -r && q > r)) return false;
    q = s12.y;
    r = b->Half().x * e.z + b->Half().z * e.x + 1e-4f;
    if ((c[0].y > r && q < -r) || (c[0].y < -r && q > r)) return false;
    q = s12.z;
    r = b->Half().x * e.y + b->Half().y * e.x + 1e-4f;
    if ((c[0].z > r && q < -r) || (c[0].z < -r && q > r)) return false;
    e = Abs(p2 - p1);
    q = s02.x;
    r = b->Half().y * e.z + b->Half().z * e.y + 1e-4f;
    if ((c[1].x > r && q < -r) || (c[1].x < -r && q > r)) return false;
    q = s02.y;
    r = b->Half().x * e.z + b->Half().z * e.x + 1e-4f;
    if ((c[1].y > r && q < -r) || (c[1].y < -r && q > r)) return false;
    q = s02.z;
    r = b->Half().x * e.y + b->Half().y * e.x + 1e-4f;
    if ((c[1].z > r && q < -r) || (c[1].z < -r && q > r)) return false;
    e = Abs(p0 - p2);
    q = s01.x;
    r = b->Half().y * e.z + b->Half().z * e.y + 1e-4f;
    if ((c[2].x > r && q < -r) || (c[2].x < -r && q > r)) return false;
    q = s01.y;
    r = b->Half().x * e.z + b->Half().z * e.x + 1e-4f;
    if ((c[2].y > r && q < -r) || (c[2].y < -r && q > r)) return false;
    q = s01.z;
    r = b->Half().x * e.y + b->Half().y * e.x + 1e-4f;
    if ((c[2].z > r && q < -r) || (c[2].z < -r && q > r)) return false;
    return true;
}
struct Pair {
    GP(Arena) arena;
    S32 prev, top, end;
    GP(void) vt;
    S32 p14;
    GP(Obb) a;
    GP(Mesh) b;
    U32 flags;
    S32 hit;
    Contacts con;
    NodeIter iter;
    char p80[0xa8 - 0x80];
    GP(ArenaArray<Vec3f>) pts;
    GP(ArenaArray<Vec3f>) nrm;
    void Clear()
    {
        Release(nrm);
        Release(pts);
        pts = 0;
        nrm = 0;
    }
    void SetBox()
    {
        Obb* o = a;
        Vec3f e;
        o->Extent(e);
        iter.it.box.Set(*o->pos, e.Ref());
    }
};
// Pair update: oriented box a against the triangles of mesh b inside a's bounds. Every triangle that overlaps is appended as a
// record {triangle, box-space normal, box-space vertices}; afterwards the contact arrays are reserved from the record count.
extern "C" int fn_8022BB40(Pair* o)
{
    o->flags |= 1;
    o->Clear();
    o->SetBox();
    if (o->con.Begin(o->arena)) {
        if (o->iter.Start(o->b)) {
            for (;;) {
                Tri* t = o->iter.Next();
                if (!t) break;
                Vec3f nv, p0, p1, p2;
                Vec3f& n = nv;
                if (Test(o->a, t->N(), t->P0(), t->P1(), t->P2(), n, p0, p1, p2)) {
                    Rec* r = o->con.Add();
                    if (r) r->Set(t, n, p0, p1, p2);
                }
            }
        }
    }
    o->con.End();
    int n = o->con.Count();
    if (n > 0) {
        o->hit = 1;
        n *= 3;
        o->pts = NewArray(o->arena, (Vec3f*)0);
        if (o->pts) o->pts->Reserve(n * 2);
        o->nrm = NewArray(o->arena, (Vec3f*)0);
        if (o->nrm) o->nrm->Reserve(n);
    } else
        o->hit = 0;
}
