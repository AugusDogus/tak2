#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
typedef unsigned SizeT;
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
extern Flags kLayerNone, kLayerAll, kLayer20000000, lbl_80405BD8, lbl_80405BDC;
extern const U32 lbl_80406FAC, lbl_80406FB4, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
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
struct Attach { char p0[0x20]; GP(Mtx33) rot; GP(Vec3f) pos; };
struct Model {
    char p0[0x104];
    U32 flags;
};
struct Box {
    S32 type;
    Vec3f lo, hi;
    F32 radius;
};
struct ObjBase {
    U32 type;
    char p4[0xc];
    Flags layers;                   // 0x10
    char p14[0x30 - 0x14];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS1(f) virtual const Vec3f* GetScale();              // slot 41
    VS5(g) virtual void Landed(Obj* who); virtual void V48(); virtual void Left(Obj* who);  // slots 47, 49
    VS4(h) virtual int IsFlying();                                                          // slot 54
};
struct Obj : ObjBase {
    Vec3f pos;                      // 0x34
    Mtx33 rot;                      // 0x40
    Vec3f vel;                      // 0x64
    char p70[0x80 - 0x70];
    GP(Model) model;                // 0x80
    char p84[0x98 - 0x84];
    GP(SurfMap) surfaces;           // 0x98
    char p9c[0x138 - 0x9c];
    Box box;                        // 0x138
    char p158[0x200 - 0x158];
    S32 f200;
    char p204[0x250 - 0x204];
    S32 f250;
    char p254[0x260 - 0x254];
    S32 f260;
    char p264[0x270 - 0x264];
    S32 f270;
    char p274[0x27c - 0x274];
    Vec3f world;                    // 0x27c
    Vec3f local;                    // 0x288
    char p294[0x3b8 - 0x294];
    S32 f3b8;
    char p3bc[0x49c - 0x3bc];
    S32 f49c;
    char p4a0[0x4b0 - 0x4a0];
    S32 f4b0;
    char p4b4[0x4c0 - 0x4b4];
    Vec3f oldPos;                   // 0x4c0
    char p4cc[0x500 - 0x4cc];
    S32 grounded;                   // 0x500
    S32 f504, f508, f50c;
    char p510[0x524 - 0x510];
    F32 groundY;                    // 0x524
    F32 f528;
    S32 surface;                    // 0x52c
    F32 f530, f534;
    S32 f538;
    char p53c[0x57c - 0x53c];
    S32 f57c;
    char p580[0x588 - 0x580];
    GP(void) f588;
    char p58c[0x594 - 0x58c];
    GP(Attach) mount;               // 0x594
    Vec3f mountPos;                 // 0x598
    Box* Shape() { return &box; }
    void SetGrounded(int on) { 
        grounded = on;
        if (on) model->flags |= 0x10000000;
        else model->flags &= ~0x10000000;
    }
    void UpdateWorld() { if (!f270) world = local * rot + pos; }
    void SetHeight(float y) { SetY(pos, y); UpdateWorld(); }
};
extern "C" TypeId kClass_40000000[], kClass_Protagonist[], kClass_Simple[];
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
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
static inline int Cast(QueryXZ& q, HitRec& h) { return h.Fill(q.GetRay(), gCollision->Find(&q)); }

