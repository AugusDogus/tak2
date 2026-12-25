// ppcdiff-run: PPC_ARGS=a2=0
// ppcdiff-sweep: prange=0x9200005c:0:5 PPC_ARGS=a1=0x92000000,a2=0 PPC_AFTER=fn_8021D378:a2+0x14=0 PPC_POKE=a1+0x10=0x92100000,0x80405750=0x92200000,0x92200034=0x92200100,0x9220010c=0,0x92200110=0xffffffff,0x9220000c=0x100000,0x92200004=0x92300000
// ppcdiff-sweep: prange=0x9200005c:0:5 PPC_ARGS=a1=0x92000000,a2=0 PPC_AFTER=fn_8021D378:a2+0x14=1 PPC_POKE=a1+0x10=0x92100000,0x80405750=0x92200000,0x92200034=0x92200100,0x9220010c=0,0x92200110=0xffffffff,0x9220000c=0x100000,0x92200004=0x92300000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_POKE=a1+0x10=0x92100000
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
// Segment query against the collision manager lbl_80405750 (as in fn_80212554). The
// members of Id16 are assigned one by one and the destructor goes through Self(): both decide the registers.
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
struct Prim;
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
    void SetLine(const Vec3f& a, const Vec3f& b) { Start() = a; Dir() = b - a; }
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
// The host build keeps queries in guest memory (PORT_TEMP0), where the destructor has to be called by hand.
#ifdef TAK2_HOST
#define END_QUERY(q) q.~SegQuery()
#else
#define END_QUERY(q)
#endif
struct M33 {
    F32 m[9];
    Vec3f Row(int i) const { return Vec3f(m[i * 3], m[i * 3 + 1], m[i * 3 + 2]); }
};
// Followed object: slot 10 gives its focus point.
struct Actor {
    char p0[0x30];
    VS8(a) VS2(b) virtual Vec3f* Focus();   // vptr at +0x30
};
struct Target : Actor {
    Vec3f pos;                          // 0x34
    M33 rot;                            // 0x40
};
struct Camera {
    char p0[0xc];
    VS5(a) virtual void Reset(int);     // vptr at +0xc
};
struct FollowCam : Camera {
    GP(Target) target;                  // 0x10
    F32 height;                         // 0x14, above the target
    F32 radius;                         // 0x18
    F32 spin;                           // 0x1c
    char p20[0x2c - 0x20];
    Vec3f eye;                          // 0x2c
    char p38[0x44 - 0x38];
    Vec3f lastFocus;                    // 0x44
    Vec3f look;                         // 0x50
    S32 side;                           // 0x5c, 1 behind, 2 in front, 3 and 4 beside the target
    char p60[0x78 - 0x60];
    S32 f78;
    void SetSide(int s) { side = s; Reset(0); }
};
extern "C" {
extern F32 lbl_80405710;                // wanted radius
extern F32 lbl_80405714;                // wanted height
extern F32 lbl_80405720, lbl_80405724;  // look-at point ahead of and above the target
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
// Puts the camera behind its target (or at a given eye point); when a wall is between them it tries the next side.
extern "C" void fn_80210FEC(FollowCam* o, Vec3f* given)
{
    o->lastFocus = *o->target->Focus();
    o->height = lbl_80405714;
    o->radius = lbl_80405710;
    o->f78 = 0;
    o->spin = 0.0f;
    o->look = o->target->rot.Row(2);
    o->look *= lbl_80405720;
    o->look += *o->target->Focus();
    SetY(o->look, Y(o->look) + lbl_80405724);
    if (!given) {
        const M33& rot = o->target->rot;
        Vec3f v;
        switch (o->side) {
        case 2:
            v = rot.Row(2);
            break;
        case 3:
            v = rot.Row(0);
            v *= -1.0f;
            break;
        case 4:
            v = rot.Row(0);
            break;
        case 1:
        default:
            v = rot.Row(2);
            v *= -1.0f;
            break;
        }
        v *= lbl_80405710;
        AddY(v, lbl_80405714);
        o->eye = *o->target->Focus() + v;
        lbl_80405750->pool.Rewind();
        PORT_TEMP0(SegQuery, q);        // handed to guest code by address
        Ray& r = q.ray;
        r.SetKind(lbl_80406FCC);
        q.f14 = lbl_80405BF4;
        q.ray.SetLine(o->target->pos, o->eye);
        if (lbl_80405750->Find(&q)) {
            switch (o->side) {
            case 1:
            default:
                o->SetSide(2);
                break;
            case 2:
                o->SetSide(4);
                break;
            case 4:
                o->SetSide(3);
                break;
            case 3:
                break;
            }
        }
        END_QUERY(q);
    } else {
        o->eye = *given;
    }
}
