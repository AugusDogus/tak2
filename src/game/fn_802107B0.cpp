#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x88=0x92000000 PPC_POKE=0x92000014=0
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x88=0x92000000 PPC_POKE=0x92000014=1
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x88=0x92000000 PPC_POKE=0x92000014=4
// ppcdiff-run: PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x88=0x92000000 PPC_POKE=0x92000014=7
#include "math/vec.h"
// Segment query against the collision manager lbl_80405750 (classes as in fn_80212554).
struct Pool;
struct Result;
struct Query;
struct CollMgr;
struct Id16 {
    S32 a, b, c, d;
    Id16& operator=(const Id16& o) { a = o.a; b = o.b; c = o.c; d = o.d; return *this; }
};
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
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BF4;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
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
    Result(Pool* p) { pool = p; vt = lbl_80344E50; hits = 0; }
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
// What a segment hit: kind 0 is a triangle of a mesh, 1 a shape, 4 a plane.
struct Mat { char p0[8]; Vec3f nrm; Vec3f Nrm() const { return nrm; } };
struct Contact { GP(Mat) mat; Vec3f pos; };
struct Prim {
    char p0[0x14];
    S32 kind;
    char p18[0x34 - 0x18];
    Contact tri;                        // 0x34
    char p44[0x64 - 0x44];
    Vec3f planePos, planeNrm;           // 0x64, 0x70
    Vec3f shapePos, shapeNrm;           // 0x7c, 0x88
    const Contact* Tri() const { const Contact* c = &tri; if (!tri.mat) c = 0; return c; }
};
struct Ray {
    S32 type;
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    GP(Prim) prim;
    S32 f30;
    Ray() {
        type = 1;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        t0 = 0.0f;
        t1 = 1.0f;
        U32 f = 0;
        f = Bits::Mix(f, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        f = Bits::Mix(f, lbl_80406FC0, lbl_80406FD8);
        flags.v = f;
        f30 = 0;
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void Set(const Vec3f& s, const Vec3f& d) { Start() = s; Dir() = d; }
    void SetSegment(const Vec3f& a, const Vec3f& b) { start = a; dir = b - a; }
    int IsSolid() const
    {
        U32 k = flags.v & lbl_80406FD8;
        return k == lbl_80406FC4 || k == lbl_80406FC8;
    }
    int GetPos(Vec3f& out) const
    {
        if (!IsSolid()) return 0;
        const Prim* p = prim;
        switch (p->kind) {
        case 0: out = p->Tri()->pos; break;
        case 1: out = p->shapePos; break;
        case 4: out = p->planePos; break;
        default: return 0;
        }
        return 1;
    }
    int GetNormal(Vec3f& out) const
    {
        if (!IsSolid()) return 0;
        const Prim* p = prim;
        switch (p->kind) {
        case 0: out = p->Tri()->mat->Nrm(); break;
        case 1: out = p->shapeNrm; break;
        case 4: out = p->planeNrm; break;
        default: return 0;
        }
        return 1;
    }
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
    SegQuery(const Id16& i = lbl_803C5C9C) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
    SegQuery* Self() { return this; }
    ~SegQuery() { fn_8002E9AC(Self(), 2); }
};
extern "C" {
extern F32 lbl_803A9390[];                                // reach of the feelers
int fn_8020D3A0(Mtx33* m, const Vec3f* d, int a, int b, int c);   // frame from a direction
}
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
// Push away from the walls around the segment from `look` to `eye`: casts the eight feelers, turned into the frame of the
// segment, from a point behind the eye and returns half the sum of the hit points.
extern "C" Vec3f fn_802107B0(const Vec3f* feelers, const Vec3f* eye, const Vec3f* look)
{
    PORT_TEMP(Vec3f, d)(*eye - *look);
    NormFast(d);
    PORT_TEMP0(Mtx33, M);
    fn_8020D3A0(&M, &d, 2, 1, 1);
    Vec3f from = -d * lbl_803A9390[0] + *eye;
    Vec3f sum(0.0f, 0.0f, 0.0f);
    Vec3f p;                                              // GetPos leaves it alone for other kinds of hit; its stack slot
#ifdef TAK2_HOST                                          // still holds this product in the original
    p = -d * lbl_803A9390[0];
#endif
    lbl_80405750->pool.Rewind();
    PORT_TEMP0(SegQuery, q);
    Ray& r = q.ray;
    r.SetKind(lbl_80406FC4);
    q.f14 = lbl_80405BF4;
    q.ray.Start() = from;
    for (int i = 0; i < 8; i++) {
        q.ray.Dir() = feelers[i] * M;
        if (lbl_80405750->Find(&q)) {
            r.GetPos(p);
            sum += p;
        }
    }
    sum *= 0.5f;
#ifdef TAK2_HOST
    q.~SegQuery();
#endif
    return sum;
}