extern "C" {
extern char lbl_803736A8[], lbl_80344EA0[];      // vtables of the box pair query and of its base
extern F32 lbl_803D5278[];
extern Flags lbl_80405BD4;
void fn_80209BA4(Obj*);
int fn_8020C440(Obj*);
Targets* fn_8021E48C(Obj*, void*, int, ...);
void fn_8020B2D8(Obj*, Vec3f*, Vec3f*, int, Obj*);
float fn_801F8BC0(Obj*, int, int);
Obj* fn_80250C08(Obj*);
int fn_80250BD4(Obj*, Obj*);
}
// Overlap query of two oriented boxes.
struct Pair {
    GP(Pool) pool; S32 link[3]; GP(char) vt; S32 kind; GP(Box) a; GP(Box) b;
    Pair(Pool* p, char* v, const int& k, Box* x, Box* y) { pool = p; kind = k; vt = v; a = x; b = y; }
    ~Pair() { vt = lbl_80344EA0; }
};
extern "C" int fn_8022961C(Pair*);
struct Pair3 : Pair {
    U32 flags; S32 hit; Vec3f pts[48]; char pad[0x3e0 - 0x28 - 48 * 12];
    Pair3(Box* x, Box* y) : Pair(0, lbl_803736A8, 3, x, y) { flags = 0; }
};
struct M44 {
    F32 m[16];
    void Set(const Mtx33& r, const Vec3f& p)
    {
        m[0] = r.m[0]; m[1] = r.m[1]; m[2] = r.m[2]; m[3] = 0.0f;
        m[4] = r.m[3]; m[5] = r.m[4]; m[6] = r.m[5]; m[7] = 0.0f;
        m[8] = r.m[6]; m[9] = r.m[7]; m[10] = r.m[8]; m[11] = 0.0f;
        m[12] = p.x; m[13] = p.y; m[14] = p.z; m[15] = 1.0f;
    }
};
static inline Vec3f operator*(const Vec3f& v, const M44& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
static inline int Has(const Flags& a, const Flags& b) { int r = 1; if (!(a.v & b.v)) r = 0; return r; }
// Keeps a walking character glued to the ground: ray down from the foot probe, accept the hit if the slope is gentle, snap the
// height, track the ground contact flag, notify the touched object, and handle the mounted and forced states.
extern "C" void fn_801E5EE8(Obj* o)
{
    if (!o->f250) return;
    if (o->f57c) {
        fn_80209BA4(o);
        return;
    }
    int prev = o->grounded;
    if (o->f4b0) {
        o->SetGrounded(o->f49c);
        o->vel.y = 0.0f;
    } else {
        int off = 0;
        if (o->IsFlying() || fn_8020C440(o) || o->f3b8) off = 1;
        Attach* mount;
        if (off) {
            o->SetGrounded(0);
            o->pos.y = o->oldPos.y;
        } else if ((mount = o->mount) != 0) {
            M44 m;
            m.Set(*mount->rot, *mount->pos);
            o->pos = o->mountPos * m;
            o->SetGrounded(1);
        } else {
            float h = (o->box.lo.y + o->box.hi.y) * 0.5f + Y(o->local);
            if (!(o->GetScale()->y >= o->f534 * 0.1f)) h -= o->GetScale()->y * lbl_803D5278[0];
            gCollision->pool.Rewind();
            PORT_TEMP0(QueryXZ, q);         // handed to guest code by address
            q.SetTargetList(fn_8021E48C(o, o->f588, 0), 0);
            q.f1c = lbl_80405BD8;
            q.Above(o->pos, h);
            PORT_TEMP0(HitRec, hit);
            int ok = Cast(q, hit);
            if (ok && !(hit.nrm.y >= 0.17f)) ok = 0;
            if (o->f538 && !(o->vel.y <= 0.0f)) ok = 0;
            if (!ok) {
                o->SetGrounded(0);
                o->groundY = -100000.0f;
            } else {
                float y = hit.pos.y;
                if (o->grounded && y == o->groundY && !(o->vel.y > 0.0f) && !(Y(o->pos) <= o->groundY)) {
                    o->SetHeight(o->oldPos.y);
                } else if (!(Y(o->pos) - 0.049999997f > y)) {
                    o->groundY = y;
                    if (!(Y(o->pos) >= y) && !(hit.sub && Has(hit.sub->layers, lbl_80405BD4))) o->SetHeight(hit.pos.y);
                    if (!(o->vel.y > 0.0f)) {
                        if (!o->grounded) {
                            o->SetGrounded(1);
                            if (!o->f260) fn_8020B2D8(o, &hit.pos, &hit.nrm, hit.surf, hit.sub);
                        }
                    } else {
                        o->SetGrounded(0);
                    }
                } else {
                    o->groundY = y;
                    o->SetGrounded(0);
                }
            }
            if (!o->grounded && o->f504 && !(Y(o->pos) - o->groundY <= o->f528)) {
                o->pos = o->oldPos;
                o->SetGrounded(prev);
            }
            if (o->f50c) {
                o->pos = o->oldPos;
                o->SetGrounded(prev);
            }
            if (o->grounded) {
                o->vel.y = 0.0f;
                if (ok) {
                    int surf = hit.surf;
                    if (surf != o->surface) {
                        o->surface = surf;
                        o->f530 = fn_801F8BC0(o, o->f200, surf);
                    }
                }
            }
            Obj* other = fn_80250C08(o);
            if (other) {
                float keep = Y(o->world);
                SetY(o->world, Y(o->pos));
                PORT_TEMP(Pair3, p)(&o->box, other->Shape());
                int r = fn_8022961C(&p);
                SetY(o->world, keep);
                if (r != 1) {
                    if (IsType(other, kClass_Simple)) other->Left(o);
                    fn_80250BD4(o, 0);
                }
            } else if (ok && o->grounded && hit.sub) {
                fn_80250BD4(o, hit.sub);
                if (IsType(hit.sub, kClass_Simple)) hit.sub->Landed(o);
            }
            q.Destroy(2);
        }
    }
    fn_80209BA4(o);
}
