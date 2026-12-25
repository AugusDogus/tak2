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
    Chunk(Pool* p) { pool = p; }
    virtual ~Chunk();
};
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
};
inline void Pool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
// Collision query classes: CStageEntity <- CQuery <- CQueryXZ (vertical line). Vtable pointers are plain members here.
// One more inline level around an address keeps it in its own register (the loop pass counts the copy).
static inline Vec3f& SelfV(Vec3f& v) { return v; }
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; } };
struct Prim;
struct Ray;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 kClass_64000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, lbl_80405BD8;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
}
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
};
struct Bits {
    U32 v;
    void Set(U32 x, U32 mask)
    {
        v &= ~mask;                      // two statements: the instruction count matters in loops
        v |= x & mask;
    }
};
static inline U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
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
        f30 = 0;
        flags.v = Mix(Mix(Mix(0, lbl_80406FBC, lbl_80406FD4), lbl_80406FAC, lbl_80406FD0), lbl_80406FC0, lbl_80406FD8);
    }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void SetMode(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
    void Set(const Vec3f& a, const Vec3f& b) { Start() = a; Dir() = b - a; }
};
struct SegQueryVt : Query {
    SegQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B70; }
};
struct SegQuery : SegQueryVt {
    Ray ray;
    Ray& GetRay() { return ray; }
    void Destroy(int) asm("CastQuery_dtor_a");
    SegQuery(const Id16& i = kClass_64000000) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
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
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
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
struct Obj { U32 type; char p4[0x98 - 4]; GP(SurfMap) surfaces; };
extern "C" TypeId kClass_40000000[], kClass_Protagonist[];
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
struct Touch { char p0[0x1c]; GP(Prim) prim; char p20[8]; GP(Touch) next; };
struct Hit { char p0[0x18]; GP(Obj) obj; GP(Touch) touches; char p20[8]; GP(Hit) next; };
struct HitRec {
    GP(Obj) obj;
    GP(Obj) sub;
    Vec3f pos, nrm;
    U16 mat;                             // 0xffff: none
    U8 surf;
    F32 t;
    GP(Prim) prim;
    GP(Hit) owner;
    S32 hasCol;
    F32 shade;
    Vec3f col;
    HitRec() { sub = 0; }
    HitRec& operator=(const HitRec& o) {
        sub = o.sub;
        pos = o.pos;
        nrm = o.nrm;
        mat = o.mat;
        surf = o.surf;
        t = o.t;
        prim = o.prim;
        hasCol = o.hasCol;
        shade = o.shade;
        col = o.col;
        return *this;
    }
    Vec3f& Col() { return col; }
    Vec3f& Nrm() { return nrm; }
    Vec3f& Pos() { return pos; }
    static Hit* FindOwner(Result* n, const Ray& r) {
        for (Hit* x = (Hit*)(void*)n->hits; x; x = x->next)
            for (Touch* y = x->touches; y; y = y->next)
                if (y->prim == r.prim) return x;
        return 0;
    }
    int Fill(Ray& r, Result* n) {
        if (!n) { sub = 0; return 0; }
        U32 mode = r.flags.v & lbl_80406FD8;
        if (mode == lbl_80406FCC) {
            int any = 1;
            sub = 0;
            if (!r.prim) any = 0;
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
                ZeroVec(SelfV(Col()));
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
                mat = 0xffff;
                SurfMap* sm = sub->surfaces;
                if (!sm) surf = 0xff;
                else surf = sm->Find(pos, -Nrm(), -1);
            } else {
                sub = 0;
                mat = 0xffff;
                surf = 0xff;
            }
            break;
        case 4:
            pos = p->pos4;
            nrm = p->nrm4;
            sub = 0;
            mat = 0xffff;
            surf = 0xff;
            break;
        }
        return 1;
    }
};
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
static inline int Cast(SegQuery& q, HitRec& h) { return h.Fill(q.GetRay(), gCollision->Find(&q)); }

struct Desc { S32 f0; S32 useWorld; };
struct Actor { char p0[0x34]; Vec3f pos; Mtx33 rot; char p64[0x11c - 0x64]; GP(Actor) owner; };
struct Probe {
    GP(Desc) desc;
    HitRec hit;
    F32 time;
    S32 f4c, f50, f54;
    char p58[0x11c - 0x58];
    GP(Actor) owner;
    int World() const { int r = 1; if (desc->useWorld == 0) r = 0; return r; }
};
extern "C" {
extern Flags lbl_80405BC0;
struct Clock { F32 now; };
extern Clock lbl_803D5280[];
void fn_800DAA04(Probe*);
void fn_800DAA7C(Probe*);
}
// The nearer of two hits; a record with surface 0xff holds none.
static inline const HitRec& Nearer(const HitRec& a, const HitRec& b)
{
    if (a.surf == 0xff) return b;
    if (b.surf == 0xff) return a;
    if (!(a.t >= b.t)) return a;
    return b;
}
// Probe the surface around the owner: one segment of 16 units along the probe direction (world y, or the owner's y axis)
// and one the opposite way. Stores and returns the nearer hit.
extern "C" HitRec* fn_800DC4AC(Probe* p)
{
    p->time = lbl_803D5280[0].now;
    Vec3f pos = p->owner->pos;
    gCollision->pool.Rewind();
    Vec3f dir(0.0f, 16.0f, 0.0f);
    if (!p->World()) dir = dir * p->owner->rot;
    SegQuery q1;
    SegQuery q2;
    q1.ray.Set(pos, pos + dir);
    q2.ray.Set(pos, pos - dir);
    q1.f14 = lbl_80405BC0;
    q2.f14 = lbl_80405BC0;
    q1.GetRay().SetMode(0x10);
    q2.GetRay().SetMode(0x10);
    HitRec h1;
    HitRec h2;
    h1.Pos().y = -10000.0f;
    h1.surf = 0xff;
    h2.Pos().y = -10000.0f;
    h2.surf = 0xff;
    gCollision->pool.Rewind();
    int hit1 = 0, hit2 = 0;
    if (!p->f54) {
        fn_800DAA04(p);
        hit1 = Cast(q1, h1);
        hit2 = Cast(q2, h2);
        fn_800DAA7C(p);
    }
    if (h1.sub) h1.surf = 0xff;
    if (h2.sub) h2.surf = 0xff;
    p->hit = Nearer(h1, h2);
    q2.Destroy(2);
    q1.Destroy(2);
    return &p->hit;
}
