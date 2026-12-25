#include "port/types.h"
#include "math/vec.h"
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct Pool;
struct Result;
struct Query;
struct CollMgr;
struct Id16 {
    S32 a, b, c, d;
    Id16& operator=(const Id16& o) { a = o.a; b = o.b; int y = o.d; c = o.c; d = y; return *this; }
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
extern const U32 lbl_80406FAC, lbl_80406FB4, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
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
        CCollisionMgr_Cast(this, n, p, q);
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
        f30 = 0;
        t0 = 0.0f;
        t1 = 1.0f;
        flags.v = Bits::Mix(Bits::Mix(Bits::Mix(0, lbl_80406FBC, lbl_80406FD4), lbl_80406FAC, lbl_80406FD0), lbl_80406FC0, lbl_80406FD8);
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void Set(const Vec3f& s, const Vec3f& d) { Start() = s; Dir() = d; }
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
    void SetMode(U32 k) { flags.v = (flags.v & ~lbl_80406FD4) | (k & lbl_80406FD4); }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
};
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24, f28;
    GP(void) f2c;
    GP(char) vt;
    StageEntity(const Id16& i) {
        vt = CStageEntity__vtable;
        id = i;
        f10 = kLayerNone;
        f14 = kLayerAll;
        f18 = kLayerNone;
        f1c = kLayerNone;
        f20 = kLayerNone;
        f28 = 0;
        f24 = 1;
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
    SegQuery(const Id16& i = kClass_64000000) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
    int GetNormal(Vec3f& n) const { return ray.GetNormal(n); }
    float T() const { return ray.t; }
    float Len() const { return ray.dir.Length(); }
    ~SegQuery() { CastQuery_dtor_a(this, 0); }
};
struct Actor {
    char p0[0x34];
    Vec3f pos;                      // 0x34
    Mtx33 rot;                      // 0x40
    Vec3f vel;                      // 0x64
    char p70[0x13c - 0x70];
    Vec3f lo, hi;                   // 0x13c, body box
    F32 radius;                     // 0x154
    char p158[0x288 - 0x158];
    Vec3f local;                    // 0x288
    char p294[0x4c0 - 0x294];
    Vec3f oldPos;                   // 0x4c0
    Vec3f move;                     // 0x4cc
};
#ifdef TAK2_HOST
struct Feelers { SegQuery q[3]; };
#define FEELERS(q) PORT_TEMP0(Feelers, feelers); SegQuery (&q)[3] = feelers.q
#define END_FEELERS() feelers.~Feelers()
#else
#define FEELERS(q) SegQuery q[3]
#define END_FEELERS()
#endif
static inline float Abs(float f) { return __builtin_fabsf(f); }
static inline int Still(const Vec3f& v, float e = 0.001f) { return Abs(v.x) < e && Abs(v.z) < e; }
// Acceleration that keeps the character out of walls: three feelers (middle, left, right) along the step; the deepest hit
// pushes back along its normal.
extern "C" Vec3f fn_801E5030(Actor* o, float dt)
{
    Vec3f d = o->move * dt;
    float feel = o->radius;
    Vec3f out(0.0f, 0.0f, 0.0f);
    if (!Still(d) && !(feel <= 0.0f)) {
        float h = Y(o->local) + o->lo.y;
        float k = feel * (1.0f / sqrtf(d.x * d.x + Z(d) * Z(d)));
        float sx = k * d.x;
        float sz = k * Z(d);
        FEELERS(q);                     // handed to guest code by address
        q[0].f14 = kLayerC0000000;
        Ray& r0 = q[0].ray;
        Vec3f& s0 = r0.Start();
        const Vec3f& p = o->oldPos;
        r0.SetKind(lbl_80406FC4);
        s0.Set(p.x, p.y + h, p.z);
        r0.Dir().Set(sx + d.x, 0.0f, sz + Z(d));
        r0.SetMode(lbl_80406FB4);
        q[1].f14 = kLayerC0000000;
        Ray& r1 = q[1].ray;
        r1.SetKind(lbl_80406FC4);
        r1.Start().Set(p.x + sz, s0.y, p.z - sx);
        r1.Dir() = d;
        r1.SetMode(lbl_80406FB4);
        q[2].f14 = kLayerC0000000;
        Ray& r2 = q[2].ray;
        r2.SetKind(lbl_80406FC4);
        r2.Start().Set(p.x - sz, s0.y, p.z + sx);
        r2.Dir() = d;
        r2.SetMode(lbl_80406FB4);
        gCollision->pool.Rewind();
        float best = 0.0f;
        int hit = -1;
        for (int i = 0; i < 3; i++) {
            if (gCollision->Find(&q[i])) {
                float t = q[i].T();
                float depth = (1.0f - t) * q[i].Len();
                if (!(depth <= best)) {
                    best = depth;
                    hit = i;
                }
            }
        }
        if (hit >= 0) {
            Vec3f n;
            q[hit].GetNormal(n);
            float dot = (d * n).Ref().Sum();
            if (!(dot >= 0.0f)) {
                Vec3f push = n * -dot;
                out.x += push.x / (dt * dt);
                out.z += push.z / (dt * dt);
            }
        }
        END_FEELERS();
    }
    return out;
}
