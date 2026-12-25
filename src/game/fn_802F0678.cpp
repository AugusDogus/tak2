#include "port/types.h"
#include "math/vec.h"
// Proved by fn_80212554 (1769 instructions, three queries in one function). Needs port/types.h, math/vec.h.
// SegQuery q; Ray& r = q.ray; q.f14 = ..; r.SetKind(..); q.ray.Set(a, d); if (gCollision->Find(&q)) r.GetPos(p) / r.GetNormal(n);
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
    const Contact* Tri() const { if (!tri.mat) return 0; return &tri; }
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
    int GetHit(Vec3f& pos, Vec3f& nrm) const
    {
        if (!IsSolid()) return 0;
        const Prim* p = prim;
        switch (p->kind) {
        case 0: pos = p->Tri()->pos; nrm = p->Tri()->mat->Nrm(); break;
        case 1: pos = p->shapePos; nrm = p->shapeNrm; break;
        case 4: pos = p->planePos; nrm = p->planeNrm; break;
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
    Ray& GetRay() { return ray; }
    ~SegQuery() { CastQuery_dtor_a(Self(), 2); }
};

struct M4 {
    F32 m[4][4];
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetPos(const Vec3f& p) { float x = p.x, y = p.y, z = p.z; m[3][0] = x; m[3][1] = y; m[3][2] = z; }
    Vec3f Row2() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
struct Inst;
struct Sphere { S32 pad; Vec3f c; F32 r; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; union { GP(Sphere) s2; F32 d0; }; F32 d1; };
struct Bounder { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Update(Inst* i); };
struct Inst {
    U8 b0, flags; U16 h2; char pad4[0xc]; M4 m; Vec3f center; F32 radius; Vec3f lo; Vec3f hi;
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };
    char pad7c[0x10]; F32 f8c; char pad90[0x70];
    bool Dyn() const { return flags & 0x20; }
    bool HasLods() const { return (h2 & 4) != 0; }
    Sphere* Lod(float d)
    {
        if (!HasLods()) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    void Bounds()
    {
        if (Dyn()) bounder->Update(this);
        else { Sphere* s = Lod(0.0f); if (s) { center = m.Transform(s->c); lo = Sub(center, radius); hi = Add(center, radius); } }
    }
};

struct M33 : Mtx33 {
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Up() const { return Vec3f(m[3], m[4], m[5]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
struct Info { char pad[8]; F32 height, mass; };
struct State {
    GP(M4) out; S32 f4; Vec3f vel, spin, pos; M33 rot; Vec3f half; char pad5c[0x54]; S32 asleep; GP(Info) info; F32 t; F32 bc;
    const M33& Rot() const { return rot; }
    const Vec3f& Half() const { return half; }
    const Vec3f& Pos() const { return pos; }
    void SetVel(const Vec3f& v) { vel = v; }
    void Kick(const Vec3f& v) { vel = v; asleep = 0; }
    void Kick2(const Vec3f& v) { asleep = 0; vel = v; }
    void Kick3(const Vec3f& v, float k) { vel = v * k; asleep = 0; }
};
struct Blob : Inst { State st; };
struct Body { char pad[0x34]; Vec3f pos; const Vec3f& Pos() const { return pos; } };
struct Group { GP(Body) b; S32 f4; F32 radius, push, f10, f14, lenSq, f1c; Vec3f along, side; F32 len; };
extern "C" {
float fn_8020CAB0(void);
void fn_802F5168(State*, Vec3f*);
void LeafSystem__InitLeafInstance(State*, int);
void LeafSystem__UpdateLeafTransform(State*, float);
void fn_802F12E4(const Vec3f&, const Vec3f&, M4&);
}
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f Lowest(const Vec3f& half, const Vec3f& up) { float h = Dot(half, up); if (h > 0.0f) h = -h; return half * h; }
static inline void AddY(Vec3f& v, float k) { v.y += k; }
static inline Vec3f Up(const Mtx33& M) { return Vec3f(M.m[3], M.m[4], M.m[5]); }
static inline float Neg(float h) { if (h > 0.0f) h = -h; return h; }
static inline void SetY(Vec3f& v, float k) { v.y = k; }
static inline void Flat(Vec3f& v) { v.y = 0.0f; }
static inline void SetXYZ(Vec3f& v, float x, float y, float z) { v.x = x; v.y = y; v.z = z; }
extern "C" void fn_802F0678(void* o, Group* g, float dt, Blob* blob)
{
    State* st = &blob->st;
    ZeroVec(st->vel);
    ZeroVec(st->spin);
    float k;
    if (g) {
        Vec3f d = st->Pos() - g->b->pos;
        float distSq = LenSq(d);
        float dist = d.Length();
        k = 1.0f - dist / g->radius;
        float w = k * g->len;
        Vec3f dir = d * (1.0f / dist);
        float dot = Dot(g->along, dir);
        if (k > 0.0f && w > 0.1f) {
            Vec3f v;
            if (st->asleep) {
                float x = fn_8020CAB0(), y = fn_8020CAB0(), z = fn_8020CAB0();
                v.Set(x, y, z);
                v *= st->info->mass * (g->len * 0.4f + 0.6f);
                fn_802F5168(st, &v);
            }
            float f = w * g->push;
            if (dot > 0.0f) {
                SetY(dir, 0.0f);
                
                v = dir * ((1.0f - dot) * 0.5f);
                v.y += dot;
                st->SetVel(v * f); st->asleep = 0;
            } else if (dist < g->f10) {
                
                v.x = -dir.x; v.y = -dot; v.z = -dir.z;
                st->SetVel(v * f); st->asleep = 0;
            }
        }
    }
    if (!st->asleep) {
        SegQuery q;
        Vec3f up;
        q.f14 = kLayerC0000000; q.GetRay().SetKind(lbl_80406FC4); q.GetRay().start = st->pos; up = st->Rot().Up();
        const Vec3f& half = st->half; k = Neg(Dot(half, up));
        Vec3f a; a = half * k * 0.33f;
        st->vel += a;
        st->asleep = 0;
        LeafSystem__UpdateLeafTransform(st, dt);
        q.GetRay().Dir() = st->pos - q.GetRay().Start();
        gCollision->pool.Rewind();
        if (gCollision->Find(&q)) {
            Vec3f p, n;
            if (q.GetRay().GetHit(p, n)) {
                M4& m = blob->m;
                Vec3f fwd;
                fwd = m.Row2();
                fn_802F12E4(n, fwd, m);
                float x = p.x; float y = p.y + st->info->height; float z = p.z; m.m[3][0] = x; m.m[3][2] = z; m.m[3][1] = y; p.y = y;
                LeafSystem__InitLeafInstance(st, 1);
            }
        }
    }
    blob->Bounds();
}
