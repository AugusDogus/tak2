#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
#include "game/vtab.h"
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
#else
typedef unsigned SizeT;
#endif
struct Pool;
struct Mark;
// A block taken from the pool; its users have their vtable pointer at +0x10.
struct Chunk {
    GP(Pool) pool;
    S32 prev, self, end;
    bool IsFirst() const { return prev == -1; }
};
extern "C" Chunk* fn_80181434(Chunk* n, Pool* p);   // constructor of the marker node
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
    char* Top() { return base + top; }
    bool Fits(unsigned n) const { return (unsigned)(top + n) < (unsigned)limit; }
    bool IsLast(const Chunk* n) const { return n->end == top; }
    bool IsEmpty() const { return last == -1; }
    void* Alloc(unsigned n)
    {
        if (!Fits(n)) return 0;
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
        if (IsLast(n)) {
            last = n->prev;
            if (IsEmpty()) {
                top = 0;
            } else {
                Chunk* p = (Chunk*)(base + last);
                top = p->end;
                p->self = top;
            }
        } else {
            ((Chunk*)(base + n->self))->prev = n->prev;
            if (!n->IsFirst()) ((Chunk*)(base + n->prev))->self = n->self;
        }
    }
    void Rewind();
};
struct Node : Chunk { GP(void) vt; };
struct NodeV : Chunk { virtual void D(int); };   // destructor (2: destroy in place, 3: delete)
static inline void Dtor(Chunk* c, int f) { ((NodeV*)c)->D(f); }
static inline void Delete(Chunk* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free(n);
    } else
        Dtor(n, 3);
}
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
            Dtor(node, 2);
            p->Free(node);
            Clear();
        }
    }
    void Set(Pool* p)
    {
        Release();
        int off = p->top;
        Chunk* n = (Chunk*)p->Alloc(0x14);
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
// Growable array in the pool (grows at the pool's end) or on the heap.
extern "C" char lbl_803735D0[];
struct Targets : Node {
    S32 grow, count, cap;
    GP(S32) ids;
    Targets(Pool* a)
    {
        vt = lbl_803735D0;
        pool = a;
        cap = 0;
        count = 0;
        ids = (S32*)a->Top();
    }
    Targets(Pool* a, int g)
    {
        vt = lbl_803735D0;
        pool = a;
        cap = 0;
        count = 0;
        grow = g;
        ids = 0;
    }
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Pool* p) throw() { return p->Alloc(n); }
    void Clear() { count = 0; }
    char* Extend(int size)
    {
        Pool* p = pool;
        unsigned old = p->top;
        unsigned t = old + size;
        if (t >= (unsigned)p->limit) return 0;
        p->top = t;
        self = p->top;
        end = p->top;
        return p->base + old;
    }
    bool Resize(int n)
    {
        S32* nd = new S32[n];
        if (!nd) return false;
        for (int i = 0; i < cap; i++) nd[i] = ids[i];
        if (ids) operator delete[](ids);
        ids = nd;
        cap = n;
        return true;
    }
    bool ExtendBy(int extra)
    {
        if (!Extend(extra * sizeof(S32))) return false;
        cap += extra;
        return true;
    }
    S32* Alloc(int n)
    {
        int extra = n + count - cap;
        if (extra > 0) {
            if (!pool) {
                int add = grow;
                while (add < extra) add += grow;
                if (!Resize(cap + add)) return 0;
            } else {
                if (!ExtendBy(extra)) return 0;
            }
        }
        S32* d = ids + count;
        count += n;
        return d;
    }
    void Add(S32 v)
    {
        S32* e = Alloc(1);
        if (e) *e = v;
    }
};
static inline Targets* NewTargets(Pool* p) { if (p) return new (p) Targets(p); return new Targets(p, 5); }
// Owned list of targets, made on first use.
struct TargetList {
    GP(Targets) list;
    TargetList() { list = 0; }
    ~TargetList()
    {
        if (list) Delete(list);
        list = 0;
    }
    void Create(Pool* p)
    {
        if (!list) {
            list = NewTargets(p);
            if (list) list->Clear();
        }
    }
    void Add(S32 v) { if (list) list->Add(v); }
};
// Collision query classes: CStageEntity <- CQuery <- capsule query, segment query. Vtable pointers are plain members here.
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; } };
struct Prim;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 lbl_803C5CCC, lbl_803C5C9C;
extern Flags lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BF0;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char lbl_80381640[], lbl_8037FC10[], lbl_80373580[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
}
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24, f28;
    GP(void) f2c;
    GP(char) vt;
    StageEntity(const Id16& i) {
        vt = lbl_80381640;
        // word by word: a struct copy schedules the segment query's constructor differently
        id.w[0] = i.w[0];
        id.w[1] = i.w[1];
        id.w[2] = i.w[2];
        id.w[3] = i.w[3];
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
    GP(void) shape;
    Filter() { vt = lbl_80344E68; shape = 0; }
    void Set(void* s) { shape = s; }
};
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
    void SetList(Targets* l, int own)
    {
        if (owns) {
            mark.Release();
            if (targets) Delete(targets);
        }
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
            if (f34) {
                int n = targets->count;
                if (n > 1) {
                    f24 = 1;
                } else {
                    f24 = 0;
                    if (n == 1) f28 = targets->ids[0];
                    else f28 = 0;
                }
            }
        }
    }
};
struct Bits {
    U32 v;
    Bits() {}
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
};
// Capsule: two ends, radius, and pointers to its orientation and centre.
struct M33 {
    F32 m[9];
    M33& operator=(const M33& s)
    {
        m[0] = s.m[0]; m[1] = s.m[1]; m[2] = s.m[2];
        m[3] = s.m[3]; m[4] = s.m[4]; m[5] = s.m[5];
        m[6] = s.m[6]; m[7] = s.m[7]; m[8] = s.m[8];
        return *this;
    }
};
struct Capsule {
    S32 type;
    Vec3f a, b;
    F32 r;
    GP(M33) rot;
    GP(Vec3f) centre;
    M33 m;
    Vec3f c;
    Capsule() { type = 2; rot = &m; centre = &c; }
    void Set(const Capsule& o)
    {
        a = o.a;
        b = o.b;
        r = o.r;
        m = *o.rot;
        c = *o.centre;
    }
};
struct CapsuleQueryVt : Query {
    CapsuleQueryVt(const Id16& i) : Query(i) { vt = lbl_80373580; }
};
struct CapsuleQuery : CapsuleQueryVt {
    Capsule shape;
    void Destroy(int) asm("fn_801816FC");
    Capsule& GetShape() { return shape; }
    CapsuleQuery(const Id16& i = lbl_803C5CCC) : CapsuleQueryVt(i) {
        f34 = 1;
        f2c = &shape;
        filter.Set(&shape);
        SetTargets();
    }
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
    void Set(const Vec3f& s, const Vec3f& d) { start = s; dir = d; }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD8) | (k & lbl_80406FD8); }
};
struct SegQueryVt : Query {
    SegQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B70; }
};
struct SegQuery : SegQueryVt {
    Ray ray;
    void Destroy(int) asm("fn_8002E9AC");
    Ray& GetRay() { return ray; }
    SegQuery(const Id16& i = lbl_803C5C9C) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.Set(&ray);
        SetTargets();
    }
};
struct Result : Node {
    GP(char) hits;
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, Pool* p) throw() { return p->Alloc(n); }
    bool Empty() const { return hits == 0; }
    Result(Pool* p) { vt = lbl_80344E50; pool = p; hits = 0; }
};
static inline Result* NewResult(Pool* p) { if (p) return new (p) Result(p); return new Result(p); }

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
    TriHit* GetTri() { TriHit* r = &tri; if (!tri.tri) r = 0; return r; }
};
struct TypeId { U32 value, mask; };
struct SurfMap {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    virtual void S10();
    virtual int Find(const Vec3f& p, const Vec3f& dir, int);
};
struct Obj { U32 type; char p4[0x98 - 4]; GP(SurfMap) surfaces; char p9c[0x898 - 0x9c]; S32 state; };
extern "C" TypeId lbl_803C5C6C[], lbl_803C5CFC[], lbl_803C5E8C[];
extern "C" void fn_8022B108(Prim*, Vec3f*, Vec3f*);   // contact point and normal of a type 3 primitive
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
struct Touch { char p0[0x1c]; GP(Prim) prim; char p20[8]; GP(Touch) next; bool Is(const Prim* p) const { return prim == p; } };
struct Hit { char p0[0x18]; GP(Obj) obj; GP(Touch) touches; char p20[8]; GP(Hit) next; };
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
    Vec3f& Col() { return col; }
    Vec3f& Nrm() { return nrm; }
    static Hit* FindOwner(Result* n, const Ray& r) {
        for (Hit* x = (Hit*)(void*)n->hits; x; x = x->next)
            for (Touch* y = x->touches; y; y = y->next)
                if (y->Is(r.prim)) return x;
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
                ZeroVec(Col());
                shade = 0.0f;
                hasCol = 0;
            }
            break;
        }
        case 1:
            pos = p->pos1;
            nrm = p->nrm1;
            if (IsType(obj, lbl_803C5C6C)) {
                Surface* s = p->surface;
                sub = 0;
                mat = s->mat;
                surf = s->surf;
            } else if (IsType(obj, lbl_803C5CFC)) {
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
extern GP(Engine) lbl_80405750;
void fn_8021D378(Engine*, Result*, Pool*, Query*);
}
struct Engine {
    S32 f0;
    Pool pool;
    Result* Find(Query* q)
    {
        Pool* p = &pool;
        Result* n = NewResult(p);
        if (!n) return 0;
        fn_8021D378(this, n, p, q);
        if (n->Empty()) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
static inline int Cast(SegQuery& q, HitRec& h) { return h.Fill(q.GetRay(), lbl_80405750->Find(&q)); }
static inline int Normalize(Vec3f& v)
{
    float l = v.Length();
    if (IsZero(l, 1.0f)) return 0;
    v *= 1.0f / l;
    return 1;
}
static inline Vec3f Copy(const Vec3f& v) { return Vec3f(v.x, v.y, v.z); }
struct Box {
    char p0[8];
    Vec3f lo, hi;
    const Vec3f& Lo() const { return lo; }
    const Vec3f& Hi() const { return hi; }
};
struct Owner {
    S32 type;
    char p4[0x44 - 4];
    Flags layers;
    char p48[4];
    GP(Box) box;
};
struct Ring {
    GP(S32) data;
    S32 count;
    S32& operator[](int k) { return data[k]; }
    int Wrap(int k) const
    {
        int n = count;
        while (k < 0) k += n;
        while (k >= n) k -= n;
        return k;
    }
    S32& At(int k)
    {
        k = Wrap(k);
        return (*this)[k];
    }
};
struct RingRef {
    GP(Ring) r;
    int Count() const { return r->count; }
    S32& Get(int k) const { return r->At(k); }
};
struct Segment { Vec3f a, b; };
struct Feeler {
    GP(Owner) owner;
    char p4[0x54 - 4];
    S32 active;
    Vec3f p58, p64, p70, p7c;
    Capsule shape;
    const Capsule& GetShape() const { return shape; }
};

// Capsule contact test for o (o->active enabled): ignoring `ignore` and the objects in the ring
// *others, first an overlap query with the capsule shape; without a hit, segment casts towards the far
// end of the capsule axis from its middle, from p64 and from p7c, filling `out`. A hit on an
// actor of type lbl_803C5E8C in state 2 or 4 does not count (unless the owner's type is 0x54); on a hit
// the normal becomes the unit capsule axis (p64 - p7c) when that is not zero.
extern "C" int fn_80074D00(Feeler* o, S32 ignore, HitRec* out, RingRef* others)
{
    TargetList list;
    if (o->active) {
        lbl_80405750->pool.Rewind();
        CapsuleQuery q;
        q.GetShape().Set(o->shape);
        q.f14 = lbl_80405BF0;
        q.f1c = o->owner->layers;
        list.Create(&lbl_80405750->pool);
        list.Add(ignore);
        for (int i = 0; i < others->Count(); i++) list.Add(others->Get(i));
        q.SetList(list.list, 0);
        Result* r = lbl_80405750->Find(&q);
        int hit = 0;
        if (r) {
            out->owner = (Hit*)(void*)r->hits;
            if (out->owner) hit = 1;
        }
        if (hit) {
            out->sub = out->obj = out->owner->obj;
            Prim* p = out->owner->touches->prim;
            if (p->type == 3) {
                fn_8022B108(p, &out->pos, &out->nrm);
            } else {
                out->pos = *o->GetShape().centre;
                out->nrm.Set(0.0f, 1.0f, 0.0f);
            }
        }
        if (!hit) {
            Segment seg;
            seg.a = (o->p58 + o->p70) * 0.5f;
            seg.b = (o->p64 + o->p7c) * 0.5f;
            Vec3f d = seg.b - seg.a;
            Vec3f size = Copy(o->owner->box->Hi()) - Copy(o->owner->box->Lo());
            float len = size.Length();
            Normalize(d);
            d *= len;
            seg.b = seg.a + d;
            SegQuery s;
            s.f1c = o->owner->layers;
            s.SetList(list.list, 0);
            s.GetRay().SetKind(lbl_80406FC4);
            s.GetRay().Set(seg.a, seg.b - seg.a);
            hit = Cast(s, *out);
            if (!hit) {
                seg.a = o->p64;
                s.GetRay().Set(seg.a, seg.b - seg.a);
                hit = Cast(s, *out);
                if (!hit) {
                    seg.a = o->p7c;
                    s.GetRay().Set(seg.a, seg.b - seg.a);
                    hit = Cast(s, *out);
                }
            }
            s.Destroy(2);
        }
        if (hit) {
            if (o->owner->type != 0x54 && IsType(out->sub, lbl_803C5E8C)) {
                int st = out->sub->state;
                if (st == 4 || st == 2) hit = 0;
            }
        }
        if (hit) {
            Vec3f d = o->p64 - o->p7c;
            if (Normalize(d) == 1) out->nrm = d;
        }
        q.Destroy(2);
        return hit;
    }
    return 0;
}
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x92870000=0x2055,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x92820014=3,0x92870898=1 PPC_AFTER=fn_8021D378#1:a2+0x14=0x92800000 PPC_SEEDSTUB=1 
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x92870000=0x2055,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x92820014=1,0x92870898=4 PPC_AFTER=fn_8021D378#1:a2+0x14=0x92800000 PPC_SEEDSTUB=1 
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x92870000=0x2055,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x92820014=1,0x92870898=2,0x92a00000=0x54 PPC_AFTER=fn_8021D378#1:a2+0x14=0x92800000 PPC_SEEDSTUB=1 
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x92870000=0x2055,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x92820014=0,0x92870898=1 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0x92840000;fn_8021D378#2:a4+0x88=0x92820000 PPC_SEEDSTUB=1 
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x92870000=0x2055,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x92820014=1,0x92870898=1 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0x92840000;fn_8021D378#3:a4+0x88=0x92820000 PPC_SEEDSTUB=1 
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x92870000=0x2055,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x92820014=2,0x92870898=1 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0;fn_8021D378#4:a2+0x14=0x92840000;fn_8021D378#4:a4+0x88=0x92820000 PPC_SEEDSTUB=1 
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x92870000=0x2055,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x92820014=3,0x92870898=1 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0;fn_8021D378#4:a2+0x14=0x92840000;fn_8021D378#4:a4+0x88=0x92820000 PPC_SEEDSTUB=1 
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x92870000=0x2055,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x92820014=0 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0;fn_8021D378#4:a2+0x14=0 PPC_SEEDSTUB=1 
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x92870000=0x2055,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x92600018=0x30 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x92870000=0x2055,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x92600018=0x10 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0x54=0
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=0,0x92860020=0x01020305,0x9286001c=1,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0x92840000;fn_8021D378#2:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=0,0x92860020=0,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0x92840000;fn_8021D378#2:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x3055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0x92840000;fn_8021D378#2:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x4055,0x92870098=0 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0x92840000;fn_8021D378#2:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x4055,0x92870098=0x92890000 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0x92840000;fn_8021D378#2:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0x92840000;fn_8021D378#2:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=4,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0x92840000;fn_8021D378#2:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=7,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0x92840000;fn_8021D378#2:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=0,0x92860020=0x01020305,0x9286001c=1,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0x92840000;fn_8021D378#3:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=0,0x92860020=0,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0x92840000;fn_8021D378#3:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x3055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0x92840000;fn_8021D378#3:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x4055,0x92870098=0 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0x92840000;fn_8021D378#3:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x4055,0x92870098=0x92890000 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0x92840000;fn_8021D378#3:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0x92840000;fn_8021D378#3:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=4,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0x92840000;fn_8021D378#3:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=7,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0x92840000;fn_8021D378#3:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=0,0x92860020=0x01020305,0x9286001c=1,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0;fn_8021D378#4:a2+0x14=0x92840000;fn_8021D378#4:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=0,0x92860020=0,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0;fn_8021D378#4:a2+0x14=0x92840000;fn_8021D378#4:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x3055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0;fn_8021D378#4:a2+0x14=0x92840000;fn_8021D378#4:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x4055,0x92870098=0 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0;fn_8021D378#4:a2+0x14=0x92840000;fn_8021D378#4:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x4055,0x92870098=0x92890000 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0;fn_8021D378#4:a2+0x14=0x92840000;fn_8021D378#4:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=1,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0;fn_8021D378#4:a2+0x14=0x92840000;fn_8021D378#4:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=4,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0;fn_8021D378#4:a2+0x14=0x92840000;fn_8021D378#4:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
// ppcdiff-run: PPC_POKE=a1+0x54=1,0x80405750=0x92600000,0x92600004=0x92700000,0x92600010=0,0x92600018=0x1000,a4+0=0x92900000,0x92900004=2,0x92900000=0x92910000,0x92800018=0x92870000,0x9280001c=0x92810000,0x9281001c=0x92820000,0x9284001c=0x92850000,0x92840028=0,0x9285001c=0x92820000,0x92850028=0,0x92840018=0x92870000,0x803C5E8C=0x2000,0x803C5E90=0xff00,0x803C5C6C=0x3000,0x803C5C70=0xff00,0x803C5CFC=0x4000,0x803C5D00=0xff00,a1+0=0x92a00000,0x92a00000=0x55,0x92a0004c=0x92a10000,0x92820034=1,0x92820038=0x92860000,0x9282001c=0x92880000,0x92870898=1,0x92820014=7,0x92870000=0x2055 PPC_AFTER=fn_8021D378#1:a2+0x14=0;fn_8021D378#2:a2+0x14=0;fn_8021D378#3:a2+0x14=0;fn_8021D378#4:a2+0x14=0x92840000;fn_8021D378#4:a4+0x88=0x92820000 PPC_SEEDSTUB=1 PPC_VRET=3
