#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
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
// Collision query classes: CStageEntity <- CQuery <- CQuerySeg (segment). Vtable pointers are plain members here.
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
extern Id16 kClass_64000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, lbl_80405BD8, lbl_80405BDC;
extern const U32 lbl_80406FAC, lbl_80406FB4, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
extern GP(Pool) gCollisionInner;                 // shape pool
extern F32 lbl_80406F68, lbl_80406F6C, lbl_80406F8C;   // pi, 2 pi, radians to degrees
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
extern "C" Targets* fn_8021E898(Pool*, ...);     // array of the objects in the list, up to the first 0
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
    void SetTarget(Obj* o) {
        FreeTargets();
        if (f34) {
            f28 = o;
            f24 = 0;
        }
        if (!o) {
            targets = 0;
            owns = 0;
        } else {
            targets = fn_8021E898(gCollisionInner, o, 0);
            Pool* p = gCollisionInner;
            owns = 1;
            mark.Set(p);
        }
    }
};
struct Bits {
    U32 v;
    Bits() {}
    void Set(U32 x, U32 mask) { v = (v & ~mask) | (x & mask); }
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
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
    void SetSeg(const Vec3f& a, const Vec3f& b) { start = a; dir = b - a; }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD4) | (k & lbl_80406FD4); }
    void SetMode(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
    Vec3f& Start() { return start; }
};
struct SegQueryVt : Query {
    SegQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B70; }
};
struct SegQuery : SegQueryVt {
    Ray ray;
    Ray& GetRay() { return ray; }
    SegQuery(const Id16& i = kClass_64000000) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
    void Destroy(int) asm("CastQuery_dtor_a");         // destructor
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

struct Index24 { U8 b[3]; int Get() const { return b[0] | (b[1] << 8) | (b[2] << 16); } };
// two inline levels, as in the original (shared loop constants depend on it)
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
static inline Vec3f operator-(const Vec3f& v) { return Neg(v); }
struct Tri {
    char p0[4];
    U16 mat;
    U8 surf;
    char p7;
    Vec3f normal;
    char p14[0x1f - 0x14];
    U8 table;
    Index24 color;
    U8 shade;
    Vec3f Normal() const { return normal; }
    int HasColor() const { int r = 1; if (shade == 0) r = 0; return r; }
    Vec3f Color() const;
    float Shade() const { return (float)(shade - 1) * (1.0f / 254.0f); }
};
extern "C" GP(Vec3f) lbl_803A85F4[];           // vertex colour tables
inline Vec3f Tri::Color() const { return lbl_803A85F4[table][color.Get()]; }
struct TriHit { GP(Tri) tri; Vec3f pos; };
struct Surface { char p0[0x58]; U16 mat; U8 surf; };
struct Prim {
    char p0[0x14];
    S32 type;
    char p18[4];
    GP(Surface) surface;
    char p20[0x34 - 0x20];
    TriHit tri;
    char p44[0x64 - 0x44];
    Vec3f pos4, nrm4;
    Vec3f pos1, nrm1;
    TriHit* GetTri() { if (!tri.tri) return 0; return &tri; }
};
struct TypeId { U32 value, mask; };
struct SurfMap {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    virtual void S10();
    virtual int Find(const Vec3f& p, const Vec3f& dir, int);
};
struct ObjInfo { U16 f0, flags; };
struct Obj {
    U32 type; char p4[0x80 - 4];
    GP(ObjInfo) info;
    char p84[0x98 - 0x84];
    GP(SurfMap) surfaces;
    char p9c[0x1fc - 0x9c];
    S32 kind;
    char p200[0x2a0 - 0x200];
    Vec3f f2a0;
};
extern "C" TypeId kClass_40000000[], kClass_Protagonist[], kClass_Simple[];
static inline U32 TypeOf(Obj* o) { return o->type; }
static inline bool IsType(Obj* o, TypeId* t) { return (TypeOf(o) & t->mask) == t->value; }
struct Touch { char p0[0x1c]; GP(Prim) prim; char p20[8]; GP(Touch) next; bool Is(Prim* p) const { return prim == p; } };
struct Hit { char p0[0x18]; GP(Obj) obj; GP(Touch) touches; char p20[8]; GP(Hit) next;
};
struct HitRec {
    GP(Obj) obj;
    GP(Obj) sub;
    Vec3f pos, nrm;
    S16 mat;
    U8 surf;
    F32 t;
    GP(Prim) prim;
    GP(Hit) owner;
    S32 hasCol;
    F32 shade;
    Vec3f col;
    HitRec() { sub = 0; }
    Vec3f& Col() { return col; }
    Vec3f& Nrm() { return nrm; }
    static Hit* FindOwner(Result* n, const Ray& r) {
        for (Hit* x = (Hit*)(void*)n->hits; x; x = x->next)
            for (Touch* y = x->touches; y; y = y->next)
                if (y->prim == r.prim) return x;
        return 0;
    }
    bool Fill(Ray& r, Result* n) {
        if (!n) { sub = 0; return 0; }
        U32 mode = r.flags.v & lbl_80406FD8;
        if (mode == lbl_80406FCC) {
            bool any = true;
            sub = 0;
            if (!r.prim) any = false;
            return any;
        }
        if (mode == lbl_80406FC0) {
            sub = 0;
            return 1;
        }
        if (!r.prim) { sub = 0; return 0; }
        owner = FindOwner(n, r);
        obj = owner->obj;
        t = r.t;
        prim = r.prim;
        Prim* p = prim;
        switch (p->type) {
        case 0: {
            TriHit* m = p->GetTri();
            sub = 0;
            pos = m->pos;
            nrm = m->tri->Normal();
            mat = m->tri->mat;
            surf = m->tri->surf;
            if (m->tri->HasColor()) {
                hasCol = 1;
                col = m->tri->Color();
                shade = m->tri->Shade();
            } else {
                ZeroVec(Col());
                shade = 0.0f;
                hasCol = 0;
            }
            break;
        }
        case 1:
            pos = p->pos1;
            nrm = p->nrm1;
            if (IsType(obj, kClass_40000000)) {
                Surface* s = p->surface;
                sub = 0;
                mat = s->mat;
                surf = s->surf;
            } else if (IsType(obj, kClass_Protagonist)) {
                sub = obj;
                mat = -1;
                SurfMap* sm = sub->surfaces;
                if (!sm) surf = 0xff;
                else surf = sm->Find(pos, -Nrm(), -1);
            } else {
                sub = 0;
                mat = -1;
                surf = 0xff;
            }
            break;
        case 4:
            pos = p->pos4;
            nrm = p->nrm4;
            sub = 0;
            mat = -1;
            surf = 0xff;
            break;
        }
        return 1;
    }
};
struct Engine;
extern "C" {
extern GP(Engine) gCollision;
float sinf(float);                      // sinf
float cosf(float);                      // cosf
float atan2f(float y, float x);           // atan2f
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
static inline bool Cast(SegQuery& q, HitRec& h) { return h.Fill(q.GetRay(), gCollision->Find(&q)); }
struct M33 {
    F32 m[9];
    M33() {}
    void SetRotY(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
};
inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct Extent { char p0[0x14]; F32 height; };
struct Body { VS8(a) VS6(b) virtual Extent* GetExtent(); };
struct Mover {
    char p0[0x34];
    Vec3f pos;
    char p40[0x190 - 0x40];
    Body body;
    char p194[0x28c - 0x194];
    F32 height;
    char p290[0x2a0 - 0x290];
    Vec3f rot;
    float Height() const { return height; }
    Body* GetBody() { return &body; }
};
struct Seg {
    Vec3f a, b;
    Seg() {}
    void Set(const Vec3f& s, const Vec3f& e) { a = s; b = e; }
};
struct Hit2 { Vec3f pos, normal; GP(char) surface; S32 f1c; };
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
extern "C" {
extern GP(char) gWater;
extern GP(char) gSplashes;
int fn_802DD678(char*, Seg*, Hit2*, int);   // in a2=6 out a3=3
int fn_802FC184(char*, Seg*, Hit2*, int);   // in a2=6 out a3=3
}
static inline float Zero() { return 0.0f; }
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}

// Scans n (at most 36) directions around the mover: a direction is free when a horizontal segment of length `len` hits nothing and
// a segment of length `drop` down from its end finds ground that no surface of the two other worlds covers. Free
// directions form circular runs; returns the free angle closest to the present heading and to the middle of its run, or the heading itself.
extern "C" float fn_801F488C(Mover* o, int n, float len, float drop)
{
    int runs = 0;
    if (n < 1 || n > 36) n = 36;
    Vec3f from;
    Vec3f fwd;
    S32 blocked[36];
    S32 start[36];
    S32 count[36];
    HitRec h;
    SegQuery q;
    q.GetRay().SetMode(lbl_80406FC4);
    q.SetTarget((Obj*)o);
    q.f1c = lbl_80405BD8;
    const Vec3f& p = o->pos;
    from.Set(X(p), Y(p) + o->Height() - o->GetBody()->GetExtent()->height * 0.5f, Z(p));
    float y = Zero();
    fwd.Set(0.0f, 0.0f, len);
    int i;
    for (i = 0; i < n; i++) {
        M33 rot;
        rot.SetRotY((float)i * (6.2831855f / (float)n));
        Vec3f v;
        Seg s;
        v = fwd * rot;
        s.Set(from, from + v);
        q.GetRay().SetSeg(s.a, s.b);
        gCollision->pool.Rewind();
        blocked[i] = Cast(q, h);
        if (!blocked[i]) {
            s.Set(from + v, from + v);
            s.b.y -= drop;
            q.GetRay().SetSeg(s.a, s.b);
            blocked[i] = !Cast(q, h);
            if (!blocked[i]) {
                Hit2 hit;
                if (fn_802DD678(gWater, &s, &hit, 0) || fn_802FC184(gSplashes, &s, &hit, 0) != -1) {
                    y = h.pos.y;
                    if (y < hit.pos.y) blocked[i] = 1;
                }
            }
        }
    }
    int first = 0;
    while (first < n && !blocked[first]) first++;
    if (first >= n) {
        float yaw = o->rot.y;
        q.Destroy(2);
        return yaw;
    }
    int open = 0;
    for (i = 0; i < n + 1; i++) {
        if (blocked[(first + i) % n]) {
            if (open) {
                runs++;
                open = 0;
            }
        } else {
            if (!open) {
                start[runs] = first + i;
                count[runs] = 0;
                open = 1;
            }
            count[runs]++;
        }
    }
    if (!runs) {
        float yaw = o->rot.y;
        q.Destroy(2);
        return yaw;
    }
    float best = 100000.0f;
    float angle = 0.0f;
    for (i = 0; i < runs; i++) {
        float mid = (float)(start[i] + (count[i] - 1) / 2) * (6.2831855f / (float)n);
        for (int j = 0; j < count[i]; j++) {
            float a = (float)(start[i] + j) * (6.2831855f / (float)n);
            float turn = __builtin_fabsf(WrapPi(a - Y(o->rot)));
            float score = turn * 1.2f + __builtin_fabsf(WrapPi(a - mid));
            if (score < best) {
                angle = a;
                best = score;
            }
        }
    }
    q.Destroy(2);
    return angle;
}
