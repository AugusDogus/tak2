#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x10=0x92600000,0x92600034=0,0x92600038=0,0x9260003c=0,a1+0x188=0,a1+0x18c=0,a1+0x190=0,a1+0x194=0,a1+0x184=0x40400000
// ppcdiff-run: PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_POKE=0x80404F64=0x93000000,0x80404EDC=0x93100000,0x80405750=0x93200000,0x8040572C=0x93300000,0x80405778=0x93400000,0x804055C4=0x93500000,0x80405788=0x93600000,0x804056A0=0x93700000
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
#include "game/vtab.h"
// Segment query against the collision manager lbl_80405750. Usage:
//   SegQuery q; q.f14 = lbl_80405BF4; q.ray.Set(start, dir); q.ray.flags.Set(lbl_80406FCC, lbl_80406FD8);
//   lbl_80405750->pool.Rewind(); Result* r = lbl_80405750->Find(&q);
struct Pool;
struct Result;
struct Query;
struct CollMgr;
struct Id16 { S32 w[4]; };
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
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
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
        U32 f = 0;
        f = Bits::Mix(f, lbl_80406FBC, lbl_80406FD4);
        f = Bits::Mix(f, lbl_80406FAC, lbl_80406FD0);
        f = Bits::Mix(f, lbl_80406FC0, lbl_80406FD8);
        flags.v = f;
        f30 = 0;
    }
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
    SegQuery(const Id16& i = lbl_803C5C9C) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
};
struct Stick {
    char p0[0xa4];
    F32 x, y;
    char pac[0xdc - 0xac];
    S32 on;
    float X() const { return on ? x : 0.0f; }
    float Y() const { return on ? y : 0.0f; }
};
struct PadMgr { VS8(a) VS2(b) virtual Stick* State(int); };   // entry 10
struct Player { char p0[0x34]; Vec3f pos; char p40[0x60fc - 0x40]; S32 pad; };
struct OrbitCam {
    char p0[0x10];
    GP(Player) target;
    F32 pitch;
    char p18[0x2c - 0x18];
    Vec3f pos;
    char p38[0x50 - 0x38];
    Vec3f at;
    char p5c[0x15c - 0x5c];
    S32 toggle;
    char p160[0x184 - 0x160];
    F32 still;
    Vec3f lastPos;
    S32 seated;
};
extern "C" {
extern F32 lbl_803D5278[];               // frame time
extern GP(PadMgr) lbl_804055C4;
void fn_801012F8(OrbitCam*);
float fn_80211888(OrbitCam*, float);
void fn_80100F10(OrbitCam*, float, float);
void fn_80211AAC(OrbitCam*, int);
void fn_80101C5C(OrbitCam*);
}
static inline Vec3f& Self(Vec3f& r) { return r; }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = Self(v).Length(); Self(v) *= 1.0f / l; return v; }

// Camera follow update (p; m is passed through to fn_80211AAC): applies the pad's two axes to the
// angle (+0x14) and distance, runs the camera step, then casts a ray from the camera (+0x2c) toward the focus
// (+0x50) and re-seats it (fn_80101C5C) on a hit, or after the target has hardly moved for more than 2 s.
extern "C" void fn_8010137C(OrbitCam* p, int m) {
    if (p->toggle) {
        fn_801012F8(p);
        p->toggle = 0;
    }
    Stick* s = lbl_804055C4->State(p->target->pad);
    float x = s->X();
    float y = s->Y();
    float dt = lbl_803D5278[0];
    float d = y * dt * 2.0f;
    p->pitch += d;
    fn_80211888(p, p->pitch + d);
    dt *= 10.0f;
    float turn = x * dt;
    if (turn != 0.0f) fn_80100F10(p, turn, 3.0f);
    fn_80211AAC(p, m);
    SegQuery q;
    q.f14 = lbl_80405BF4;
    Ray& r = q.ray;
    r.Set(p->pos, Unit(p->pos - p->at));
    r.SetKind(lbl_80406FCC);
    CollMgr* mgr = lbl_80405750;
    mgr->pool.Rewind();
    if (mgr->Find(&q)) fn_80101C5C(p);
    Vec3f pos = p->target->pos;
    if (!((p->lastPos - pos).Length() >= 0.001f)) {
        if (!p->seated && p->still > 2.0f) fn_80101C5C(p);
        p->still += lbl_803D5278[0];
    } else {
        p->seated = 0;
        p->still = 0.0f;
    }
    p->lastPos = pos;
    fn_8002E9AC(&q, 2);
}
