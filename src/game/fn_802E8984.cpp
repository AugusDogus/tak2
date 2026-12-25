#include "port/types.h"
#include "math/vec.h"
#ifdef TAK2_HOST
typedef size_t SizeT;
#else
typedef unsigned SizeT;
#endif
struct Pool;
struct Mark;
struct Chunk {
    GP(Pool) pool;
    S32 prev, self, end;
    Chunk() {}
    virtual ~Chunk();
};
extern "C" Chunk* fn_80181434(Chunk*, Pool*);   // constructor of the marker node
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
    void Rewind();
};
struct Mark {
    GP(Chunk) node;
    GP(Mark) prev;
    GP(Mark) next;
    S32 top;
    S32 last;
    void Clear()
    {
        node = 0;
        prev = 0;
        next = 0;
        top = 0;
        last = -1;
    }
    Mark() { Clear(); }
    void Release()
    {
        if (node) {
            Pool* p = node->pool;
            if (this == p->marks) p->marks = prev;
            prev->next = next;
            if (next) next->prev = prev;
            node->~Chunk();
            p->Free(node);
            Clear();
        }
    }
    void Set(Pool* p)
    {
        Release();
        int off = p->top;
        Chunk* n = (Chunk*)p->Alloc(sizeof(Chunk));
        if (n) {
            fn_80181434(n, p);
            node = n;
            prev = p->marks;
            next = 0;
            top = p->top;
            last = off;
            p->marks->next = this;
            p->marks = this;
        }
    }
};
inline void Pool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
// Collision query classes: CStageEntity <- CQuery <- vertical line query. Vtable pointers are plain members here.
struct Obj;
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; }
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; } };
struct Prim;
struct Ray;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 kClass_68000000;
extern F32 lbl_80405900, lbl_80405908;
extern Flags kLayerNone, kLayerAll, kLayer20000000, kLayer1FBFFFFF;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FC8, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B20[], lbl_80344E68[], lbl_80344E50[];
}
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Obj) f28;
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
struct Targets : Chunk {
    char p14[4];
    S32 count; S32 f1c; GP(GP(Obj)) ids;
};
struct Query;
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
    void ScanTargets() {
        int n = targets->count;
        if (n > 1) {
            f24 = 1;
        } else {
            f24 = 0;
            if (n == 1) f28 = targets->ids[0];
            else f28 = 0;
        }
    }
    void SetTargets() {
        if (targets == 0) {
            f24 = 0;
            f28 = 0;
            return;
        }
        ScanTargets();
    }
    void FreeTargets() {
        if (owns) {
            mark.Release();
            if (targets) {
                Targets* t = targets;
                if (t->pool) {
                    t->~Targets();
                    t->pool->Free(t);
                } else
                    delete t;
            }
        }
    }
    void SetTargetList(Targets* l, int own) {
        FreeTargets();
        targets = l;
        if (!l) {
            owns = 0;
            if (f34) {
                f24 = 0;
                f28 = 0;
            }
        } else {
            owns = own;
            if (owns && targets->pool) mark.Set(targets->pool);
            if (f34) ScanTargets();
        }
    }
};
struct Bits {
    U32 v;
    Bits() {}
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
struct Tri { char p0[8]; Vec3f nrm; Vec3f Nrm() const { return nrm; } };
struct TriRef { GP(Tri) tri; };
struct Prim {
    char p0[0x14];
    S32 kind;
    char p18[0x34 - 0x18];
    TriRef tri;
    char p38[0x64 - 0x38];
    Vec3f planePos, planeNrm;
    Vec3f shapePos, shapeNrm;
    const TriRef* GetTri() const { const TriRef* r = &tri; if (!tri.tri) r = 0; return r; }
};
struct Ray {
    S32 type;
    Vec3f start, dir;
    Bits flags;
    F32 t0, t1, t;
    GP(Prim) prim;
    S32 f30;
    Vec3f hit;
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
    void SetSeg(const Vec3f& a, const Vec3f& b) { start = a; dir = b - a; }
    int IsSolid() const
    {
        U32 k = flags.v & lbl_80406FD8;
        return k == lbl_80406FC4 || k == lbl_80406FC8;
    }
    int GetNormal(Vec3f& out) const
    {
        if (!IsSolid()) return 0;
        const Prim* p = prim;
        switch (p->kind) {
        case 0: out = p->GetTri()->tri->Nrm(); break;
        case 1: out = p->shapeNrm; break;
        case 4: out = p->planeNrm; break;
        default: return 0;
        }
        return 1;
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void Init(U32 c, float a, float b) {
        t0 = a;
        t1 = b;
        flags.v = (flags.v & ~lbl_80406FD4) | (lbl_80406FBC & lbl_80406FD4);
        flags.v = (flags.v & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
        flags.v = (flags.v & ~lbl_80406FD8) | (c & lbl_80406FD8);
    }
};
struct QueryXZVt : Query {
    QueryXZVt(const Id16& i) : Query(i) { vt = lbl_80384B20; }
};
struct QueryXZ : QueryXZVt {
    Ray ray;
    Ray& GetRay() { return ray; }
    void SetTop(float y) { ray.Start().y = y; ray.Dir().Set(0.0f, -1.0f, 0.0f); }
    void SetXZ(float x, float z) { ray.Start().x = x; ray.Start().z = z; }
    void Set(float x, float y, float z) { SetTop(y); SetXZ(x, z); }
    void Above(const Vec3f& p, float h) { Set(p.x, p.y + h, p.z); }
    QueryXZ(const Id16& i = kClass_68000000) : QueryXZVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
        ray.Init(lbl_80406FC4, 0.0f, lbl_80405908);
        SetTop(lbl_80405900);
        SetXZ(0.0f, 0.0f);
    }
    void Destroy(int) asm("CQuery__dtor");         // destructor
};
struct Result {
    GP(Pool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(char) hits;
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Pool* p) throw() { return p->Alloc(n); }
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

struct Engine;
extern "C" {
extern GP(Engine) gCollision;
void CCollisionMgr_Cast(Engine*, Result*, Pool*, Query*);
}
struct Engine {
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
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
template <class T> static inline T Max(T a, T b) { if (a > b) return a; return b; }
static inline float Max3(float a, float b, float c) { return Max(a, Max(b, c)); }
struct M4 {
    F32 m[4][4];
    void SetRows(const Vec3f& a, const Vec3f& b, const Vec3f& c)
    {
        m[0][0] = a.x; m[0][1] = a.y; m[0][2] = a.z;
        m[1][0] = b.x; m[1][1] = b.y; m[1][2] = b.z;
        m[2][0] = c.x; m[2][1] = c.y; m[2][2] = c.z;
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
struct Shadow;
struct Sphere { S32 pad; Vec3f c; F32 r; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; union { GP(Sphere) s2; F32 d0; }; F32 d1; };
struct Bounder { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Update(Shadow* i, float k); };
struct Shadow {
    U8 b0, b1; U16 h2;
    char pad4[0xc];
    M4 m;
    Vec3f center; F32 radius; Vec3f lo; Vec3f hi;
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };
    char pad7c[0xf8 - 0x7c];
    F32 lift;                // 0xf8
    Vec3f scale;             // 0xfc
    GP(Vec3f) pos; GP(void) rot;   // 0x108
    char pad110[0x138 - 0x110];
    S32 mode;                // 0x138
    Vec3f up;                // 0x13c
    S32 keep;                // 0x148
    char pad14c[0x160 - 0x14c];
    F32 height;              // 0x160
    S32 anyLayer;            // 0x164
    GP(Targets) ignore;      // 0x168
    Sphere* Lod(float d)
    {
        if (!(h2 & 4)) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    void Bounds(float k)
    {
        if (b1 & 0x20) {
            bounder->Update(this, k);
        } else {
            Sphere* s = Lod(0.0f);
            if (s) {
                center = m.Transform(s->c);
                radius = s->r * k;
                lo = Sub(center, radius);
                hi = Add(center, radius);
            }
        }
    }
};
extern "C" {
int fn_80308860(Shadow*, float);
void Render__GetProjectedObjectGroundXZ(Shadow*, F32*, F32*);
void fn_802E8870(Shadow*);
int fn_8030869C(Shadow*, float, float);
}
// Drops a ground shadow: finds the floor under the owner, tilts the quad to its normal and refreshes the bounds.
extern "C" void fn_802E8984(Shadow* s, float distSq)
{
    if (s->mode == 2) {
        fn_80308860(s, distSq);
        return;
    }
    M4& m = s->m;
    Render__GetProjectedObjectGroundXZ(s, &m.m[3][0], &m.m[3][2]);
    gCollision->pool.Rewind();
    PORT_TEMP0(QueryXZ, q);         // handed to guest code by address
    const Ray& ray = q.ray;
    q.SetTargetList(s->ignore, 0);
    if (!s->anyLayer) q.f1c = kLayer1FBFFFFF;
    q.Set(m.m[3][0], s->pos->y + s->height, m.m[3][2]);
    if (gCollision->Find(&q)) {
        m.m[3][1] = q.ray.hit.y + s->lift;
        ray.GetNormal(s->up);
        s->keep = 2;
    } else {
        if (s->keep <= 0) {
            fn_802E8870(s);
            q.Destroy(2);
            return;
        }
        s->keep = s->keep - 1;
    }
    const Vec3f& up = s->up;
    Vec3f fwd(0.0f, 0.0f, 1.0f);
    Vec3f side = Cross(fwd, up);
    NormFast(side);
    fwd = Cross(up, side);
    fwd *= Z(s->scale);
    side *= s->scale.x;
    m.SetRows(-side, up, fwd);
    fn_8030869C(s, m.m[3][1], distSq);
    s->Bounds(Max3(s->scale.x, 1.0f, Z(s->scale)));
    if (s->mode == 1) s->mode = 2;
    q.Destroy(2);
}
