#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" char lbl_8037FEA8[], lbl_8037FEC0[], lbl_8037FED8[];
extern "C" F32 lbl_80406F90;
extern "C" GP(Vec3f) lbl_803A81F4[];
struct Arena;
// A block taken from an arena; the vtable pointer follows at +0x10.
struct Block {
    GP(Arena) arena;
    S32 prev;
    S32 top, end;
};
struct BlockV {
    char pad[0x10];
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
struct Contact;
struct Seg;
struct Pair;
static inline char* Vt(Contact*) { return lbl_8037FEA8; }
static inline char* Vt(Seg*) { return lbl_8037FEC0; }
static inline char* Vt(Pair*) { return lbl_8037FED8; }
// Growable array in an arena (grows at the arena's end) or on the heap.
template <class E> struct ArenaArray : Block {
    GP(char) vt;
    S32 grow, count, cap;
    GP(E) data;
    ArenaArray(Arena* a)
    {
        vt = Vt((E*)0);
        arena = a;
        cap = 0;
        count = 0;
        data = (E*)a->Top();
    }
    ArenaArray(int g)
    {
        vt = Vt((E*)0);
        arena = 0;
        cap = 0;
        count = 0;
        grow = g;
        data = 0;
    }
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Arena* a) throw() { return a->Alloc(n); }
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
    int Count() const { return count; }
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
static inline void Release(Block* n)
{
    if (n) {
        if (n->arena) {
            ((BlockV*)n)->D(2);
            n->arena->Free(n);
        } else
            ((BlockV*)n)->D(3);
    }
}
struct T24 { unsigned char b0, b1, b2; int Get() const { return b0 | (b1 << 8) | (b2 << 16); } };
struct Tri {
    S32 mark;              // stamp of the query that visited it last
    S32 i4;
    Vec3f n;
    S32 i14, i18;
    T24 i1c;
    unsigned char set;
    Vec3f N() const { return n; }
    Vec3f& P0() { return lbl_803A81F4[set][i14]; }
    Vec3f& P1() { return lbl_803A81F4[set][i18]; }
    Vec3f& P2() { return lbl_803A81F4[set][i1c.Get()]; }
};
// The three buffers of a contact query: contacts, points, edges.
struct Contact { GP(Tri) tri; Vec3f p[3]; S32 rest[9]; };
struct Seg { Vec3f a, b; Seg() {} };
struct Pair { S32 a, b; };
struct Contacts {
    S32 f0;
    GP(Arena) arena;
    S32 open;
    GP(ArenaArray<Contact>) list;
    GP(ArenaArray<Seg>) segs;
    GP(ArenaArray<Pair>) pairs;
    template <class T> static T* Make(T*, Arena* a) { if (a) return new (a) T(a); return new T(5); }
    int Begin(Arena* a)
    {
        Release(pairs);
        Release(segs);
        Release(list);
        arena = a;
        segs = 0;
        pairs = 0;
        list = Make((ArenaArray<Contact>*)0, a);
        if (!list) return 0;
        open = 1;
        return 1;
    }
    void Finish()
    {
        if (open) {
            int n = list->count;
            if (n <= 0) {
                Release(list);
                list = 0;
            } else {
                n = n * 3;
                segs = Make((ArenaArray<Seg>*)0, arena);
                if (segs && !segs->Reserve(n)) {
                    Release(segs);
                    segs = 0;
                }
                pairs = Make((ArenaArray<Pair>*)0, arena);
                if (pairs && !pairs->Reserve(n)) {
                    Release(pairs);
                    pairs = 0;
                }
            }
            open = 0;
        }
    }
    Contact* Add() { return list->Alloc(1); }
    int Count() const { return list ? list->Count() : 0; }
};
struct Box3 { Vec3f lo, hi; };
struct Rec { U32 mask; char pad[0x18]; S32 id; char pad2[0x10]; };
// The same record seen from the start of the cell (4 bytes earlier).
struct Row { char pad[0x20]; S32 id; char pad2[0xc]; };
struct Cell {
    GP(U32) filter;
    Rec recs[32];
    S32 count;
    S32 i608;
    GP(Cell) next;
    int Id(int i) { return ((Row*)this)[i].id; }
    int Accepts(Rec* r) { int ok = 1; if (!(r->mask & *filter)) ok = 0; return ok; }
};
extern "C" int fn_8023165C(Box3* box, Rec* rec, int filter);
struct StampPool {
    char pad[0x18];
    S32 stamp;
    void Retire(int s)
    {
        if (s == stamp) {
            stamp = (s & 0x7fffffff) + 1;
            if (stamp < 0) stamp = 0;
        }
    }
};
struct Chunk { GP(GP(Tri)) tris; S32 count; };
// Walks the triangle lists that fn_8023165C found for the box.
struct TriIter {
    GP(StampPool) pool;
    S32 n;
    GP(Chunk) chunks;
    S32 stamp;
    S32 i, j;
    Chunk& At(int k) { return chunks[n - k - 1]; }
    int Count() const { return n; }
    void Done()
    {
        if (pool && stamp) pool->Retire(stamp);
        stamp = 0;
    }
    Tri* Next(int id)
    {
        while (i != Count()) {
            if (j == At(i).count) {
                i++;
                if (i == n) { Done(); return 0; }
                j = 0;
            }
            Tri* t = At(i).tris[j++];
            if (t->mark != id) {
                t->mark = id;
                return t;
            }
        }
        Done();
        return 0;
    }
};
// Records of one cell that touch the box.
struct RecIter {
    GP(Cell) cell;
    S32 filter;
    S32 i;
    Box3 box;
    TriIter tris;
    int First(Cell* c)
    {
        cell = c;
        for (i = 0; i < cell->count; i++) {
            Rec* r = &cell->recs[i];
            if (cell->Accepts(r) && fn_8023165C(&box, r, filter)) return 1;
        }
        return 0;
    }
    Tri* Get(int id) { return tris.Next(id); }
    Tri* Next()
    {
        Tri* t = Get(cell->Id(i));
        if (t) return t;
        for (i++; i < cell->count; i++) {
            Rec* r = &cell->recs[i];
            if (cell->Accepts(r) && fn_8023165C(&box, r, filter) && (t = Get(r->id))) return t;
        }
        return 0;
    }
};
struct Mesh { char pad[8]; GP(Cell) cells; };
struct MeshIter {
    GP(Cell) cell;
    RecIter recs;
    int First(Mesh* m)
    {
        for (cell = m->cells; cell; cell = cell->next)
            if (recs.First(cell)) break;
        return cell != 0;
    }
    Tri* Next()
    {
        Tri* t = recs.Next();
        while (!t) {
            cell = cell->next;
            if (!cell) break;
            if (recs.First(cell)) t = recs.Next();
        }
        return t;
    }
};
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    float x = a.y * b.z - b.y * a.z;
    float y = -(a.x * b.z - b.x * a.z);
    float z = a.x * b.y - b.x * a.y;
    Vec3f r;
    Self(r).Set(x, y, z);
    return r;
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f operator-(const Vec3f& v, float k) { return Vec3f(v.x - k, v.y - k, v.z - k); }
static inline Vec3f operator+(const Vec3f& v, float k) { return Vec3f(v.x + k, v.y + k, v.z + k); }
struct Sphere {
    S32 f0;
    Vec3f c;
    F32 r;
    void Bounds(Box3& b, float k) { float s = r * k; b.lo = c - s; b.hi = c + s; }
    // Does the sphere touch the triangle?
    int Touches(const Vec3f& n, const Vec3f& p0, const Vec3f& p1, const Vec3f& p2)
    {
        Vec3f av = p0 - c;
        const Vec3f& a = av.Ref();
        float d = __builtin_fabsf(Dot(n, a));
        if (d > r) return 0;
        Vec3f b = p1 - c;
        Vec3f e = b - a;
        float k = Dot(a, Cross(n, e));
        if (!(k <= 0.0f)) {
            float rr = r * r;
            if ((!(Dot(a, e) < 0.0f) && Dot(a, a) > rr) || (!(Dot(b, e) > 0.0f) && Dot(b, b) > rr) || k * k > Dot(e, e) * (rr - d * d)) return 0;
            return 1;
        }
        Vec3f g = p2 - c;
        e = g - b;
        k = Dot(b, Cross(n, e));
        if (!(k <= 0.0f)) {
            float rr = r * r;
            if ((!(Dot(b, e) < 0.0f) && Dot(b, b) > rr) || (!(Dot(g, e) > 0.0f) && Dot(g, g) > rr) || k * k > Dot(e, e) * (rr - d * d)) return 0;
            return 1;
        }
        e = a - g;
        k = Dot(g, Cross(n, e));
        if (!(k <= 0.0f)) {
            float rr = r * r;
            if ((!(Dot(g, e) < 0.0f) && Dot(g, g) > rr) || (!(Dot(a, e) > 0.0f) && Dot(a, a) > rr) || k * k > Dot(e, e) * (rr - d * d)) return 0;
        }
        return 1;
    }
};
// Sphere against mesh query.
struct SphereMesh : Block {
    GP(char) vt;
    S32 f14;
    GP(Sphere) sphere;
    GP(Mesh) mesh;
    U32 flags;
    S32 hit;
    Contacts contacts;
    MeshIter it;
};
// Collects the triangles of the mesh that the sphere touches: every triangle inside the sphere's query box is tested (plane
// distance, then edge by edge) and gets a contact record; the contact buffers are then sized from the record count.
extern "C" int fn_802334F4(SphereMesh* o)
{
    o->flags |= 1;
    o->sphere->Bounds(o->it.recs.box, lbl_80406F90);
    if (o->contacts.Begin(o->arena)) {
        if (o->it.First(o->mesh)) {
            Tri* t;
            while ((t = o->it.Next())) {
                if (o->sphere->Touches(t->N(), t->P0(), t->P1(), t->P2())) {
                    Contact* c = o->contacts.Add();
                    if (c) c->tri = t;
                }
            }
        }
    }
    o->contacts.Finish();
    o->hit = o->contacts.Count() > 0;
}
