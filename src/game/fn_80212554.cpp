#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
// Segment query against the collision manager gCollision (as in fn_8010137C, with the hit point and normal of the result). The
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
extern GP(CollMgr) gCollision;
extern Id16 kClass_64000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, kLayerC0000000;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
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
        vt = CStageEntity__vtable;
        id = i;
        f10 = kLayerNone;
        f14 = kLayerAll;
        f18 = kLayerNone;
        f1c = kLayerNone;
        f20 = kLayerNone;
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
    SegQuery* Self() { return this; }
    ~SegQuery() { CastQuery_dtor_a(Self(), 2); }
};
// Followed object: slot 10 gives its focus point.
struct Target {
    char p0[0x30];
    VS8(a) VS2(b) virtual Vec3f* Focus();
};
// The host build keeps queries in guest memory (PORT_TEMP0), where the destructor has to be called by hand.
#ifdef TAK2_HOST
#define END_QUERY(q) q.~SegQuery()
#else
#define END_QUERY(q)
#endif
struct OrbitCam {
    char p0[0x10];
    GP(Target) target;
    F32 height;                         // 0x14, above the target
    F32 radius;                         // 0x18
    F32 spin;                           // 0x1c, angular speed
    F32 decay;                          // 0x20
    char p24[4];
    F32 follow;                         // 0x28, share of the target's movement
    char p2c[0x44 - 0x2c];
    Vec3f lastFocus;                    // 0x44
    char p50[0x9c - 0x50];
    char feelers[4];                    // 0x9c
};
struct Clock { char p0[0x1c]; F32 dt; };
extern "C" {
extern Clock gTime;
extern F32 lbl_803D5278[];               // frame time
extern F32 lbl_80405710;                 // wanted radius
extern F32 lbl_80406F68;                 // pi
float sinf(float);    // sinf
float cosf(float);    // cosf
int fn_80210214(Vec3f*, Vec3f*);         // is anything between two points
Vec3f fn_802107B0(char* feelers, Vec3f* eye, Vec3f* look);   // push away from walls
void fn_80211AA0(OrbitCam*, float spin, float decay);
}
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    SetCross(r, a, b);
    return r;
}
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline int Bad(float f) { return (*(unsigned*)&f & 0x7f800000) == 0x7f800000; }   // infinite or not a number
static inline void SetRotY(Mtx33& r, float a)
{
    float s = sinf(a);
    float c = cosf(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
// Next eye point of the orbit camera: follows the target, turns around `at` unless a wall is beside it, eases to the wanted
// height, and moves in when something is between the two points.
extern "C" Vec3f fn_80212554(OrbitCam* c, Vec3f* eye, Vec3f* at)
{
    Vec3f pos = *eye;
    Vec3f move = *c->target->Focus();
    move -= c->lastFocus;
    move *= c->follow;
    pos += move;
    {
        Vec3f up;
        up.Set(0.0f, 1.0f, 0.0f);
        Vec3f fwd = pos - *at;
        Vec3f side = Cross(fwd, up);
        NormFast(side);
        Vec3f back(-side.x, -side.y, -side.z);
        gCollision->pool.Rewind();
        PORT_TEMP0(SegQuery, q);         // handed to guest code by address
        Ray& r = q.ray;
        r.SetKind(lbl_80406FCC);
        q.f14 = kLayerC0000000;
        if (!(c->spin >= 0.0f)) {
            q.ray.Set(pos, side);
            if (gCollision->Find(&q)) c->spin = 0.0f;
        }
        if (!(c->spin <= 0.0f)) {
            q.ray.Set(pos, back);
            if (gCollision->Find(&q)) c->spin = 0.0f;
        }
        END_QUERY(q);
    }
    float turn = c->decay * c->spin * gTime.dt;
    if (Bad(turn)) turn = c->spin = 0.0f;
    c->spin -= turn;
    Mtx33 rot;
    SetRotY(rot, turn);
    Vec3f rel = pos;
    rel -= *at;
    rel = rel * rot;
    float y = rel.y;
    SetY(rel, 0.0f);
    NormFast(rel);
    rel *= c->radius;
    rel.y = y;
    pos = *at + rel;
    float want = c->target->Focus()->y + c->height;
    float now = eye->y;
    SetY(pos, now);
    if (!(want <= now)) {
        PORT_TEMP(Vec3f, a)(pos);
        a.y = now;
        PORT_TEMP(Vec3f, b)(a);
        b.y += 1.0f;
        if (!fn_80210214(&a, &b)) {
            float k = gTime.dt * 4.0f;
            AddY(pos, (want - now) * k);
        }
    } else if (!(want >= now)) {
        PORT_TEMP(Vec3f, a)(pos);
        a.y = now;
        PORT_TEMP(Vec3f, b)(a);
        b.y -= 1.0f;
        if (fn_80210214(&a, &b)) {
            SetY(pos, now);
        } else {
            float k = gTime.dt * 4.0f;
            AddY(pos, (want - now) * k);
            Vec3f low = pos;
            low.y -= 1.0f;
            PORT_TEMP0(SegQuery, q);         // handed to guest code by address
            q.f14 = kLayerC0000000;
            Ray& r = q.ray;
            q.ray.Set(pos, low - pos);
            r.SetKind(lbl_80406FC4);
            gCollision->pool.Rewind();
            if (gCollision->Find(&q)) {
                Vec3f p;
                if (r.GetPos(p)) SetY(pos, p.y + 1.0f);
            }
            END_QUERY(q);
        }
    }
    Vec3f push = fn_802107B0(c->feelers, &pos, at);
    int hit = 0;
    pos += push;
    gCollision->pool.Rewind();
    PORT_TEMP0(SegQuery, q);         // handed to guest code by address
    Ray& r = q.ray;
    q.f14 = kLayerC0000000;
    r.SetKind(lbl_80406FC4);
    q.ray.start = pos;
    q.ray.Dir() = pos - *at;
    SetY(q.ray.Dir(), 0.0f);
    NormFast(q.ray.Dir());
    if (gCollision->Find(&q)) {
        hit = 1;
        pos -= q.ray.Dir() * (1.0f - r.t);
        c->radius -= 1.0f - r.t;
    } else {
        Flip(q.ray.Dir());
        if (gCollision->Find(&q)) {
            float k = 1.0f - r.t;
            Vec3f d = q.ray.Dir() * -k;
            Vec3f n;
            r.GetNormal(n);
            Vec3f s = Cross(d, n);
            if (!(s.y <= 0.0f)) {
                float lim = lbl_80406F68 * 0.25f;
                if (!(c->spin < -0.01f) && !(c->spin >= lim)) fn_80211AA0(c, lim, 1.0f);
            } else {
                float lim = -lbl_80406F68 * 0.25f;
                if (!(c->spin > 0.01f) && !(c->spin <= lim)) fn_80211AA0(c, lim, 1.0f);
            }
            hit = 1;
            pos += d;
            c->radius += k;
        }
    }
    if (!hit) c->radius += (lbl_80405710 - c->radius) * lbl_803D5278[0];
    END_QUERY(q);
    return pos;
}
