#include "port/types.h"
// BEGIN-RUNS
// END-RUNS
#include "math/vec.h"
#include "game/vtab.h"
#ifdef TAK2_HOST
typedef __SIZE_TYPE__ SizeT;
#else
typedef unsigned SizeT;
#endif
struct NodePool;
struct PoolMark;
struct PoolNode {
    GP(NodePool) pool;
    S32 prev;
    S32 self;
    S32 end;
    PoolNode() {}
    virtual ~PoolNode();
};
extern "C" PoolNode* fn_80181434(PoolNode* n, NodePool* p);   // constructor of the marker node
struct NodePool {
    GP(char) base;
    S32 f4;
    U32 size;
    S32 top;
    S32 last;
    U32 limit;
    char pad[0x30 - 0x18];
    GP(PoolMark) marks;
    char* Alloc(int n)
    {
        int off = top;
        if ((unsigned)(off + n) >= limit) return 0;
        PoolNode* p = (PoolNode*)(base + off);
        p->prev = last;
        last = top;
        top = last + n;
        p->self = top;
        p->end = top;
        return (char*)p;
    }
    void Free(PoolNode* n)
    {
        if (n->end == top) {
            last = n->prev;
            if (last == -1) {
                top = 0;
            } else {
                PoolNode* p = (PoolNode*)(base + last);
                top = p->end;
                p->self = top;
            }
        } else {
            ((PoolNode*)(base + n->self))->prev = n->prev;
            if (n->prev != -1) ((PoolNode*)(base + n->prev))->self = n->self;
        }
    }
    void Rewind();
};
struct PoolMark {
    GP(PoolNode) node;
    GP(PoolMark) prev;
    GP(PoolMark) next;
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
    PoolMark() { Clear(); }
    void Release()
    {
        if (node) {
            NodePool* p = node->pool;
            if (this == p->marks) p->marks = prev;
            prev->next = next;
            if (next) next->prev = prev;
            node->~PoolNode();
            p->Free(node);
            Clear();
        }
    }
    void Set(NodePool* p)
    {
        Release();
        int off = p->top;
        PoolNode* n = (PoolNode*)p->Alloc(sizeof(PoolNode));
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
inline void NodePool::Rewind()
{
    top = marks->top;
    last = marks->last;
    limit = size;
}
// Collision query classes: CStageEntity <- CQuery <- segment and box queries. Vtable pointers are plain members here.
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; } };
struct Prim;
struct Ray;
struct Obj;
struct Actor;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 kClass_64000000, lbl_803C5CBC;
extern Flags kLayerNone, kLayerAll, kLayer20000000, kLayer10000000;
extern const U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80368728[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
}
struct StageEntity {
    Id16 id;
    Flags f10, f14, f18, f1c, f20;
    S32 f24;
    GP(Actor) f28;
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
struct Targets : PoolNode { S32 f14, count, f1c; GP(GP(Actor)) ids; };
extern "C" {
extern GP(NodePool) gCollisionInner;                       // pool of the target lists
Targets* fn_8021E898(NodePool* p, ...);                 // list of the objects in the arguments
}
static inline void Drop(Targets* t)
{
    if (t) {
        if (t->pool) {
            t->~Targets();
            t->pool->Free(t);
        } else
            delete t;
    }
}
struct Query;
struct QueryVt : StageEntity {
    QueryVt(const Id16& i) : StageEntity(i) { vt = CQuery__vtable; }
};
struct Query : QueryVt {
    S32 f34;
    Filter filter;
    GP(Targets) targets;
    S32 owns;
    PoolMark mark;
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
    // Leaves one object out of the query.
    void Exclude(Actor* o)
    {
        if (owns) {
            mark.Release();
            Drop(targets);
        }
        if (f34) {
            f28 = o;
            f24 = 0;
        }
        if (!o) {
            targets = 0;
            owns = 0;
        } else {
            targets = fn_8021E898(gCollisionInner, o, 0);
            owns = 1;
            mark.Set(gCollisionInner);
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
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
};
// Vtables: lbl_80384B70 segment query, lbl_80368728 box query.
struct SegQueryVt : Query {
    SegQueryVt(const Id16& i) : Query(i) { vt = lbl_80384B70; }
};
struct SegQuery : SegQueryVt {
    Ray ray;
    void Destroy(int) asm("CastQuery_dtor_a");
    Ray& GetRay() { return ray; }
    SegQuery(const Id16& i = kClass_64000000) : SegQueryVt(i) {
        f24 = 0;
        f34 = 1;
        f2c = &ray;
        filter.SetRay(&ray);
        SetTargets();
    }
};
struct BoxShape {
    S32 type;
    Vec3f lo, hi;
    Vec3f a;
    S32 f28;
    Vec3f b;
    S32 f38;
    BoxShape() { type = 3; }
    Vec3f& Lo() { return lo; }
    Vec3f& Hi() { return hi; }
    void Set(const Vec3f& l, const Vec3f& h) { Lo() = l; Hi() = h; }
};
struct BoxQueryVt : Query {
    BoxQueryVt(const Id16& i) : Query(i) { vt = lbl_80368728; }
};
struct BoxQuery : BoxQueryVt {
    BoxShape shape;
    void Destroy(int) asm("fn_80183B80");
    BoxQuery(const Id16& i = lbl_803C5CBC) : BoxQueryVt(i) {
        f34 = 1;
        f2c = &shape;
        filter.SetRay((Ray*)(void*)&shape);
        SetTargets();
    }
};
struct Result {
    GP(NodePool) pool;
    S32 prev, self, end;
    GP(void) vt;
    GP(char) hits;
    void* operator new(SizeT n) { return ::operator new(n); }
    void* operator new(SizeT n, NodePool* p) throw() { return p->Alloc(n); }
    Result(NodePool* p) { vt = lbl_80344E50; pool = p; hits = 0; }
};
static inline Result* NewResult(NodePool* p) { if (p) return new (p) Result(p); return new Result(p); }
static inline void Dtor(Result* n, int f) { PORT_FNAT(void, (void*, int), n->vt, 0xc)((char*)n + PORT_F(S16, n->vt, 8), f); }
static inline void Delete(Result* n)
{
    if (n->pool) {
        Dtor(n, 2);
        n->pool->Free((PoolNode*)(void*)n);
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
    TriHit* GetTri() { TriHit* r = &tri; if (!tri.tri) r = 0; return r; }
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
struct BodyRef { GP(void) body; char p4[0x10]; GP(BodyRef) next; };
struct ObjList {
    GP(BodyRef) head;
    GP(void) alloc;
    GP(char) vt;
    ObjList(void* a) { Init(a); }
    void* Init(void* a) asm("fn_8023DE0C");
    int Add(Obj* o) asm("fn_8023DEF8");
    void Destroy(int) asm("fn_8023DE2C");
};
struct Engine;
extern "C" {
extern GP(Engine) gCollision;
extern GP(void) gActorMgr;
void CCollisionMgr_Cast(Engine*, Result*, NodePool*, Query*);
void fn_8021D828(Engine*, Result*, NodePool*, Query*, ObjList*, BodyRef*);
}
struct Engine {
    S32 f0;
    NodePool pool;
    Result* Find(Query* q)
    {
        NodePool* p = &pool;
        Result* n = NewResult(p);
        if (!n) return 0;
        CCollisionMgr_Cast(this, n, p, q);
        if (!n->hits) {
            Delete(n);
            n = 0;
        }
        return n;
    }
    // Casts against the objects of a list too.
    Result* Find(Query* q, ObjList* l)
    {
        NodePool* p = &pool;
        Result* n = NewResult(p);
        if (!n) return 0;
        fn_8021D828(this, n, p, q, l, l->head);
        if (!n->hits) {
            Delete(n);
            n = 0;
        }
        return n;
    }
};
extern "C" {
float sinf(float);    // sinf
float cosf(float);    // cosf
extern F32 lbl_80406F88;     // degrees to radians
}
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void SetRotY(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
inline M33 operator*(const M33& a, const M33& r) {
    M33 t;
    t.m[0] = a.m[0] * r.m[0] + a.m[1] * r.m[3] + a.m[2] * r.m[6];
    t.m[1] = a.m[0] * r.m[1] + a.m[1] * r.m[4] + a.m[2] * r.m[7];
    t.m[2] = a.m[0] * r.m[2] + a.m[1] * r.m[5] + a.m[2] * r.m[8];
    t.m[3] = a.m[3] * r.m[0] + a.m[4] * r.m[3] + a.m[5] * r.m[6];
    t.m[4] = a.m[3] * r.m[1] + a.m[4] * r.m[4] + a.m[5] * r.m[7];
    t.m[5] = a.m[3] * r.m[2] + a.m[4] * r.m[5] + a.m[5] * r.m[8];
    t.m[6] = a.m[6] * r.m[0] + a.m[7] * r.m[3] + a.m[8] * r.m[6];
    t.m[7] = a.m[6] * r.m[1] + a.m[7] * r.m[4] + a.m[8] * r.m[7];
    t.m[8] = a.m[6] * r.m[2] + a.m[7] * r.m[5] + a.m[8] * r.m[8];
    return t;
}
inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct Corner3 { S32 a, b, c; };
struct Edge2 { S32 a, b; };
extern "C" {
extern Corner3 lbl_803A80A4[];    // component indices of the 8 corners
extern Edge2 lbl_803A8104[];      // corner pairs of the 12 edges
}
struct Actor;
inline F32* El(Vec3f& v) { return (F32*)&v; }
inline void SetEl(Vec3f& v, float a, float b, float c) { El(v)[0] = a; El(v)[1] = b; El(v)[2] = c; }
struct Box {
    Vec3f lo, hi;
    Vec3f& Hi() { return hi; }
    Vec3f Corner(int i) const
    {
        const F32* v = (const F32*)this;
        Vec3f r;
        SetEl(r, v[lbl_803A80A4[i].a], v[lbl_803A80A4[i].b], v[lbl_803A80A4[i].c]);
        return r;
    }
};
struct Model { char p0[4]; Box box; };
struct Collider { VS8(a) VS6(b) virtual Model* GetModel(); };
struct SurfList {
    GP(S32) data;
    S32 count;
    int Count() const { return count; }
    const S32& operator[](int i) const { return data[i]; }
};
struct Actor {
    char p0[0x34];
    Vec3f pos;
    M33 rot;
    char p64[0x190 - 0x64];
    GP(void) colVt;
    char p194[0x288 - 0x194];
    Vec3f offset;
    char p294[0x5a4 - 0x294];
    SurfList soft;
    Vec3f& Offset() { return offset; }
    Vec3f& Pos() { return pos; }
    M33& Rot() { return rot; }
    Collider* Col() { return (Collider*)((char*)this + 0x190); }
};
struct Segment {
    Vec3f a, b;
};
struct SurfHit { Vec3f pos, normal; S32 surf, pad; };
extern "C" {
extern GP(char) gWater;
extern GP(char) gSplashes;
int fn_802DD678(char*, const Segment*, SurfHit*, int);   // out a3=9
int fn_802FC184(char*, const Segment*, SurfHit*, int);   // out a3=9
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetSeg(Ray& r, const Segment& s) { r.Start() = s.a; r.Dir() = s.b - s.a; }
static inline void SetXZ(Vec3f& v, float x, float z) { v.x = x; v.z = z; }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Z(const Vec3f& v) { return v.z; }
// One wall probe along W's forward axis; when it is free, a second one straight down from its end. The bit is set
// for a wall, for a missing floor, for a floor below a liquid surface and for a floor of a listed surface type.
#define PROBE(bit, MARK) \
    end = W.Fwd(); \
    end = P + end * rad; \
    seg.a = P; \
    seg.b = end; \
    SetSeg(q.GetRay(), seg); \
    q.f1c = *mask; \
    hit = h.Fill(q.GetRay(), gCollision->Find(&q, &list)); \
    if (!hit) { \
        seg.a = end; \
        end.y -= drop; \
        seg.b = end; \
        SetSeg(q.GetRay(), seg); \
        q.f1c = kLayerNone; \
        hit = h.Fill(q.GetRay(), gCollision->Find(&q, &list)); \
        if (!hit) { \
            found MARK bit; \
        } else { \
            SurfHit w; \
            if (fn_802DD678(gWater, &seg, &w, 0) || fn_802FC184(gSplashes, &seg, &w, 0) != -1) { \
                if (!(h.pos.y >= w.pos.y)) found = bit; \
            } else { \
                for (int i = 0; i < self->soft.Count(); i++) \
                    if (h.surf == self->soft[i]) { found = bit; break; } \
            } \
        } \
    } else { \
        found MARK bit; \
    }
// Wall and ledge probe around an actor: five probes from -60 to +60 degrees (bits 0 to 4), then the ground below two
// corners of its box (bits 5 and 6, set when there is none). Returns the bit mask.
extern "C" int fn_801EA1A8(Actor* self, Flags* mask, float rad, float drop)
{
    M33 W, K;
    Vec3f P, c1, c2, end;
    Segment seg;
    Model* m;
    int found = 0;
    int hit;
    gCollision->pool.Rewind();
    HitRec h;
    SegQuery q;
    q.ray.flags.Set(lbl_80406FC4, lbl_80406FD8);
    q.Exclude(self);
    m = self->Col()->GetModel();
    SetY(P, 0.0f);
    SetXZ(P, X(self->offset), Z(self->offset) + Z(m->box.hi));
    P = P * self->rot + self->pos;
    P.y = self->Offset().y - m->box.Hi().y * 0.5f + self->Pos().y;
    ObjList list(gActorMgr);
    BoxQuery bq;
    bq.shape.a.Set(rad, rad, rad);
    bq.shape.b.Set(rad, rad + drop, rad);
    bq.shape.Set(Vec3f(P.x - rad, P.y - (rad + drop), P.z - rad), Vec3f(P.x + rad, P.y + rad, P.z + rad));
    bq.f14 = kLayer10000000;
    Result* r = gCollision->Find(&bq);
    if (r)
        for (Hit* x = (Hit*)(void*)r->hits; x; x = x->next) list.Add(x->obj);
    gCollision->pool.Rewind();
    K.SetIdentity();
    K.SetRotY(lbl_80406F88 * -60.0f);
    W = self->Rot() * K;
    PROBE(1, =)
    K.SetRotY(lbl_80406F88 * 30.0f);
    W = W * K;
    PROBE(2, |=)
    W = W * K;
    PROBE(4, |=)
    W = W * K;
    PROBE(8, |=)
    W = W * K;
    PROBE(16, |=)
    int i0 = lbl_803A8104[2].a, i1 = lbl_803A8104[2].b;
    c2 = m->box.Corner(i0);
    c1 = m->box.Corner(i1);
    c2 = c2 * self->rot + self->pos;
    c1 = c1 * self->rot + self->pos;
    c1.y = c2.y = self->Offset().y - m->box.Hi().y + self->Pos().y;
    seg.a = c2;
    c2.y -= drop;
    seg.b = c2;
    SetSeg(q.GetRay(), seg);
    q.f1c = kLayerNone;
    hit = h.Fill(q.GetRay(), gCollision->Find(&q, &list));
    if (!hit) found |= 0x20;
    seg.a = c1;
    c1.y -= drop;
    seg.b = c1;
    SetSeg(q.GetRay(), seg);
    hit = h.Fill(q.GetRay(), gCollision->Find(&q, &list));
    if (!hit) found |= 0x40;
    bq.Destroy(2);
    list.Destroy(2);
    q.Destroy(2);
    return found;
}
