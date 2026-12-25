#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
// Segment query against the collision manager lbl_80405750. Usage:
//   SegQuery q; q.f14 = lbl_80405BF4; q.ray.Set(start, dir); q.ray.flags.Set(lbl_80406FCC, lbl_80406FD8);
//   lbl_80405750->pool.Rewind(); Result* r = lbl_80405750->Find(&q);
struct Pool;
struct Result;
struct Query;
struct CollMgr;
struct Id16 { S32 a, b, c, d; Id16& operator=(const Id16& o) { a = o.a; b = o.b; c = o.c; d = o.d; return *this; } };
struct Flags {
    U32 v;
    Flags() {}
    Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
};
extern "C" {
extern GP(CollMgr) lbl_80405750;
extern Id16 lbl_803C5C9C;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BF4, lbl_80405BD8;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char lbl_80381640[], lbl_8037FC10[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
void fn_8021D378(CollMgr*, Result*, Pool*, Query*);   // runs the query: fills the result's hit list
void fn_8002E9AC(Query*, int);                        // query destructor
}
// A block taken from the pool; its users have their vtable pointer at +0x10.
struct Chunk { GP(Pool) pool; S32 prev, self, end; };
struct Mark {
    GP(Chunk) node;
    GP(Mark) prev;
    GP(Mark) next;
    S32 top, last;
    Mark() { node = 0; prev = 0; next = 0; top = 0; last = -1; }
};
// Stack-like pool for query results.
struct Pool {
    GP(char) base;
    S32 f4;
    S32 size;
    S32 top;
    S32 last;
    S32 limit;
    char pad[0x30 - 0x18];
    GP(Mark) marks;
    void* Alloc(unsigned n)
    {
        if ((unsigned)(top + n) >= (unsigned)limit) return 0;
        Chunk* p = (Chunk*)(base + top);
        p->prev = last;
        last = top;
        top = last + n;
        p->self = top;
        p->end = top;
        return p;
    }
    void Free(Chunk* n)
    {
        if (n->end == top) {
            last = n->prev;
            if (last == -1) {
                top = 0;
            } else {
                Chunk* p = (Chunk*)(base + last);
                top = p->end;
                p->self = top;
            }
        } else {
            ((Chunk*)(base + n->self))->prev = n->prev;
            if (n->prev != -1) ((Chunk*)(base + n->prev))->self = n->self;
        }
    }
    void Rewind()
    {
        top = marks->top;
        last = marks->last;
        limit = size;
    }
};
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(void) hits;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
    void* operator new(size_t n, Pool* p) throw() { return p->Alloc(n); }
#else
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Pool* p) throw() { return p->Alloc(n); }
#endif
    Result(Pool* p) { vt = lbl_80344E50; pool = p; hits = 0; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result(p); }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free((Chunk*)n);
    } else
        Dtor(n, 3);
}
struct CollMgr {
    S32 f0;
    Pool pool;
    Result* Find(Query* q)
    {
        Pool* p = &pool;
        Result* n = NewResult(p);
        if (!n) return 0;
        fn_8021D378(this, n, p, q);
        if (!n->hits) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
struct Bits {
    U32 v;
    Bits() {}
    void Set(U32 x, U32 mask) { v = (v & ~mask) | (x & mask); }
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Ray {
    S32 type;
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    GP(char) prim;
    S32 f30;
    Ray() {
        type = 1;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        t0 = 0.0f;
        t1 = 1.0f;
        f30 = 0;
        flags.v = Bits::Mix(Bits::Mix(Bits::Mix(0, lbl_80406FBC, lbl_80406FD4), lbl_80406FAC, lbl_80406FD0), lbl_80406FC0, lbl_80406FD8);
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void Set(const Vec3f& s, const Vec3f& d) { start = s; dir = d; }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
};
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24, f28;
    GP(void) f2c;
    GP(char) vt;
    StageEntity(const Id16& i) {
        vt = lbl_80381640;
        id = i;
        f10 = lbl_80405BBC;
        f14 = lbl_80405BEC;
        f18 = lbl_80405BBC;
        f1c = lbl_80405BBC;
        f20 = lbl_80405BBC;
        f24 = 1;
        f28 = 0;
        f2c = 0;
    }
};
struct Filter {
    GP(char) vt;
    GP(Ray) ray;
    Filter() { vt = lbl_80344E68; ray = 0; }
    void SetRay(Ray* r) { ray = r; }
};
struct Targets { char p0[0x18]; S32 count; S32 f1c; GP(S32) ids; };
struct QueryVt : StageEntity {
    QueryVt(const Id16& i) : StageEntity(i) { vt = lbl_8037FC10; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(Targets) targets;
    S32 owns;
    Mark mark;
    Query(const Id16& i) : QueryVt(i) {
        f10 |= lbl_80405BC8;
        targets = 0;
        owns = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
    }
    void SetTargets() {
        if (targets == 0) {
            f24 = 0;
            f28 = 0;
            return;
        }
        int n = targets->count;
        if (n > 1) {
            f24 = 1;
        } else {
            f24 = 0;
            if (n == 1) f28 = targets->ids[0];
            else f28 = 0;
        }
    }
};
struct SegQueryVt : Query {
    SegQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B70; }
};
struct SegQuery : SegQueryVt {
    Ray ray;
    Ray& GetRay() { return ray; }
    SegQuery* Self() { return this; }
    SegQuery(const Id16& i = lbl_803C5C9C) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
};
struct Hit { Vec3f pos, normal; GP(char) surface; S32 f1c; };
struct Seg { Vec3f a, b; Seg(const Vec3f& p, const Vec3f& q) : a(p), b(q) {} };
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float Y(const Vec3f& v) { return v.y; }
struct Water { char p0[0x64]; F32 bottom; char p68[0x70 - 0x68]; F32 top; };
struct Floater {
    char p0[0x34];
    Vec3f pos;
    char p40[0x80 - 0x40];
    GP(Water) water;
    char p84[0x534 - 0x84];
    F32 f534;
    char p538[0x58c - 0x538];
    F32 depth;
    F32 f590;
};
struct WorldA;
struct WorldB;
extern "C" {
extern GP(WorldA) lbl_80405948;
extern GP(WorldB) lbl_804060DC;
int fn_802DD678(WorldA*, const Seg*, Hit*, int);
int fn_802FC184(WorldB*, const Seg*, Hit*, int);
}

// Buoyancy of a floating object: casts a vertical segment from 1000 above it to the bottom of its water volume; the hit
// height gives the depth fraction (+0x58c). A second ray up from the object clears it when something is in between.
extern "C" float fn_801F85D8(Floater* o)
{
    Hit hit;
    Vec3f a = o->pos;
    Vec3f b = a;
    b.y = o->water->bottom;
    a.y += 1000.0f;
    Seg seg(b, a);
    if (fn_802DD678(lbl_80405948, &seg, &hit, 0) || fn_802FC184(lbl_804060DC, &seg, &hit, 0) != -1) {
        if (!(Y(hit.pos) >= o->water->top))
            o->depth = 1.0f - (o->water->top - Y(hit.pos)) / (o->water->top - o->water->bottom);
        else
            o->depth = 1.0f;
    } else
        o->depth = 0.0f;
    if (o->depth == 1.0f) {
        Vec3f up; ZeroVec(up);
        SetY(up, 1.0f);
        SegQuery q;
        q.GetRay().SetKind(lbl_80406FC4);
        q.f14 = lbl_80405BF4;
        q.GetRay().Start() = o->pos;
        q.GetRay().Start().y += 0.1f;
        q.GetRay().Dir() = up;
        q.GetRay().t1 = Y(hit.pos) - q.GetRay().Start().y - 0.25f;
        lbl_80405750->pool.Rewind();
        if (lbl_80405750->Find(&q)) o->depth = 0.0f;
        fn_8002E9AC(q.Self(), 2);
    }
    float r = 0.0f;
    if (!(o->depth <= 0.0f)) r = -o->f534 * o->depth / o->f590;
    return r;
}
