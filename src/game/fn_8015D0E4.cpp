#include "port/types.h"
#include "math/vec.h"
// Vertical ray query on the stack, cast against the collision world, hit record fill.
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
struct Id16 { S32 w[4]; };
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {}
    Flags& operator=(const Flags& o) { v = o.v; return *this; }
    void operator|=(const Flags& o) { v |= o.v; } };
struct Prim;
struct Ray;
static inline void ZeroVec(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
extern "C" {
extern Id16 kClass_68000000, kClass_64000000;
extern Flags kLayerNone, kLayerAll, kLayer20000000, kLayerC0000000;
extern const U32 lbl_80406FAC, lbl_80406FB4, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4, lbl_80406FCC, lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B20[], lbl_80384B70[], lbl_80344E68[], lbl_80344E50[];
extern F32 lbl_80405900, lbl_80405908;
}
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
    Bits() {}
    void Set(U32 x, U32 mask) { v = (v & ~mask) | (x & mask); }
    static U32 Mix(U32 f, U32 x, U32 mask) { return (f & ~mask) | (x & mask); }
    void Set3(U32 f, U32 a, U32 b, U32 c) {
        f = Mix(f, a, lbl_80406FD4);
        f = Mix(f, b, lbl_80406FD0);
        f = Mix(f, c, lbl_80406FD8);
        v = f;
    }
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
    void Init(U32 c, float a, float b) {
        t1 = b;
        flags.v = (flags.v & ~lbl_80406FD4) | (lbl_80406FBC & lbl_80406FD4);
        flags.v = (flags.v & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
        flags.v = (flags.v & ~lbl_80406FD8) | (c & lbl_80406FD8);
        t0 = a;
    }
    void SetKind(U32 k) { flags.v = (flags.v & ~lbl_80406FD4) | (k & lbl_80406FD4); }
    int Any() { int r = 1; if (!prim) r = 0; return r; }
    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
};
struct QueryXZVt : Query {
    QueryXZVt(const Id16& i) : Query(i) { vt = lbl_80384B20; }
};
struct QueryXZ : QueryXZVt {
    Ray ray;
    void Destroy(int) asm("CQuery__dtor");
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
struct Obj { U32 type; char p4[0x98 - 4]; GP(SurfMap) surfaces; };
extern "C" TypeId kClass_40000000[], kClass_Protagonist[];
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
int fn_8021D2EC(Engine*, int, int);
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

struct Player { char pad[0x34]; Vec3f pos; };
struct Moves {
    char pad[0x4d8];
    F32 f4d8, f4dc, f4e0, f4e4;
};
struct Control {
    char pad[0x128];
    Moves moves;                         // +0x128
    F32 f610, f614, f618;                // +0x618
    char pad61c[0x2824 - 0x61c];
    S32 grounded;                        // +0x2824
    char pad2828[0x28c0 - 0x2828];
    S32 landed;                          // +0x28c0
};
struct Functor { char pad[0x10]; };
struct State { char pad[0x30]; GP(Functor) f30; };
struct Ride {
    GP(Player) owner;
    GP(char) vt;
    State state;
    char pad3c[0xf0 - 0x3c];
    GP(Control) ctl;                     // +0xf0
    char padf4[0x110 - 0xf4];
    Functor onA, onB, onC, onD, onE, onF, onG;
    char pad180[0x1a8 - 0x180];
    F32 f1a8, f1ac, f1b0, f1b4, f1b8, f1bc, f1c0;
    U32 flags;                           // +0x1c4
    S32 w1c8, fx;
};
extern "C" {
extern struct { F32 dt; F32 w[3]; } lbl_803D5284;   // frame time
void fn_80136478(Control*);
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);
int Sfx_Play3D(const char*, Player*, float, float, int);
void fn_8015DD10(Ride*, int);
int ParticleEmitter_Kill(int);
}
static inline float Y(const Vec3f& v) { return v.y; }
// Chicken glide state, per frame. In the air: the flap timer (+0x1bc) ends the flap animation, the glide speed (+0x1a8) and
// its blend (+0x1ac/+0x1b0) ease toward the player's values, and the egg timer (+0x1c0) drops an egg sound when the ground
// is more than 7 below. On the ground with the landing flag: reset to the landed state.
extern "C" void fn_8015D0E4(Ride* s)
{
    fn_80136478(s->ctl);
    if (s->ctl->grounded == 0) {
        if (s->flags & 0x20000000) {
            s->f1bc = s->ctl->f618;
            s->flags &= ~0x20000000;
            s->state.f30 = &s->onC;
            CActor_SetAnimScriptVarInt(s->owner, "chickenFlap", 1, 0);
        } else {
            float dt = lbl_803D5284.dt;
            if (s->f1bc > 0.0f) {
                s->f1bc -= dt;
                if (s->f1bc <= 0.0f) {
                    s->f1bc = 0.0f;
                    CActor_SetAnimScriptVarInt(s->owner, "chickenFlap", 0, 0);
                    s->flags |= 0x80000000;
                }
            }
            if (!(s->flags & 0x80000000)) {
                Moves* m = &s->ctl->moves;
                s->f1a8 = (m->f4e0 * s->f1a8 + dt * m->f4d8) / (m->f4e0 + dt);
                s->f1ac = (s->f1ac * m->f4e4 + s->f1a8 * dt) / (m->f4e4 + dt);
                if (s->f1ac < 0.0f) s->f1ac = 0.0f;
                if (s->f1ac < 1.0f) s->f1b0 = s->f1ac;
                else s->f1b0 = 1.0f;
            }
            if (s->f1c0 > 0.0f) {
                s->f1c0 -= dt;
                if (s->flags & 0x10000000 && s->f1c0 < 0.1f) {
                    s->flags &= ~0x10000000;
                    Vec3f p = s->owner->pos;
                    HitRec h;
                    PORT_TEMP0(QueryXZ, q);
                    q.f14 = kLayerC0000000;
                    q.Above(p, 0.25f);
                    int hit = Cast(q, h);
                    if (hit && __builtin_fabsf(Y(p)) - __builtin_fabsf(h.pos.y) > 7.0f)
                        Sfx_Play3D("egg_drop", s->owner, 0.7f, 0.0f, 0);
                    q.Destroy(2);
                }
                if (s->f1c0 < 0.0f) s->f1c0 = 0.0f;
            }
        }
    } else if (s->ctl->landed) {
        State& st = s->state;
        st.f30 = &s->onE;
        s->flags |= 0x20000000;
        s->f1a8 = s->ctl->moves.f4d8;
        s->f1ac = 0.0f;
        s->f1b0 = 0.0f;
        CActor_SetAnimScriptVarInt(s->owner, "chickenFlap", 0, 0);
        s->f1bc = 0.0f;
        fn_8015DD10(s, 0);
        if (s->flags & 0x80000000) s->flags &= ~0x80000000;
    }
    if (s->f1a8 < s->ctl->moves.f4dc * 0.7f && s->fx) {
        ParticleEmitter_Kill(s->fx);
        s->fx = 0;
    }
}
