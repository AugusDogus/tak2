#include "port/types.h"
#include "math/vec.h"
// Segment query against the collision manager gCollision. Usage:
//   SegQuery q; q.f14 = kLayerC0000000; q.ray.Set(start, dir); q.ray.flags.Set(lbl_80406FCC, lbl_80406FD8);
//   gCollision->pool.Rewind(); Result* r = gCollision->Find(&q);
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
extern GP(CollMgr) gCollision;
extern Id16 kClass_64000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, kLayerC0000000;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
void CCollisionMgr_Cast(CollMgr*, Result*, Pool*, Query*);   // runs the query: fills the result's hit list
void CastQuery_dtor_a(Query*, int);                        // query destructor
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
    int IsTop(Chunk* n) const { return n->end == top; }
    int IsClear() const { return last == -1; }
    void Free(Chunk* n)
    {
        if (IsTop(n)) {
            last = n->prev;
            if (IsClear()) {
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
    int IsEmpty() const { return hits == 0; }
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
        CCollisionMgr_Cast(this, n, p, q);
        if (n->IsEmpty()) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
struct Bits {
    U32 v;
    void Set(U32 x, U32 mask)
    {
        v &= ~mask;                      // two statements here and in SetKind: the loop pass counts instructions
        v |= x & mask;
    }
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
        Bits f; f.v = 0;
        f.Set(lbl_80406FBC, lbl_80406FD4);
        f.Set(lbl_80406FAC, lbl_80406FD0);
        f.Set(lbl_80406FC0, lbl_80406FD8);
        flags = f;
        f30 = 0;
        t0 = 0.0f;
        t1 = 1.0f;
    }
    void Set(const Vec3f& s, const Vec3f& d) { start = s; dir = d; }
    void SetKind(U32 k) { flags.v &= ~lbl_80406FD8; flags.v |= k & lbl_80406FD8; }
};
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24, f28;
    GP(void) f2c;
    GP(char) vt;
    void SetPrim(int p, int all) { f24 = all; f28 = p; }
    StageEntity(const Id16& i) {
        vt = CStageEntity__vtable;
        id = i;
        f10 = kLayerNone;
        f14 = kLayerAll;
        f18 = kLayerNone;
        f1c = kLayerNone;
        f20 = kLayerNone;
        SetPrim(0, 1);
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
    QueryVt(const Id16& i) : StageEntity(i) { vt = CQuery__vtable; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(Targets) targets;
    S32 owns;
    Mark mark;
    Query(const Id16& i) : QueryVt(i) {
        f10 |= kLayer20000000;
        targets = 0;
        owns = 0;
        f24 = 1;
        f28 = 0;
        f34 = 0;
    }
    int NoTargets() const { return targets == 0; }
    void SetTargets() {
        if (NoTargets()) {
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
    SegQuery(const Id16& i = kClass_64000000) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
};
struct Color {
    U8 r, g, b, a;
    Color() {}
    Color(int ar, int ag, int ab, int aa) { r = ar; g = ag; b = ab; a = aa; }
};
struct IColor { S32 r, g, b, a; };
struct CellReq {                         // cell update for WaterMesh__TryGetCell; mask selects the fields
    U32 mask;
    S32 a;
    Vec3f pos;
    F32 r;
    Color color;
    S32 dark;
};
struct Grid {
    char pad[0x94];
    S32 w, h;
    char pad9c[0xac - 0x9c];
    char list[4];                        // +0xac
};
extern "C" {
void fn_802C0C7C(char*);
void fn_802C0E3C(char*);
Vec3f fn_802E3480(Grid*, int, int);      // world position of a cell
int WaterMesh__TryGetCell(Grid*, int, int, CellReq*);
}
struct Config {
    char p0[0x90];
    IColor lit;                          // +0x90
    Vec3f sun;                           // +0xa0
    IColor shadow;                       // +0xac
    F32 sunScaleY, sunLen;               // +0xbc
};
static inline void Normalize(Vec3f& v)
{
    float l = v.Length();
    v *= 1.0f / l;
}
static inline float Clamp(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (!(v <= hi)) return hi;
    return v;
}
static inline float Mix(float a, float b, float t) { return (b - a) * t + a; }
static inline Color Lerp(const IColor& a, const IColor& b, float t)
{
    t = Clamp(t, 0.0f, 1.0f);
    float cr = Mix(a.r, b.r, t), cg = Mix(a.g, b.g, t), cb = Mix(a.b, b.b, t), ca = Mix(a.a, b.a, t);
    Color c((int)cr, (int)cg, (int)cb, (int)ca);
    return c;
}
// Bakes light into the grid: a cell with something right above it gets the shadow colour, then a segment towards the
// sun gives a colour between shadow and lit by the distance of the hit, and marks the cell dark when the hit is near.
extern "C" int fn_802DF724(void* self, Grid* o, Config* c)
{
    CellReq req;
    Vec3f up(0.0f, 1.0f, 0.0f);
    up *= 10.0f;
    Vec3f sun = c->sun;
    sun.y *= c->sunScaleY;
    Normalize(sun);
    sun *= c->sunLen;
    fn_802C0C7C(o->list);
    for (int y = 0; y < o->h; y++) {
        for (int x = 0; x < o->w; x++) {
            gCollision->pool.Rewind();
            SegQuery q;
            q.f14 = kLayerC0000000;
            Ray& r = q.ray;
            r.SetKind(lbl_80406FCC);
            Vec3f p = fn_802E3480(o, x, y);
            r.Set(p, up);
            if (gCollision->Find(&q)) {
                req.mask = 8;
                req.color = Lerp(c->shadow, c->lit, 0.0f);
                WaterMesh__TryGetCell(o, x, y, &req);
            }
            r.SetKind(lbl_80406FC4);
            q.ray.dir = sun;
            if (gCollision->Find(&q)) {
                float t = r.t / c->sunLen;
                Color col = Lerp(c->shadow, c->lit, t);
                req.mask = 8;
                req.color = col;
                if (t < 0.5f) {
                    req.dark = 1;
                    req.mask = 0x18;
                }
                WaterMesh__TryGetCell(o, x, y, &req);
            }
            CastQuery_dtor_a(&q, 2);
        }
    }
    fn_802C0E3C(o->list);
}
